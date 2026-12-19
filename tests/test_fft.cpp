#include "../src/audio/FftProcessor.h"

#include <QtTest>
#include <array>
#include <cmath>
#include <numbers>

class FftProcessorTest final : public QObject {
    Q_OBJECT

private slots:
    void silenceProducesZeroBands()
    {
        Kaleido::SpectrumFrame frame;
        Kaleido::FftProcessor processor(frame);
        std::array<float, Kaleido::FftProcessor::FftSize> silence{};
        processor.pushSamples(silence.data(), silence.size());

        for (std::size_t i = 0; i < Kaleido::SpectrumBandCount; ++i)
            QCOMPARE(frame.level(i), 0.0F);
    }

    void sineWaveProducesFiniteEnergy()
    {
        Kaleido::SpectrumFrame frame;
        Kaleido::FftProcessor processor(frame);
        std::array<float, Kaleido::FftProcessor::FftSize> samples{};
        constexpr float sampleRate = 48000.0F;
        constexpr float frequency = 1000.0F;

        for (std::size_t i = 0; i < samples.size(); ++i) {
            const float phase = 2.0F * std::numbers::pi_v<float> * frequency *
                                static_cast<float>(i) / sampleRate;
            samples[i] = 0.5F * std::sin(phase);
        }

        processor.pushSamples(samples.data(), samples.size());

        float totalEnergy = 0.0F;
        for (std::size_t i = 0; i < Kaleido::SpectrumBandCount; ++i) {
            const float value = frame.level(i);
            QVERIFY(std::isfinite(value));
            QVERIFY(value >= 0.0F && value <= 1.0F);
            totalEnergy += value;
        }
        QVERIFY(totalEnergy > 0.01F);
    }

    void resetClearsPublishedFrame()
    {
        Kaleido::SpectrumFrame frame;
        Kaleido::FftProcessor processor(frame);
        std::array<float, Kaleido::FftProcessor::FftSize> signal{};
        signal.fill(0.5F);
        processor.pushSamples(signal.data(), signal.size());
        processor.reset();

        for (std::size_t i = 0; i < Kaleido::SpectrumBandCount; ++i)
            QCOMPARE(frame.level(i), 0.0F);
    }
};

QTEST_GUILESS_MAIN(FftProcessorTest)
#include "test_fft.moc"
