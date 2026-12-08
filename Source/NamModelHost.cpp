#include "NamModelHost.h"
#include <get_dsp.h>
#include <filesystem>

struct NamModelHost::ModelPair
{
    std::array<std::unique_ptr<nam::DSP>, 2> models;
    std::array<std::vector<NAM_SAMPLE>, 2> input;
    std::array<std::vector<NAM_SAMPLE>, 2> output;
    int maximumBlockSize = 512;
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
    if (! file.existsAsFile() || ! file.hasFileExtension ("nam") || sampleRate <= 0.0 || maximumBlockSize <= 0)
        return false;

    std::lock_guard<std::mutex> lock (loadMutex);
    try
    {
        auto candidate = std::make_unique<ModelPair>();
        nam::DspLoadOptions options;
        options.prewarm = false;
        const std::filesystem::path path (file.getFullPathName().toStdString());

        for (size_t channel = 0; channel < candidate->models.size(); ++channel)
        {
            auto model = nam::get_dsp (path, options);
            if (model == nullptr || model->NumInputChannels() != 1 || model->NumOutputChannels() != 1)
                return false;

            model->SetPrewarmOnReset (false);
            model->Reset (sampleRate, maximumBlockSize);
            model->prewarm();
            candidate->models[channel] = std::move (model);
            candidate->input[channel].resize ((size_t) maximumBlockSize);
            candidate->output[channel].resize ((size_t) maximumBlockSize);
        }

        candidate->maximumBlockSize = maximumBlockSize;
        active.store (candidate.get(), std::memory_order_release);
        while (readers.load (std::memory_order_acquire) != 0)
            juce::Thread::sleep (1);
        owner = std::move (candidate);
        modelPath = file.getFullPathName();
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool NamModelHost::processBlock (const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output,
                                  int channels, int samples) noexcept
{
    readers.fetch_add (1, std::memory_order_acq_rel);
    auto* model = active.load (std::memory_order_acquire);
    if (model == nullptr || samples > model->maximumBlockSize || channels < 1 || channels > 2
        || output.getNumSamples() < samples || output.getNumChannels() < channels)
    {
        readers.fetch_sub (1, std::memory_order_release);
        return false;
    }

    for (int channel = 0; channel < channels; ++channel)
    {
        auto& in = model->input[(size_t) channel];
        auto& out = model->output[(size_t) channel];
        const auto* source = input.getReadPointer (channel);
        for (int i = 0; i < samples; ++i)
            in[(size_t) i] = static_cast<NAM_SAMPLE> (source[i]);

        NAM_SAMPLE* inputChannels[1] { in.data() };
        NAM_SAMPLE* outputChannels[1] { out.data() };
        model->models[(size_t) channel]->process (inputChannels, outputChannels, samples);

        auto* destination = output.getWritePointer (channel);
        for (int i = 0; i < samples; ++i)
            destination[i] = static_cast<float> (out[(size_t) i]);
    }

    readers.fetch_sub (1, std::memory_order_release);
    return true;
}

juce::String NamModelHost::getModelName() const
{
    return modelPath.isNotEmpty() ? juce::File (modelPath).getFileName() : "No NAM model loaded";
}
