#pragma once

#include "SpectrumFrame.h"

#include <QObject>
#include <QThread>
#include <memory>

namespace Kaleido {
class AudioInputWorker;

class AudioEngine final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool inputAvailable READ inputAvailable NOTIFY inputAvailableChanged)
    Q_PROPERTY(QString errorString READ errorString NOTIFY errorStringChanged)

public:
    explicit AudioEngine(QObject* parent = nullptr);
    ~AudioEngine() override;

    [[nodiscard]] bool inputAvailable() const noexcept { return m_inputAvailable; }
    [[nodiscard]] QString errorString() const { return m_errorString; }
    [[nodiscard]] SpectrumFrame& spectrumFrame() noexcept { return m_frame; }

    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();

signals:
    void inputAvailableChanged();
    void errorStringChanged();

private:
    void setInputAvailable(bool available);
    void setErrorString(const QString& message);

    SpectrumFrame m_frame;
    QThread m_workerThread;
    AudioInputWorker* m_worker = nullptr;
    bool m_inputAvailable = false;
    QString m_errorString;
};

} // namespace Kaleido
