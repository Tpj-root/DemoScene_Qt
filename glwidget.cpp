#include "glwidget.h"
#include "shapes.h"

#include <QTimer>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QtMath>

GLWidget::GLWidget(QWidget *parent) : QOpenGLWidget(parent) {
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);

    // 60 Hz animation timer
    m_timer = new QTimer(this);
    m_timer->setInterval(16);                // ~62 fps
    connect(m_timer, &QTimer::timeout, this, &GLWidget::tick);
    m_timer->start();
}

void GLWidget::setDemo(int index) {
    m_demoIndex = qBound(0, index, 6);
    update();
}

// ============================================================
//  OpenGL setup
// ============================================================

void GLWidget::initializeGL() {
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(0.09f, 0.10f, 0.14f, 1.0f);   // dark blue-grey background
}

void GLWidget::resizeGL(int /*w*/, int /*h*/) {
    // Projection is set inside paintGL so aspect is always correct
}

void GLWidget::setupProjection(float aspect) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // Perspective via glFrustum — classic GL 2.1 way
    const float zNear = 0.1f;
    const float zFar  = 200.0f;
    const float fovY  = 45.0f * M_PI / 180.0f;

    float top   = zNear * tanf(fovY / 2.0f);
    float right = top * aspect;
    glFrustum(-right, right, -top, top, zNear, zFar);
}

void GLWidget::setupModelview() {
    glMatrixMode(GL_MODELVIEW);
    m_camera.apply(this);        // OrbitCamera writes to modelview
}

// ============================================================
//  Frame render
// ============================================================

void GLWidget::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    float aspect = (float)width() / qMax(1, height());
    setupProjection(aspect);
    setupModelview();

    // Common background
    shapes::drawGrid(this, 10, 1.0f);
    shapes::drawAxes(this, 2.0f);

    // Demo specific
    switch (m_demoIndex) {
    case 0: drawPointsDemo();     break;
    case 1: drawLinesDemo();      break;
    case 2: drawCirclesDemo();    break;
    case 3: drawBezierDemo();     break;
    case 4: drawSineDemo();       break;
    case 5: drawSpiralDemo();     break;
    case 6: drawEverythingDemo(); break;
    }
}

// ============================================================
//  DEMO 1: Points / dots
// ============================================================

void GLWidget::drawPointsDemo() {
    // A row of growing dots
    for (int i = 0; i < 20; ++i) {
        float x = -5.0f + i * 0.5f;
        float t = (float)i / 19.0f;     // 0 → 1
        shapes::drawPoint(this, x, 3.0f, 0.0f,
                          1.0f - t, 0.4f, t,     // colour ramp
                          4.0f + i * 1.2f);
    }

    // A floating point cloud
    shapes::drawPointCloud(this, 500, 42);

    // A few coloured dots for contrast
    shapes::drawPoint(this,  0, 0, 0, 1, 1, 1, 12);
    shapes::drawPoint(this,  2, 1, 2, 1, 0, 0, 10);
    shapes::drawPoint(this, -2, 1, 2, 0, 1, 0, 10);
    shapes::drawPoint(this,  2, 1,-2, 0, 0, 1, 10);
}

// ============================================================
//  DEMO 2: Lines
// ============================================================

void GLWidget::drawLinesDemo() {
    // Fan of lines from origin
    for (int i = 0; i < 16; ++i) {
        float angle = 2.0f * M_PI * i / 16;
        float x = 6.0f * cosf(angle);
        float z = 6.0f * sinf(angle);
        shapes::drawLine(this, 0, 0.1f, 0, x, 0.1f, z,
                         (i % 3) == 0 ? 1.0f : 0.3f,
                         (i % 3) == 1 ? 1.0f : 0.3f,
                         (i % 3) == 2 ? 1.0f : 0.3f,
                         1.0f + i * 0.1f);
    }

    // Zig-zag polylines of varying widths
    float zigzag[] = {
        -6, 2, 0,  -4, 4, 0,  -2, 2, 0,   0, 4, 0,
         2, 2, 0,   4, 4, 0,   6, 2, 0
    };
    shapes::drawLineStrip(this, zigzag, 7, 1.0f, 0.8f, 0.2f, 3.0f);

    // Vertical width test
    for (int i = 0; i < 5; ++i) {
        float x = -4 + i * 2;
        shapes::drawLine(this, x, -3, 0, x, 3, 0,
                         0.4f, 0.8f, 1.0f, (float)(i + 1));
    }
}

