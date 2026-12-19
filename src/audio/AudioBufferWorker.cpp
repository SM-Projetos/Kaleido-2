#include "AudioBufferWorker.h"

#include <algorithm>
#include <array>
#include <cstring>

namespace Kaleido {

AudioBufferWorker::AudioBufferWorker(SpectrumFrame& frame, QObject* parent)
    : QObject(parent), m_processor(frame)
{
}

void AudioBufferWorker::reset()
{
    m_processor.reset();
}

void AudioBufferWorker::processBuffer(const QAudioBuffer& buffer)
{
    if (!buffer.isValid() || buffer.frameCount() <= 0) {
        m_processor.reset();
        return;
    }

    const QAudioFormat format = buffer.format();
    const int channels = format.channelCount();
    const int bytesPerSample = format.bytesPerSample();
    const auto sampleFormat = format.sampleFormat();

    if (channels <= 0 || bytesPerSample <= 0 ||
        (sampleFormat != QAudioFormat::UInt8 &&
         sampleFormat != QAudioFormat::Int16 &&
         sampleFormat != QAudioFormat::Int32 &&
         sampleFormat != QAudioFormat::Float)) {
        m_processor.reset();
        return;
    }

    const char* data = buffer.constData<char>();
    if (!data)
        return;

    constexpr std::size_t MaxFramesPerBatch = 8192;
    std::array<float, MaxFramesPerBatch> mono{};
    const qsizetype frameCount = buffer.frameCount();
    const qsizetype frameBytes = static_cast<qsizetype>(bytesPerSample) * channels;

    for (qsizetype offset = 0; offset < frameCount;) {
        const auto batch = static_cast<std::size_t>(
            std::min<qsizetype>(frameCount - offset,
                                static_cast<qsizetype>(MaxFramesPerBatch)));

        for (std::size_t i = 0; i < batch; ++i) {
            float sum = 0.0F;
            const char* frame = data + (offset + static_cast<qsizetype>(i)) * frameBytes;

            for (int channel = 0; channel < channels; ++channel) {
                const char* sample = frame + channel * bytesPerSample;
                switch (sampleFormat) {
                case QAudioFormat::UInt8: {
                    const auto value = static_cast<unsigned char>(*sample);
                    sum += (static_cast<float>(value) - 128.0F) / 128.0F;
                    break;
                }
                case QAudioFormat::Int16: {
                    qint16 value;
                    std::memcpy(&value, sample, sizeof(value));
                    sum += static_cast<float>(value) / 32768.0F;
                    break;
                }
                case QAudioFormat::Int32: {
                    qint32 value;
                    std::memcpy(&value, sample, sizeof(value));
                    sum += static_cast<float>(value) / 2147483648.0F;
                    break;
                }
                case QAudioFormat::Float: {
                    float value;
                    std::memcpy(&value, sample, sizeof(value));
                    sum += value;
                    break;
                }
                default:
                    break;
                }
            }
            mono[i] = std::clamp(sum / static_cast<float>(channels), -1.0F, 1.0F);
        }

        m_processor.pushSamples(mono.data(), batch);
        offset += static_cast<qsizetype>(batch);
    }
}

} // namespace Kaleido
