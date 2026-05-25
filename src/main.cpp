#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QStandardPaths>
#include <QDir>
#include <QUrl>

#include "logger/logger.h"
#include "calculator/calculatorbackend.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName("MyOrg");
    app.setApplicationName("Calculator");

    // Resolve a writable log directory and create it if needed
    const QString logDir  = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(logDir);
    const QString logPath = logDir + "/calculator.log";

    Logger            logger(logPath);
    CalculatorBackend backend(&logger);

    QQmlApplicationEngine engine;

    // Expose the C++ backend to QML under the name "backend"
    engine.rootContext()->setContextProperty("backend", &backend);

    const QUrl url(QStringLiteral("qrc:/main.qml"));

    // Exit cleanly if the root QML object fails to load
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreated,
        &app,    [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection
    );

    engine.load(url);
    return app.exec();
}
