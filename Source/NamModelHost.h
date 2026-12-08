#pragma once
#include <JuceHeader.h>
#include <atomic>
#include <memory>
#include <mutex>
#include <vector>

class NamModelHost
{
public:
    NamModelHost();
    ~NamModelHost();
    bool load (const juce::File& file, double sampleRate, int maximumBlockSize);
    bool processBlock (const juce::AudioBuffer<float>& input, juce::AudioBuffer<float>& output, int channels, int samples) noexcept;
    juce::String getModelName() const;
    juce::String getLastError() const;
private:
    struct ModelPair;
    std::unique_ptr<ModelPair> owner;
    std::atomic<ModelPair*> active { nullptr };
    std::atomic<int> readers { 0 };
    std::mutex loadMutex;
    juce::String modelPath, lastError;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NamModelHost)
};
