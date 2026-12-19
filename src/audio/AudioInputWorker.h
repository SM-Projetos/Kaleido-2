#pragma once

#include "FftProcessor.h"

#include <QObject>
#include <QAudioSource>
#include <QIODevice>
#include <QPointer>
#include <memory>

namespace Kaleido {

class AudioInputWorker final : public QObject {
    Q_OBJECT
public:
    explicit AudioInputWorker(SpectrumFrame& frame, QObject* parent = nullptr);
    ~AudioInputWorker() override;

public slots:
    void start();
    void stop();

signals:
    void inputAvailable(bool available);
    void errorOccurred(const QString& message);

private:
    void consumeInput();

    SpectrumFrame& m_frame;
    FftProcessor m_processor;
    QAudioSource* m_source = nullptr;
    QIODevice* m_device = nullptr;
    int m_bytesPerSample = 0;
    int m_channels = 0;
    QAudioFormat::SampleFormat m_sampleFormat = QAudioFormat::Unknown;
};

} // namespace Kaleido
