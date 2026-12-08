#include "NamModelHost.h"
#include <get_dsp.h>
#include <slimmable.h>
#include <container.h>
#include <model_config.h>
#include <wavenet/model.h>
#include <filesystem>
#include <exception>

namespace
{
// Explicitly reference the SlimmableContainer factory from the plugin code.
// This both forces the implementation object into the plugin link and provides
// a runtime fallback if static auto-registration is stripped by the linker.
void ensureNamArchitectureParsersRegistered()
{
    static std::once_flag registrationFlag;
    std::call_once (registrationFlag, []
    {
        auto& registry = nam::ConfigParserRegistry::instance();

        // Register the built-in factories explicitly from the plugin binary.
        // NAM's registry is case-sensitive, while some third-party captures
        // use lowercase architecture labels instead of the canonical names.
        if (! registry.has ("SlimmableContainer"))
            registry.registerParser ("SlimmableContainer", nam::container::create_config);
        if (! registry.has ("slimmablecontainer"))
            registry.registerParser ("slimmablecontainer", nam::container::create_config);

        if (! registry.has ("WaveNet"))
            registry.registerParser ("WaveNet", nam::wavenet::create_config);
        if (! registry.has ("wavenet"))
            registry.registerParser ("wavenet", nam::wavenet::create_config);
    });
}
}

struct NamModelHost::ModelPair
{
    std::vector<std::unique_ptr<nam::DSP>> models;
    std::vector<std::vector<NAM_SAMPLE>> input, output;
    int inputChannels = 0, outputChannels = 0, maximumBlockSize = 512;
    bool independentMonoPerHostChannel = false;
};

NamModelHost::NamModelHost() = default;
NamModelHost::~NamModelHost()
{
    active.store (nullptr, std::memory_order_release);
    while (readers.load (std::memory_order_acquire) != 0)
        juce::Thread::sleep (1);
    owner.reset();
}

bool NamModelHost::load (const juce::File& file, double sampleRate, int maximumBlockSize)
{
    if (! file.existsAsFile()) { lastError = "The selected NAM file does not exist."; return false; }
    if (! file.hasFileExtension ("nam")) { lastError = "Please choose a .nam capture file."; return false; }
    if (sampleRate <= 0.0 || maximumBlockSize <= 0)
    {
        lastError = "The audio engine is not ready to load this capture yet. Start or resume playback and try again.";
        return false;
    }

    std::lock_guard<std::mutex> lock (loadMutex);
    try
    {
        ensureNamArchitectureParsersRegistered();
        auto candidate = std::make_unique<ModelPair>();
        nam::DspLoadOptions options;
        options.prewarm = false;
        const std::filesystem::path path (file.getFullPathName().toStdString());
        auto firstModel = nam::get_dsp (path, options);
        if (firstModel == nullptr) { lastError = "The NAM engine returned an empty model."; return false; }

        candidate->inputChannels = firstModel->NumInputChannels();
        candidate->outputChannels = firstModel->NumOutputChannels();
        if (candidate->inputChannels < 1 || candidate->inputChannels > 2
            || candidate->outputChannels < 1 || candidate->outputChannels > 2)
        {
            lastError = "This capture uses " + juce::String (candidate->inputChannels)
                + " input and " + juce::String (candidate->outputChannels)
                + " output channels. NOCTURNEFX supports NAM models with one or two audio channels in and out.";
            return false;
        }

        candidate->maximumBlockSize = maximumBlockSize;
        candidate->independentMonoPerHostChannel = candidate->inputChannels == 1 && candidate->outputChannels == 1;
        if (candidate->independentMonoPerHostChannel)
        {
            candidate->models.push_back (std::move (firstModel));
            auto secondModel = nam::get_dsp (path, options);
            if (secondModel == nullptr || secondModel->NumInputChannels() != 1 || secondModel->NumOutputChannels() != 1)
            {
                lastError = "The NAM engine could not create a second mono processing instance for stereo playback.";
                return false;
            }
            candidate->models.push_back (std::move (secondModel));
            candidate->input.resize (2);
            candidate->output.resize (2);
            for (size_t channel = 0; channel < 2; ++channel)
            {
                candidate->input[channel].resize ((size_t) maximumBlockSize);
                candidate->output[channel].resize ((size_t) maximumBlockSize);
            }
        }
        else
        {
            candidate->models.push_back (std::move (firstModel));
            candidate->input.resize ((size_t) candidate->inputChannels);
            candidate->output.resize ((size_t) candidate->outputChannels);
            for (auto& channel : candidate->input) channel.resize ((size_t) maximumBlockSize);
            for (auto& channel : candidate->output) channel.resize ((size_t) maximumBlockSize);
        }

        for (auto& model : candidate->models)
        {
            if (auto* slimmable = dynamic_cast<nam::SlimmableModel*> (model.get()))
                slimmable->SetSlimmableSize (1.0);
            model->SetPrewarmOnReset (false);
            model->Reset (sampleRate, maximumBlockSize);
            model->prewarm();
        }

        active.store (candidate.get(), std::memory_order_release);
        while (readers.load (std::memory_order_acquire) != 0)
            juce::Thread::sleep (1);
        owner = std::move (candidate);
        modelPath = file.getFullPathName();
        lastError.clear();
        return true;
    }
    catch (const std::exception& error)
    {
        lastError = "NAM could not load this capture: " + juce::String (error.what());
        return false;
    }
    catch (...)
    {
        lastError = "NAM could not load this capture because the model format or its configuration is unsupported.";
        return false;
    }
}

