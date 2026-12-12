// The OpenGL viewport.
//   • Requests a private 2.1 compat format (doesn't rely on QApplication default)
//   • Verifies the context and reports errors visibly
//   • Handles orbit camera, 7 demos, and 4 camera modes

#ifndef GLWIDGET_H
#define GLWIDGET_H

#include <QOpenGLWidget>
#include <QOpenGLFunctions_2_1>
#include <QPoint>
#include <QString>
#include "camera.h"

class QTimer;

class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions_2_1 {
    Q_OBJECT
public:
    explicit GLWidget(QWidget *parent = nullptr);

    void setDemo(int index);
    void setCameraMode(CameraMode mode);
    CameraMode cameraMode() const { return m_camera.mode(); }

signals:
    void fpsUpdated(float fps);
    void cameraModeChanged(CameraMode mode);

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
    void setupProjection(float aspect);
    void setupModelview();

    // Demos
    void drawPointsDemo();
    void drawLinesDemo();
    void drawCirclesDemo();
    void drawBezierDemo();
    void drawSineDemo();
    void drawSpiralDemo();
    void drawEverythingDemo();

    // Fallback shown if GL init fails
    void drawFallbackError();

    // State
    OrbitCamera m_camera;
    int         m_demoIndex = 0;
    float       m_animTime  = 0.0f;

    QPoint m_lastMouse;
    bool   m_leftDown  = false;
    bool   m_rightDown = false;

    QTimer *m_timer = nullptr;
    int     m_fpsFrameCounter = 0;
    float   m_fpsAccum = 0.0f;

    // GL health
    bool    m_glReady   = false;
    QString m_glError;
    QString m_glInfo;
};

#endif