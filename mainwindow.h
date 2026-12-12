// Just a QMainWindow wrapper. Holds the GLWidget in the centre
// and a small side panel with buttons to switch demos.

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class GLWidget;
class QLabel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onFpsUpdated(float fps);
    void onDemoChanged(int index);

private:
    GLWidget *m_glWidget = nullptr;
    QLabel   *m_fpsLabel = nullptr;
    QLabel   *m_infoLabel = nullptr;
    class QButtonGroup *m_cameraButtonGroup = nullptr;
};

#endif