// ============================================================
//  DEMO 3: Circles
// ============================================================

void GLWidget::drawCirclesDemo() {
    // Concentric circles in the XY plane
    for (int i = 1; i <= 5; ++i) {
        shapes::drawCircle(this, 0, 0.5f, 0,
                           i * 1.2f,
                           1.0f - i * 0.15f,
                           i * 0.15f,
                           0.4f + i * 0.10f,
                           64);
    }

    // A circle rotated to XZ plane (drone hovering)
    glPushMatrix();
        glTranslatef(6, 1, 0);
        glRotatef(90, 1, 0, 0);   // lay flat
        shapes::drawCircle(this, 0, 0, 0, 1.5f,
                           0.3f, 0.9f, 1.0f, 64);
    glPopMatrix();

    // A pulsing circle driven by m_animTime
    float pulse = 1.0f + 0.3f * sinf(m_animTime * 3.0f);
    shapes::drawCircle(this, -6, 1, 0, 1.5f * pulse,
                       1.0f, 0.4f, 0.9f, 64);
}

// ============================================================
//  DEMO 4: Bezier curves
// ============================================================

void GLWidget::drawBezierDemo() {
    // A static "arch"
    shapes::drawBezierCurve(this,
        -6, 0, 0,
        -3, 5, 0,
         3, 5, 0,
         6, 0, 0,
         1.0f, 0.6f, 0.2f);

    // Animated S-curve — control points move with m_animTime
    float sway = sinf(m_animTime * 1.5f) * 2.0f;
    shapes::drawBezierCurve(this,
        -6, 3, 4,
        -3 + sway, 6, 4,
         3 - sway, 6, 4,
         6, 3, 4,
         0.4f, 0.9f, 0.6f);

    // A tighter wave — small sway
    shapes::drawBezierCurve(this,
        -6, 0, -4,
        -3, 8, -4,
         3,-4, -4,
         6, 4, -4,
         0.5f, 0.6f, 1.0f);
}

// ============================================================
//  DEMO 5: Sine waves
// ============================================================

void GLWidget::drawSineDemo() {
    // Three stacked sine waves at different frequencies
    float phase = m_animTime * 2.0f;

    // Draw each wave offset slightly so they don't overlap
    // (we only animate them by shifting along X)

    glPushMatrix();
        glTranslatef(sinf(phase) * 0.5f, 0, 0);
        shapes::drawSineWave(this, 1.5f, 2.0f, 12.0f,
                             1.0f, 0.4f, 0.4f, 200);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(0, 2, 0);
        glTranslatef(sinf(phase * 1.5f) * 0.5f, 0, 0);
        shapes::drawSineWave(this, 1.0f, 4.0f, 12.0f,
                             0.4f, 1.0f, 0.5f, 200);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(0, 4, 0);
        glTranslatef(sinf(phase * 2.0f) * 0.5f, 0, 0);
        shapes::drawSineWave(this, 0.7f, 6.0f, 12.0f,
                             0.4f, 0.6f, 1.0f, 200);
    glPopMatrix();
}

// ============================================================
//  DEMO 6: Spiral (3D)
// ============================================================

void GLWidget::drawSpiralDemo() {
    // Two spirals side by side, one spinning "in", one spinning "out"
    shapes::drawSpiral(this, 5.0f, 5,
                       1.0f, 0.4f, 0.2f,
                       64);

    glPushMatrix();
        glTranslatef(8, 0, 0);
        glRotatef(180, 0, 1, 0);   // mirror
        shapes::drawSpiral(this, 5.0f, 5,
                           0.3f, 0.7f, 1.0f,
                           64);
    glPopMatrix();
}

