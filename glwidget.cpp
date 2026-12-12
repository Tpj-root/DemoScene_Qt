#include "glwidget.h"
#include "shapes.h"

#include <QTimer>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QPainter>
#include <QtMath>
#include <QDebug>

GLWidget::GLWidget(QWidget *parent) : QOpenGLWidget(parent) {
    // -----------------------------------------------------------
    //  Force THIS widget to get a 2.1 compat context.
    //  Do not rely on QApplication::setDefaultFormat() alone —
    //  on some systems the default is ignored by QOpenGLWidget.
    // -----------------------------------------------------------
    QSurfaceFormat fmt;
    fmt.setRenderableType(QSurfaceFormat::OpenGL);
    fmt.setVersion(2, 1);
    fmt.setProfile(QSurfaceFormat::CompatibilityProfile);
    fmt.setDepthBufferSize(24);
    fmt.setStencilBufferSize(8);
    fmt.setSamples(4);
    fmt.setSwapBehavior(QSurfaceFormat::DoubleBuffer);
    setFormat(fmt);

    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);

    m_timer = new QTimer(this);
    m_timer->setInterval(16);
    connect(m_timer, &QTimer::timeout, this, &GLWidget::tick);
    m_timer->start();
}

void GLWidget::setDemo(int index) {
    m_demoIndex = qBound(0, index, 6);
    update();
}

void GLWidget::setCameraMode(CameraMode mode) {
    m_camera.setMode(mode);
    update();
}

// ============================================================
//  GL INIT — includes diagnostics and failure detection
// ============================================================

void GLWidget::initializeGL() {
    // -----------------------------------------------------------
    //  Step 1: init the function table for OpenGL 2.1
    // -----------------------------------------------------------
    bool ok = initializeOpenGLFunctions();

    // -----------------------------------------------------------
    //  Step 2: inspect the ACTUAL context we got
    // -----------------------------------------------------------
    const QSurfaceFormat actual = format();
    QOpenGLContext *ctx = context();

    QString info = QString(
        "GL version: %1.%2  profile: %3\n"
        "Context format: %4.%5 %6\n"
        "Vendor: %7\n"
        "Renderer: %8")
        .arg(ctx ? ctx->format().majorVersion() : -1)
        .arg(ctx ? ctx->format().minorVersion() : -1)
        .arg(ctx ? (int)ctx->format().profile() : -1)
        .arg(actual.majorVersion())
        .arg(actual.minorVersion())
        .arg((int)actual.profile())
        .arg(ok ? QString::fromLatin1((const char*)glGetString(GL_VENDOR))   : "?")
        .arg(ok ? QString::fromLatin1((const char*)glGetString(GL_RENDERER)) : "?");

    qInfo().noquote() << "[GLWidget]" << info;

    m_glInfo = info;

    // -----------------------------------------------------------
    //  Step 3: decide if we can actually draw
    // -----------------------------------------------------------
    if (!ok) {
        m_glReady = false;
        m_glError = "Could not initialize OpenGL 2.1 functions.\n"
                    "Try launching with QT_QPA_PLATFORM=xcb\n"
                    "or run with LIBGL_ALWAYS_SOFTWARE=1";
        qWarning() << "[GLWidget]" << m_glError;
        return;
    }

    // Check for a desktop-compatible context (not ES)
    if (ctx && ctx->format().renderableType() != QSurfaceFormat::OpenGL) {
        m_glReady = false;
        m_glError = QString("Got a non-desktop renderable type (%1).\n"
                            "Please install/launch with a desktop OpenGL driver.")
                        .arg((int)ctx->format().renderableType());
        qWarning() << "[GLWidget]" << m_glError;
        return;
    }

    // All good — set up GL state
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glClearColor(0.09f, 0.10f, 0.14f, 1.0f);

    m_glReady = true;
    m_glError.clear();
}

void GLWidget::resizeGL(int w, int h) {
    if (!m_glReady) return;
    // Defensive — QOpenGLWidget normally does this for us
    glViewport(0, 0,
               w * devicePixelRatioF(),
               h * devicePixelRatioF());
}

// ============================================================
//  Frame render
// ============================================================

