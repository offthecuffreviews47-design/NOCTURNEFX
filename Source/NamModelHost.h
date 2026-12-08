#pragma once
#include <JuceHeader.h>
#include <atomic>
#include <memory>
#include <mutex>
#include <vector>

class NamModelHost
{
public:
    NamModelHost() = default;
    ~NamModelHost();
    bool load (const juce::File& file, double sampleRate, int maximumBlockSize);
    bool processBlock (const juce::AudioBuffer<float>& input, int channels, int samples) noexcept;
    const float* getOutputData (int channel) const noexcept;
    juce::String getModelName() const;

private:
    struct ModelPair;
    std::unique_ptr<ModelPair> owner;
    std::atomic<ModelPair*> active { nullptr };
    std::atomic<int> readers { 0 };
    std::mutex loadMutex;
    std::array<std::vector<float>, 2> output;
    juce::String modelPath;
    int maximumBlock = 512;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NamModelHost)
};
