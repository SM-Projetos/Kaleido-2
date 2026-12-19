#include "AudioInputWorker.h"

#include <QMediaDevices>
#include <QAudioDevice>
#include <QAudioFormat>
#include <QByteArray>
#include <QtGlobal>
#include <algorithm>
#include <cstring>

namespace Kaleido {

AudioInputWorker::AudioInputWorker(SpectrumFrame& frame, QObject* parent)
    : QObject(parent), m_frame(frame), m_processor(frame)
{
}

AudioInputWorker::~AudioInputWorker()
{
    stop();
}

void AudioInputWorker::start()
{
    if (m_source)
        return;

    const QAudioDevice device = QMediaDevices::defaultAudioInput();
    if (device.isNull()) {
        emit inputAvailable(false);
        emit errorOccurred(QStringLiteral("Nenhuma entrada de áudio padrão foi encontrada."));
        return;
    }

    const QAudioFormat format = device.preferredFormat();
    m_sampleFormat = format.sampleFormat();
    m_channels = format.channelCount();
    m_bytesPerSample = format.bytesPerSample();

    if (m_channels <= 0 || m_bytesPerSample <= 0 ||
        (m_sampleFormat != QAudioFormat::UInt8 &&
         m_sampleFormat != QAudioFormat::Int16 &&
         m_sampleFormat != QAudioFormat::Int32 &&
         m_sampleFormat != QAudioFormat::Float)) {
        emit inputAvailable(false);
        emit errorOccurred(QStringLiteral("Formato de áudio de entrada não suportado."));
        return;
    }

    m_source = new QAudioSource(device, format, this);
    m_device = m_source->start();
    if (!m_device) {
        emit inputAvailable(false);
        emit errorOccurred(QStringLiteral("Não foi possível iniciar a captura de áudio."));
        m_source->deleteLater();
        m_source = nullptr;
        return;
    }

    connect(m_device, &QIODevice::readyRead, this, &AudioInputWorker::consumeInput);
    emit inputAvailable(true);
}

void AudioInputWorker::stop()
{
    if (m_source) {
        m_source->stop();
        m_source->deleteLater();
        m_source = nullptr;
        m_device = nullptr;
    }
    m_processor.reset();
    emit inputAvailable(false);
}

void AudioInputWorker::consumeInput()
{
    if (!m_device || m_bytesPerSample <= 0 || m_channels <= 0)
        return;

    const QByteArray bytes = m_device->readAll();
    const qsizetype frameBytes = m_bytesPerSample * m_channels;
    if (frameBytes <= 0)
        return;

    const qsizetype frames = bytes.size() / frameBytes;
    if (frames <= 0)
        return;

    // A bounded stack buffer avoids per-sample heap allocation.
    constexpr std::size_t MaxFramesPerRead = 8192;
    std::array<float, MaxFramesPerRead> mono{};

    qsizetype offset = 0;
    while (offset < frames) {
        const auto batch = static_cast<std::size_t>(
            std::min<qsizetype>(frames - offset, static_cast<qsizetype>(MaxFramesPerRead)));

        for (std::size_t i = 0; i < batch; ++i) {
            float sum = 0.0F;
            const char* frame = bytes.constData() +
                (offset + static_cast<qsizetype>(i)) * frameBytes;

            for (int channel = 0; channel < m_channels; ++channel) {
                const char* sample = frame + channel * m_bytesPerSample;
                switch (m_sampleFormat) {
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
            mono[i] = sum / static_cast<float>(m_channels);
        }

        m_processor.pushSamples(mono.data(), batch);
        offset += static_cast<qsizetype>(batch);
    }
}

} // namespace Kaleido
