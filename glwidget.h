// The OpenGL viewport. Handles:
//   • GL init / resize / paint
//   • Mouse input (orbit, zoom, pan)
//   • Keyboard shortcuts
//   • The current demo being shown
//   • The animation timer

#ifndef GLWIDGET_H
#define GLWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions_2_1>
#include <QPoint>
#include "camera.h"

class QTimer;

class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions_2_1 {
    Q_OBJECT
public:
    explicit GLWidget(QWidget *parent = nullptr);

    void setDemo(int index);

signals:
    void fpsUpdated(float fps);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void wheelEvent(QWheelEvent *e) override;
    void keyPressEvent(QKeyEvent *e) override;

private slots:
    void tick();

private:
    // Setup helpers
    void setupProjection(float aspect);
    void setupModelview();

    // The 7 demos
    void drawPointsDemo();
    void drawLinesDemo();
    void drawCirclesDemo();
    void drawBezierDemo();
    void drawSineDemo();
    void drawSpiralDemo();
    void drawEverythingDemo();

    // State
    OrbitCamera m_camera;
    int         m_demoIndex = 0;
    float       m_animTime  = 0.0f;

    // Mouse input
    QPoint m_lastMouse;
    bool   m_leftDown = false;
    bool   m_rightDown = false;

    // FPS
    QTimer   *m_timer = nullptr;
    int       m_fpsFrameCounter = 0;
    float     m_fpsAccum = 0.0f;
};

#endif