void GLWidget::paintGL() {
    // If GL isn't healthy, draw a Qt-painter error message instead.
    if (!m_glReady) {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(rect(), QColor(30, 20, 20));
        p.setPen(QColor(255, 180, 120));
        p.drawText(rect().adjusted(20, 20, -20, -20),
                   Qt::AlignTop | Qt::AlignLeft | Qt::TextWordWrap,
                   "⚠ OpenGL not available\n\n" + m_glError);
        return;
    }

    // Set clear colour every frame — some drivers reset state
    glClearColor(0.09f, 0.10f, 0.14f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    float aspect = (float)width() / qMax(1, height());
    setupProjection(aspect);
    setupModelview();

    shapes::drawGrid(this, 10, 1.0f);
    shapes::drawAxes(this, 2.0f);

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

void GLWidget::setupProjection(float aspect) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    const float zNear = 0.1f;
    const float zFar  = 200.0f;
    const float fovY  = 45.0f * M_PI / 180.0f;

    float top   = zNear * tanf(fovY / 2.0f);
    float right = top * aspect;
    glFrustum(-right, right, -top, top, zNear, zFar);
}

void GLWidget::setupModelview() {
    glMatrixMode(GL_MODELVIEW);
    m_camera.apply(this);
}

// ============================================================
//  DEMO 1: Points
// ============================================================

void GLWidget::drawPointsDemo() {
    for (int i = 0; i < 20; ++i) {
        float x = -5.0f + i * 0.5f;
        float t = (float)i / 19.0f;
        shapes::drawPoint(this, x, 3.0f, 0.0f,
                          1.0f - t, 0.4f, t,
                          4.0f + i * 1.2f);
    }
    shapes::drawPointCloud(this, 500, 42);
    shapes::drawPoint(this,  0, 0, 0, 1, 1, 1, 12);
    shapes::drawPoint(this,  2, 1, 2, 1, 0, 0, 10);
    shapes::drawPoint(this, -2, 1, 2, 0, 1, 0, 10);
    shapes::drawPoint(this,  2, 1,-2, 0, 0, 1, 10);
}

// ============================================================
//  DEMO 2: Lines
// ============================================================

void GLWidget::drawLinesDemo() {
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
    float zigzag[] = {
        -6, 2, 0,  -4, 4, 0,  -2, 2, 0,   0, 4, 0,
         2, 2, 0,   4, 4, 0,   6, 2, 0
    };
    shapes::drawLineStrip(this, zigzag, 7, 1.0f, 0.8f, 0.2f, 3.0f);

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
    for (int i = 1; i <= 5; ++i) {
        shapes::drawCircle(this, 0, 0.5f, 0,
                           i * 1.2f,
                           1.0f - i * 0.15f,
                           i * 0.15f,
                           0.4f + i * 0.10f,
                           64);
    }
    glPushMatrix();
        glTranslatef(6, 1, 0);
        glRotatef(90, 1, 0, 0);
        shapes::drawCircle(this, 0, 0, 0, 1.5f,
                           0.3f, 0.9f, 1.0f, 64);
    glPopMatrix();

    float pulse = 1.0f + 0.3f * sinf(m_animTime * 3.0f);
    shapes::drawCircle(this, -6, 1, 0, 1.5f * pulse,
                       1.0f, 0.4f, 0.9f, 64);
}

// ============================================================
//  DEMO 4: Bezier
// ============================================================

void GLWidget::drawBezierDemo() {
    shapes::drawBezierCurve(this,
        -6, 0, 0,   -3, 5, 0,    3, 5, 0,    6, 0, 0,
        1.0f, 0.6f, 0.2f);

    float sway = sinf(m_animTime * 1.5f) * 2.0f;
    shapes::drawBezierCurve(this,
        -6, 3, 4,   -3 + sway, 6, 4,    3 - sway, 6, 4,    6, 3, 4,
        0.4f, 0.9f, 0.6f);

    shapes::drawBezierCurve(this,
        -6, 0, -4,  -3, 8, -4,   3,-4, -4,   6, 4, -4,
        0.5f, 0.6f, 1.0f);
}

// ============================================================
//  DEMO 5: Sine
// ============================================================

void GLWidget::drawSineDemo() {
    float phase = m_animTime * 2.0f;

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
//  DEMO 6: Spiral
// ============================================================

void GLWidget::drawSpiralDemo() {
    shapes::drawSpiral(this, 5.0f, 5, 1.0f, 0.4f, 0.2f, 64);

    glPushMatrix();
        glTranslatef(8, 0, 0);
        glRotatef(180, 0, 1, 0);
        shapes::drawSpiral(this, 5.0f, 5, 0.3f, 0.7f, 1.0f, 64);
    glPopMatrix();
}

// ============================================================
//  DEMO 7: Everything
// ============================================================

void GLWidget::drawEverythingDemo() {
    for (int i = 0; i < 10; ++i)
        shapes::drawPoint(this, -4.0f + i * 0.9f, 5.0f, 0,
                          1.0f, 0.6f + i * 0.03f, 0.2f, 8.0f);

    for (int i = 0; i < 5; ++i) {
        float a = 2.0f * M_PI * i / 5 - M_PI / 2;
        float b = 2.0f * M_PI * ((i + 2) % 5) / 5 - M_PI / 2;
        shapes::drawLine(this,
            3 * cosf(a), 3 * sinf(a), 0,
            3 * cosf(b), 3 * sinf(b), 0,
            1.0f, 0.8f, 0.3f, 2.0f);
    }

    shapes::drawCircle(this, 0, 0, 0, 5.0f,
                       0.3f, 0.9f, 1.0f, 64);

    shapes::drawBezierCurve(this,
        -5, 6, 4,   -2, 10, 4,   2, 10, 4,   5, 6, 4,
        1.0f, 0.4f, 0.9f);

    glPushMatrix();
        glTranslatef(-8, 0, 0);
        shapes::drawSpiral(this, 3.0f, 3, 0.6f, 0.9f, 0.4f, 48);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(8, 5 + sinf(m_animTime) * 0.3f, 0);
        shapes::drawSineWave(this, 1.0f, 3.0f, 6.0f,
                             1.0f, 0.5f, 0.5f, 128);
    glPopMatrix();
}

// ============================================================
//  Input
// ============================================================

void GLWidget::mousePressEvent(QMouseEvent *e) {
    if (e->button() == Qt::LeftButton)  m_leftDown  = true;
    if (e->button() == Qt::RightButton) m_rightDown = true;
    m_lastMouse = e->pos();
}

void GLWidget::mouseMoveEvent(QMouseEvent *e) {
    if ((m_leftDown || m_rightDown) &&
        m_camera.mode() != CameraMode::Manual) {
        m_camera.setMode(CameraMode::Manual);
        emit cameraModeChanged(CameraMode::Manual);
    }

    QPoint delta = e->pos() - m_lastMouse;
    m_lastMouse  = e->pos();

    if (m_rightDown) { m_camera.rotate(delta.x(), delta.y()); update(); }
    if (m_leftDown)  { m_camera.pan(delta.x(), delta.y());    update(); }
}

void GLWidget::mouseReleaseEvent(QMouseEvent *e) {
    if (e->button() == Qt::LeftButton)  m_leftDown  = false;
    if (e->button() == Qt::RightButton) m_rightDown = false;
}

void GLWidget::wheelEvent(QWheelEvent *e) {
    if (m_camera.mode() != CameraMode::Manual) {
        m_camera.setMode(CameraMode::Manual);
        emit cameraModeChanged(CameraMode::Manual);
    }
    m_camera.zoom(e->angleDelta().y());
    update();
}

void GLWidget::keyPressEvent(QKeyEvent *e) {
    if (e->key() == Qt::Key_R) {
        m_camera.reset();
        update();
    } else if (e->key() == Qt::Key_Space) {
        m_demoIndex = (m_demoIndex + 1) % 7;
        update();
    } else {
        QOpenGLWidget::keyPressEvent(e);
    }
}

// ============================================================
//  Animation tick
// ============================================================

void GLWidget::tick() {
    m_animTime += 0.016f;
    m_camera.update(0.016f);

    m_fpsFrameCounter++;
    m_fpsAccum += 0.016f;
    if (m_fpsAccum >= 0.5f) {
        emit fpsUpdated(m_fpsFrameCounter / m_fpsAccum);
        m_fpsFrameCounter = 0;
        m_fpsAccum = 0.0f;
    }

    update();
}