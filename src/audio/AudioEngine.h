#pragma once

#include "SpectrumFrame.h"

#include <QMediaPlayer>
#include <QObject>
#include <QThread>
#include <QUrl>

class QAudioBufferOutput;
class QAudioOutput;

namespace Kaleido {
class AudioBufferWorker;

class AudioEngine final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool playing READ playing NOTIFY playbackStateChanged)
    Q_PROPERTY(QString errorString READ errorString NOTIFY errorStringChanged)
    Q_PROPERTY(QString sourceName READ sourceName NOTIFY sourceChanged)
    Q_PROPERTY(qint64 duration READ duration NOTIFY durationChanged)
    Q_PROPERTY(qint64 position READ position NOTIFY positionChanged)
    Q_PROPERTY(qreal volume READ volume WRITE setVolume NOTIFY volumeChanged)

public:
    explicit AudioEngine(QObject* parent = nullptr);
    ~AudioEngine() override;

    [[nodiscard]] bool playing() const;
    [[nodiscard]] QString errorString() const { return m_errorString; }
    [[nodiscard]] QString sourceName() const;
    [[nodiscard]] qint64 duration() const;
    [[nodiscard]] qint64 position() const;
    [[nodiscard]] qreal volume() const;
    [[nodiscard]] SpectrumFrame& spectrumFrame() noexcept { return m_frame; }

    Q_INVOKABLE void loadFile(const QUrl& url);
    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void setVolume(qreal value);

signals:
    void playbackStateChanged();
    void errorStringChanged();
    void sourceChanged();
    void durationChanged();
    void positionChanged();
    void volumeChanged();

private:
    void setErrorString(const QString& message);

    SpectrumFrame m_frame;
    QThread m_workerThread;
    AudioBufferWorker* m_worker = nullptr;
    QMediaPlayer* m_player = nullptr;
    QAudioOutput* m_audioOutput = nullptr;
    QAudioBufferOutput* m_bufferOutput = nullptr;
    QString m_errorString;
};

} // namespace Kaleido
