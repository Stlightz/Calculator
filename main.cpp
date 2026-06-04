#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include <QQmlContext>
#include "calculator.h"

#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "Calculator_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            app.installTranslator(&translator);
            break;
        }
    }




    QQmlApplicationEngine engine;
    Calculator calculator;
    engine.rootContext()->setContextProperty(
        "calculator",
        &calculator
        );

    engine.loadFromModule("Calculator","Main");

    const QUrl url(QStringLiteral("qrc:/Calculator/main.qml"));
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);
    engine.load(url);










    return app.exec();
}
