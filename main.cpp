#include "mainwindow.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QIcon>
#include <QStandardPaths>
#include <QTextStream>

static void writeDesktopEntry() {
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString target = QStandardPaths::writableLocation(
                               QStandardPaths::ApplicationsLocation)
                           + QStringLiteral("/dcc-gui.desktop");
    QDir().mkpath(QFileInfo(target).absolutePath());

    QFile f(target);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return;
    QTextStream out(&f);
    out << "[Desktop Entry]\n"
        << "Encoding=UTF-8\n"
        << "Type=Application\n"
        << "Terminal=false\n"
        << "Exec=" << appDir << "/dcc-gui\n"
        << "Name=Dell Command Configure GUI\n"
        << "Icon=" << appDir << "/logo.png\n";
}

int main(int argc, char *argv[]) {
    for (int i = 1; i < argc; ++i) {
        if (QString::fromLocal8Bit(argv[i]) == QStringLiteral("--install")) {
            writeDesktopEntry();
            return 0;
        }
    }

    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Dell Command Center"));
    app.setApplicationDisplayName(QStringLiteral("Dell Command Center"));
    app.setWindowIcon(QIcon(QStringLiteral(":/logo.png")));

    // Load the stylesheet from the embedded Qt Resource system
    QFile styleFile(QStringLiteral(":/style.qss"));
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        app.setStyleSheet(QString::fromUtf8(styleFile.readAll()));
    }

    MainWindow w;
    w.show();
    return app.exec();
}