#include <get_dsp.h>
#include <slimmable.h>

#include <cmath>
#include <filesystem>
#include <iostream>
#include <memory>
#include <algorithm>
#include <vector>

int main (int argc, char** argv)
{
    if (argc != 2)
    {
        std::cerr << "Usage: NAMCaptureSmokeTest <capture.nam>\n";
        return 2;
    }

    try
    {
        const std::filesystem::path path (argv[1]);
        nam::DspLoadOptions options;
        options.prewarm = false;

        auto model = nam::get_dsp (path, options);
        if (model == nullptr)
        {
            std::cerr << "NAM Core returned an empty model.\n";
            return 1;
        }

        if (model->NumInputChannels() != 1 || model->NumOutputChannels() != 1)
        {
            std::cerr << "Expected the HT100 fixture to be mono-in/mono-out, got "
                      << model->NumInputChannels() << " in / "
                      << model->NumOutputChannels() << " out.\n";
            return 1;
        }

        auto* slimmable = dynamic_cast<nam::SlimmableModel*> (model.get());
        if (slimmable == nullptr)
        {
            std::cerr << "The version 0.7.0 HT100 fixture did not load as a slimmable model.\n";
            return 1;
        }

        slimmable->SetSlimmableSize (1.0);
        model->SetPrewarmOnReset (false);
        model->Reset (48000.0, 512);
        model->prewarm();

        std::vector<NAM_SAMPLE> input (512, static_cast<NAM_SAMPLE> (0));
        std::vector<NAM_SAMPLE> output (512, static_cast<NAM_SAMPLE> (0));
        for (size_t i = 0; i < input.size(); ++i)
            input[i] = static_cast<NAM_SAMPLE> (0.1 * std::sin (6.283185307179586 * 110.0 * i / 48000.0));

        NAM_SAMPLE* inputs[1] { input.data() };
        NAM_SAMPLE* outputs[1] { output.data() };
        model->process (inputs, outputs, static_cast<int> (input.size()));

        double peakOutput = 0.0;
        for (const auto sample : output)
        {
            if (! std::isfinite (static_cast<double> (sample)))
            {
                std::cerr << "NAM model produced a non-finite output sample.\n";
                return 1;
            }
            peakOutput = std::max (peakOutput, std::abs (static_cast<double> (sample)));
        }
        if (peakOutput < 1.0e-7)
        {
            std::cerr << "NAM model loaded but produced silence for a non-silent test signal.\n";
            return 1;
        }

        std::cout << "Loaded and processed " << path.filename().string()
                  << " using NAM Core A2/Slimmable support.\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "NAM capture smoke test failed: " << error.what() << '\n';
        return 1;
    }
}
