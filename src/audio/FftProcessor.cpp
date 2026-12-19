#include "FftProcessor.h"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace Kaleido {
namespace {
constexpr float Pi = std::numbers::pi_v<float>;
constexpr float Attack = 0.55F;
constexpr float Release = 0.12F;
constexpr float LogNormalization = 2.302585093F; // ln(10)
}

FftProcessor::FftProcessor(SpectrumFrame& output) : m_output(output)
{
    for (std::size_t i = 0; i < FftSize; ++i) {
        const float phase = static_cast<float>(i) / static_cast<float>(FftSize - 1);
        m_window[i] = 0.5F - 0.5F * std::cos(2.0F * Pi * phase);
    }

    // Precompute the logarithmic bin ranges once instead of calling pow()
    // for every band on every FFT hop.
    const float ratio = std::pow(static_cast<float>(FftSize / 2),
                                 1.0F / static_cast<float>(SpectrumBandCount));
    for (std::size_t band = 0; band < SpectrumBandCount; ++band) {
        m_bandStart[band] = static_cast<std::size_t>(
            std::floor(std::pow(ratio, static_cast<float>(band))));
        m_bandEnd[band] = std::max(m_bandStart[band] + 1,
            static_cast<std::size_t>(
                std::floor(std::pow(ratio, static_cast<float>(band + 1)))));
        m_bandEnd[band] = std::min(m_bandEnd[band], FftSize / 2);
    }
}

void FftProcessor::reset() noexcept
{
    m_samples.fill(0.0F);
    m_smoothed.fill(0.0F);
    m_writeIndex = 0;
    m_samplesSinceAnalysis = 0;
    m_output.publish(m_smoothed);
}

void FftProcessor::pushSamples(const float* samples, std::size_t count) noexcept
{
    if (!samples)
        return;

    for (std::size_t i = 0; i < count; ++i) {
        m_samples[m_writeIndex] = samples[i];
        m_writeIndex = (m_writeIndex + 1) % FftSize;
        if (++m_samplesSinceAnalysis >= HopSize) {
            m_samplesSinceAnalysis = 0;
            analyze();
        }
    }
}

void FftProcessor::fft(std::array<std::complex<float>, FftSize>& data) noexcept
{
    for (std::size_t i = 1, j = 0; i < FftSize; ++i) {
        std::size_t bit = FftSize >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j)
            std::swap(data[i], data[j]);
    }

    for (std::size_t length = 2; length <= FftSize; length <<= 1) {
        const float angle = -2.0F * Pi / static_cast<float>(length);
        const std::complex<float> root(std::cos(angle), std::sin(angle));
        for (std::size_t base = 0; base < FftSize; base += length) {
            std::complex<float> factor(1.0F, 0.0F);
            const std::size_t half = length / 2;
            for (std::size_t offset = 0; offset < half; ++offset) {
                const auto even = data[base + offset];
                const auto odd = data[base + offset + half] * factor;
                data[base + offset] = even + odd;
                data[base + offset + half] = even - odd;
                factor *= root;
            }
        }
    }
}

void FftProcessor::analyze() noexcept
{
    for (std::size_t i = 0; i < FftSize; ++i) {
        const std::size_t source = (m_writeIndex + i) % FftSize;
        m_fft[i] = {m_samples[source] * m_window[i], 0.0F};
    }
    fft(m_fft);

    std::array<float, SpectrumBandCount> levels{};
    constexpr float amplitudeScale = 4.0F / static_cast<float>(FftSize);

    for (std::size_t band = 0; band < SpectrumBandCount; ++band) {
        const auto first = m_bandStart[band];
        const auto last = m_bandEnd[band];
        float power = 0.0F;
        std::size_t bins = 0;

        for (std::size_t bin = first; bin < last; ++bin) {
            power += std::norm(m_fft[bin]);
            ++bins;
        }

        const float rmsMagnitude = bins
            ? std::sqrt(power / static_cast<float>(bins)) : 0.0F;
        const float amplitude = rmsMagnitude * amplitudeScale;
        const float scaled = std::clamp(
            std::log1p(amplitude * 9.0F) / LogNormalization, 0.0F, 1.0F);

        const float coefficient = scaled > m_smoothed[band] ? Attack : Release;
        m_smoothed[band] += (scaled - m_smoothed[band]) * coefficient;
        levels[band] = m_smoothed[band];
    }

    m_output.publish(levels);
}

} // namespace Kaleido
