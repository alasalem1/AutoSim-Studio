#include "dashboard_controller.hpp"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QUrl>

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);

    app.setApplicationName("AutoSim Studio");
    app.setOrganizationName("AutoSim Studio");

    autosim::DashboardController controller;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(
        "dashboardController",
        &controller
    );

    engine.rootContext()->setContextProperty(
        "vehicleModelUrl",
        QUrl::fromLocalFile(QStringLiteral(AUTOSIM_VEHICLE_MODEL))
    );

    engine.load(
        QUrl(QStringLiteral(
            "qrc:/AutoSim/Gui/visualization/dashboard/qt/Main.qml"
        ))
    );

    if (engine.rootObjects().isEmpty()) {
        return 1;
    }

    return app.exec();
}
