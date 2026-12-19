#include "AudioEngine.h"
#include "AudioBufferWorker.h"

#include <QAudioBufferOutput>
#include <QAudioOutput>
#include <QFileInfo>
#include <QMediaMetaData>
#include <QMetaObject>

namespace Kaleido {

AudioEngine::AudioEngine(QObject* parent) : QObject(parent)
{
    m_player = new QMediaPlayer(this);
    m_audioOutput = new QAudioOutput(this);
    m_bufferOutput = new QAudioBufferOutput(this);

    m_audioOutput->setVolume(0.75);
    m_player->setAudioOutput(m_audioOutput);
    m_player->setAudioBufferOutput(m_bufferOutput);

    m_worker = new AudioBufferWorker(m_frame);
    m_worker->moveToThread(&m_workerThread);
    m_workerThread.setObjectName(QStringLiteral("AudioDspWorker"));

    connect(&m_workerThread, &QThread::finished,
            m_worker, &QObject::deleteLater);
    connect(m_bufferOutput, &QAudioBufferOutput::audioBufferReceived,
            m_worker, &AudioBufferWorker::processBuffer, Qt::QueuedConnection);

    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, &AudioEngine::playbackStateChanged);
    connect(m_player, &QMediaPlayer::sourceChanged,
            this, &AudioEngine::sourceChanged);
    connect(m_player, &QMediaPlayer::durationChanged,
            this, &AudioEngine::durationChanged);
    connect(m_player, &QMediaPlayer::positionChanged,
            this, &AudioEngine::positionChanged);
    connect(m_audioOutput, &QAudioOutput::volumeChanged,
            this, &AudioEngine::volumeChanged);
    connect(m_player, &QMediaPlayer::errorOccurred, this,
            [this](QMediaPlayer::Error, const QString& message) {
                setErrorString(message);
            });

    m_workerThread.start();
}

AudioEngine::~AudioEngine()
{
    if (m_player)
        m_player->stop();
    if (m_bufferOutput)
        disconnect(m_bufferOutput, nullptr, m_worker, nullptr);

    if (m_worker && m_workerThread.isRunning())
        QMetaObject::invokeMethod(m_worker, "reset", Qt::BlockingQueuedConnection);

    m_workerThread.quit();
    m_workerThread.wait();

    delete m_player;
    m_player = nullptr;
    delete m_bufferOutput;
    m_bufferOutput = nullptr;
    delete m_audioOutput;
    m_audioOutput = nullptr;
}

bool AudioEngine::playing() const
{
    return m_player && m_player->playbackState() == QMediaPlayer::PlayingState;
}

QString AudioEngine::sourceName() const
{
    return m_player ? QFileInfo(m_player->source().toLocalFile()).fileName() : QString{};
}

qint64 AudioEngine::duration() const
{
    return m_player ? m_player->duration() : 0;
}

qint64 AudioEngine::position() const
{
    return m_player ? m_player->position() : 0;
}

qreal AudioEngine::volume() const
{
    return m_audioOutput ? m_audioOutput->volume() : 0.0;
}

void AudioEngine::loadFile(const QUrl& url)
{
    if (!m_player || !url.isValid())
        return;
    setErrorString({});
    m_player->setSource(url);
    emit sourceChanged();
    QMetaObject::invokeMethod(m_worker, "reset", Qt::QueuedConnection);
}

void AudioEngine::play()
{
    if (m_player)
        m_player->play();
}

void AudioEngine::pause()
{
    if (m_player)
        m_player->pause();
}

void AudioEngine::stop()
{
    if (m_player)
        m_player->stop();
    if (m_worker)
        QMetaObject::invokeMethod(m_worker, "reset", Qt::QueuedConnection);
}

void AudioEngine::setVolume(qreal value)
{
    if (!m_audioOutput)
        return;
    m_audioOutput->setVolume(qBound<qreal>(0.0, value, 1.0));
}

void AudioEngine::setErrorString(const QString& message)
{
    if (m_errorString == message)
        return;
    m_errorString = message;
    emit errorStringChanged();
}

} // namespace Kaleido
