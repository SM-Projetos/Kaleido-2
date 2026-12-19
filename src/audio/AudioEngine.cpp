#include "AudioEngine.h"
#include "AudioInputWorker.h"

#include <QMetaObject>

namespace Kaleido {

AudioEngine::AudioEngine(QObject* parent) : QObject(parent)
{
    m_worker = new AudioInputWorker(m_frame);
    m_worker->moveToThread(&m_workerThread);

    connect(&m_workerThread, &QThread::finished,
            m_worker, &QObject::deleteLater);
    connect(m_worker, &AudioInputWorker::inputAvailable,
            this, &AudioEngine::setInputAvailable, Qt::QueuedConnection);
    connect(m_worker, &AudioInputWorker::errorOccurred,
            this, &AudioEngine::setErrorString, Qt::QueuedConnection);

    m_workerThread.setObjectName(QStringLiteral("AudioInputWorker"));
    m_workerThread.start();
}

AudioEngine::~AudioEngine()
{
    if (m_worker && m_workerThread.isRunning()) {
        QMetaObject::invokeMethod(m_worker, "stop", Qt::BlockingQueuedConnection);
        m_workerThread.quit();
        m_workerThread.wait();
    }
}

void AudioEngine::start()
{
    if (m_worker)
        QMetaObject::invokeMethod(m_worker, "start", Qt::QueuedConnection);
}

void AudioEngine::stop()
{
    if (m_worker)
        QMetaObject::invokeMethod(m_worker, "stop", Qt::QueuedConnection);
}

void AudioEngine::setInputAvailable(bool available)
{
    if (m_inputAvailable == available)
        return;
    m_inputAvailable = available;
    emit inputAvailableChanged();
}

void AudioEngine::setErrorString(const QString& message)
{
    if (m_errorString == message)
        return;
    m_errorString = message;
    emit errorStringChanged();
}

} // namespace Kaleido
