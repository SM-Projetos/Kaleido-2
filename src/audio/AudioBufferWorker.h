#pragma once

#include "FftProcessor.h"

#include <QAudioBuffer>
#include <QObject>

namespace Kaleido {

class AudioBufferWorker final : public QObject {
    Q_OBJECT
public:
    explicit AudioBufferWorker(SpectrumFrame& frame, QObject* parent = nullptr);

public slots:
    void processBuffer(const QAudioBuffer& buffer);
    void reset();

private:
    FftProcessor m_processor;
};

} // namespace Kaleido
