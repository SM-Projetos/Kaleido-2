#include "audio/AudioEngine.h"
#include "visualization/SpectrumItem.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QtQml>

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Kaleido"));
    QGuiApplication::setOrganizationName(QStringLiteral("SM-Projetos"));

    Kaleido::AudioEngine audioEngine;
    qmlRegisterType<Kaleido::SpectrumItem>("Kaleido", 1, 0, "SpectrumItem");

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("audioEngine"), &audioEngine);

    engine.loadFromModule("Kaleido", "Main");
    if (engine.rootObjects().isEmpty())
        return 1;

    audioEngine.start();
    return app.exec();
}
