#pragma once

#include "SpectrumFrame.h"

#include <array>
#include <complex>
#include <cstddef>

namespace Kaleido {

class FftProcessor final {
public:
    static constexpr std::size_t FftSize = 2048;
    static constexpr std::size_t HopSize = 512;

    explicit FftProcessor(SpectrumFrame& output);

    void pushSamples(const float* samples, std::size_t count) noexcept;
    void reset() noexcept;

private:
    void analyze() noexcept;
    static void fft(std::array<std::complex<float>, FftSize>& data) noexcept;

    SpectrumFrame& m_output;
    std::array<float, FftSize> m_window{};
    std::array<float, FftSize> m_samples{};
    std::array<std::complex<float>, FftSize> m_fft{};
    std::array<std::size_t, SpectrumBandCount> m_bandStart{};
    std::array<std::size_t, SpectrumBandCount> m_bandEnd{};
    std::size_t m_writeIndex = 0;
    std::size_t m_samplesSinceAnalysis = 0;
    std::array<float, SpectrumBandCount> m_smoothed{};
};

} // namespace Kaleido