// ============================================================
//  DEMO 7: Everything at once
// ============================================================

void GLWidget::drawEverythingDemo() {
    // Dots
    for (int i = 0; i < 10; ++i) {
        shapes::drawPoint(this, -4.0f + i * 0.9f, 5.0f, 0,
                          1.0f, 0.6f + i * 0.03f, 0.2f, 8.0f);
    }

    // Lines forming a star
    for (int i = 0; i < 5; ++i) {
        float a = 2.0f * M_PI * i / 5 - M_PI / 2;
        float b = 2.0f * M_PI * ((i + 2) % 5) / 5 - M_PI / 2;
        shapes::drawLine(this,
            3 * cosf(a), 3 * sinf(a), 0,
            3 * cosf(b), 3 * sinf(b), 0,
            1.0f, 0.8f, 0.3f, 2.0f);
    }

    // Circle at base
    shapes::drawCircle(this, 0, 0, 0, 5.0f,
                       0.3f, 0.9f, 1.0f, 64);

    // Bezier overhead
    shapes::drawBezierCurve(this,
        -5, 6, 4,   -2, 10, 4,   2, 10, 4,   5, 6, 4,
        1.0f, 0.4f, 0.9f);

    // Spiral on the side
    glPushMatrix();
        glTranslatef(-8, 0, 0);
        shapes::drawSpiral(this, 3.0f, 3, 0.6f, 0.9f, 0.4f, 48);
    glPopMatrix();

    // Animated sine wave on the other side
    glPushMatrix();
        glTranslatef(8, 5 + sinf(m_animTime) * 0.3f, 0);
        shapes::drawSineWave(this, 1.0f, 3.0f, 6.0f,
                             1.0f, 0.5f, 0.5f, 128);
    glPopMatrix();
}

// ============================================================
//  Input handling
// ============================================================

void GLWidget::mousePressEvent(QMouseEvent *e) {
    if (e->button() == Qt::LeftButton)  m_leftDown  = true;
    if (e->button() == Qt::RightButton) m_rightDown = true;
    m_lastMouse = e->pos();
}

void GLWidget::mouseMoveEvent(QMouseEvent *e) {
    QPoint delta = e->pos() - m_lastMouse;
    m_lastMouse  = e->pos();

    if (m_rightDown) {
        m_camera.rotate(delta.x(), delta.y());
        update();
    }
    if (m_leftDown) {
        m_camera.pan(delta.x(), delta.y());
        update();
    }
}

void GLWidget::mouseReleaseEvent(QMouseEvent *e) {
    if (e->button() == Qt::LeftButton)  m_leftDown  = false;
    if (e->button() == Qt::RightButton) m_rightDown = false;
}

void GLWidget::wheelEvent(QWheelEvent *e) {
    m_camera.zoom(e->angleDelta().y());
    update();
}

void GLWidget::keyPressEvent(QKeyEvent *e) {
    if (e->key() == Qt::Key_R) {
        m_camera.reset();
        update();
    }
    else if (e->key() == Qt::Key_Space) {
        m_demoIndex = (m_demoIndex + 1) % 7;
        update();
    }
    else {
        QOpenGLWidget::keyPressEvent(e);
    }
}

// ============================================================
//  Animation tick (called by QTimer ~60 Hz)
// ============================================================

void GLWidget::tick() {
    m_animTime += 0.016f;       // ~1/60 sec

    // FPS calculation (averaged over 0.5 s)
    m_fpsFrameCounter++;
    m_fpsAccum += 0.016f;
    if (m_fpsAccum >= 0.5f) {
        emit fpsUpdated(m_fpsFrameCounter / m_fpsAccum);
        m_fpsFrameCounter = 0;
        m_fpsAccum = 0.0f;
    }

    update();   // schedule repaint
}