#pragma once

#include <array>
#include <atomic>
#include <cstdint>

namespace Kaleido {

inline constexpr std::size_t SpectrumBandCount = 64;

// Each band is independently atomic: the audio worker can publish a frame while
// the Qt Quick render thread samples it without locks or allocation.
struct SpectrumFrame final {
    std::array<std::atomic<float>, SpectrumBandCount> levels{};
    std::atomic<std::uint64_t> sequence{0};

    void publish(const std::array<float, SpectrumBandCount>& values) noexcept
    {
        for (std::size_t i = 0; i < SpectrumBandCount; ++i)
            levels[i].store(values[i], std::memory_order_relaxed);
        sequence.fetch_add(1, std::memory_order_release);
    }

    [[nodiscard]] float level(std::size_t index) const noexcept
    {
        return index < SpectrumBandCount
            ? levels[index].load(std::memory_order_relaxed) : 0.0F;
    }
};

} // namespace Kaleido
