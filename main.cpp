// Entry point. Sets up an OpenGL 2.1 compatibility context,
// which lets us use the simple glBegin/glEnd immediate-mode API —
// perfect for learning, because every vertex is visible in code.

#include <QApplication>
#include <QSurfaceFormat>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    // Request an OpenGL 2.1 context so glBegin/glEnd works.
    QSurfaceFormat fmt;
    fmt.setVersion(2, 1);
    fmt.setProfile(QSurfaceFormat::CompatibilityProfile);
    fmt.setDepthBufferSize(24);
    fmt.setSamples(4);                  // 4x multisampling = smoother lines
    QSurfaceFormat::setDefaultFormat(fmt);

    QApplication app(argc, argv);
    app.setApplicationName("Qt + OpenGL Learning");

    MainWindow window;
    window.resize(1100, 750);
    window.show();

    return app.exec();
}