bool NamModelHost::processBlock (const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output,
                                  int channels, int samples) noexcept
{
    readers.fetch_add (1, std::memory_order_acq_rel);
    auto* model = active.load (std::memory_order_acquire);
    if (model == nullptr || samples > model->maximumBlockSize || channels < 1 || channels > 2
        || input.getNumSamples() < samples || input.getNumChannels() < channels
        || output.getNumSamples() < samples || output.getNumChannels() < channels)
    {
        readers.fetch_sub (1, std::memory_order_release);
        return false;
    }

    if (model->independentMonoPerHostChannel)
    {
        for (int channel = 0; channel < channels; ++channel)
        {
            auto& in = model->input[(size_t) channel];
            auto& out = model->output[(size_t) channel];
            const auto* source = input.getReadPointer (channel);
            for (int i = 0; i < samples; ++i) in[(size_t) i] = static_cast<NAM_SAMPLE> (source[i]);
            NAM_SAMPLE* inputChannels[1] { in.data() };
            NAM_SAMPLE* outputChannels[1] { out.data() };
            model->models[(size_t) channel]->process (inputChannels, outputChannels, samples);
            auto* destination = output.getWritePointer (channel);
            for (int i = 0; i < samples; ++i) destination[i] = static_cast<float> (out[(size_t) i]);
        }
    }
    else
    {
        for (int channel = 0; channel < model->inputChannels; ++channel)
        {
            auto& destination = model->input[(size_t) channel];
            for (int i = 0; i < samples; ++i)
            {
                const float sample = model->inputChannels == 1 && channels == 2
                    ? 0.5f * (input.getReadPointer (0)[i] + input.getReadPointer (1)[i])
                    : input.getReadPointer (juce::jmin (channel, channels - 1))[i];
                destination[(size_t) i] = static_cast<NAM_SAMPLE> (sample);
            }
        }

        NAM_SAMPLE* inputChannels[2] { nullptr, nullptr };
        NAM_SAMPLE* outputChannels[2] { nullptr, nullptr };
        for (int channel = 0; channel < model->inputChannels; ++channel)
            inputChannels[channel] = model->input[(size_t) channel].data();
        for (int channel = 0; channel < model->outputChannels; ++channel)
            outputChannels[channel] = model->output[(size_t) channel].data();
        model->models.front()->process (inputChannels, outputChannels, samples);

        for (int channel = 0; channel < channels; ++channel)
        {
            auto* destination = output.getWritePointer (channel);
            for (int i = 0; i < samples; ++i)
            {
                const float sample = model->outputChannels == 1
                    ? static_cast<float> (model->output[0][(size_t) i])
                    : (channels == 1
                        ? 0.5f * static_cast<float> (model->output[0][(size_t) i] + model->output[1][(size_t) i])
                        : static_cast<float> (model->output[(size_t) channel][(size_t) i]));
                destination[i] = sample;
            }
        }
    }

    readers.fetch_sub (1, std::memory_order_release);
    return true;
}

juce::String NamModelHost::getModelName() const
{
    return modelPath.isNotEmpty() ? juce::File (modelPath).getFileName() : "No NAM model loaded";
}
juce::String NamModelHost::getLastError() const { return lastError; }
