// Entry point.
//   • Forces OpenGL 2.1 compatibility context
//   • Sets env vars to suppress harmless Wayland socket warnings
//   • Prefers xcb (X11) if available — Wayland's Qt-OpenGL bridge is buggy

#include <QApplication>
#include <QSurfaceFormat>

#ifdef Q_OS_LINUX
#  include <QProcessEnvironment>
#endif

#include "mainwindow.h"

int main(int argc, char *argv[]) {
    // -----------------------------------------------------------
    //  OpenGL surface format — must be set BEFORE QApplication
    // -----------------------------------------------------------
    QSurfaceFormat fmt;
    fmt.setRenderableType(QSurfaceFormat::OpenGL);      // desktop GL, not ES
    fmt.setVersion(2, 1);
    fmt.setProfile(QSurfaceFormat::CompatibilityProfile);
    fmt.setDepthBufferSize(24);
    fmt.setStencilBufferSize(8);
    fmt.setSamples(4);
    fmt.setSwapBehavior(QSurfaceFormat::DoubleBuffer);
    QSurfaceFormat::setDefaultFormat(fmt);

    // -----------------------------------------------------------
    //  Suppress harmless Wayland warnings.
    //  If QT_QPA_PLATFORM isn't set, prefer xcb (X11) — QOpenGLWidget
    //  has far better driver support under X11 than Wayland.
    // -----------------------------------------------------------
#ifdef Q_OS_LINUX
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "xcb");
    }
    qputenv("QT_LOGGING_RULES", "qt.qpa.*=false;qt.qpa.xcb.*=false");
    // Force desktop GL (not software, not ES):
    if (qEnvironmentVariableIsEmpty("QT_OPENGL")) {
        qputenv("QT_OPENGL", "desktop");
    }
#endif

    QApplication app(argc, argv);
    app.setApplicationName("Qt + OpenGL Learning");

    MainWindow window;
    window.resize(1100, 750);
    window.show();

    return app.exec();
}