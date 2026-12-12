#include "mainwindow.h"
#include "glwidget.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QButtonGroup>
#include <QGroupBox>
#include <QLabel>
#include <QFrame>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    auto *central = new QWidget;
    auto *rootLayout = new QHBoxLayout(central);

    // --- Left: OpenGL viewport ---
    m_glWidget = new GLWidget;
    rootLayout->addWidget(m_glWidget, 1);

    // --- Right: panel ---
    auto *panel = new QWidget;
    panel->setFixedWidth(230);
    auto *panelLayout = new QVBoxLayout(panel);

    // ---- Demo buttons ----
    auto *demoBox = new QGroupBox("Demos");
    auto *demoLayout = new QVBoxLayout(demoBox);

    QStringList demoNames = {
        "1. Points", "2. Lines", "3. Circles", "4. Bezier Curves",
        "5. Sine Waves", "6. Spiral", "7. Everything"
    };
    auto *btnGroup = new QButtonGroup(this);
    for (int i = 0; i < demoNames.size(); ++i) {
        auto *b = new QPushButton(demoNames[i]);
        b->setCheckable(true);
        if (i == 0) b->setChecked(true);
        btnGroup->addButton(b, i);
        demoLayout->addWidget(b);
    }
    // ✅ Qt 5.15+: idClicked instead of deprecated buttonClicked(int)
    connect(btnGroup, &QButtonGroup::idClicked,
            this, &MainWindow::onDemoChanged);

    panelLayout->addWidget(demoBox);

    // ---- Camera Mode buttons ----
    auto *camBox = new QGroupBox("Camera Mode");
    auto *camLayout = new QVBoxLayout(camBox);

    struct CamEntry { const char *label; CameraMode mode; };
    const CamEntry camEntries[] = {
        { "Manual (mouse)",  CameraMode::Manual     },
        { "Auto Orbit",      CameraMode::AutoOrbit  },
        { "Trajectory Path", CameraMode::Flythrough },
        { "Cinematic",       CameraMode::Cinematic  },
    };

    m_cameraButtonGroup = new QButtonGroup(this);
    for (int i = 0; i < 4; ++i) {
        auto *btn = new QPushButton(camEntries[i].label);
        btn->setCheckable(true);
        if (i == 0) btn->setChecked(true);
        m_cameraButtonGroup->addButton(btn, i);
        camLayout->addWidget(btn);
    }
    panelLayout->addWidget(camBox);

    // ✅ Qt 5.15+: idClicked instead of deprecated buttonClicked(int)
    connect(m_cameraButtonGroup, &QButtonGroup::idClicked,
            this, [this](int id) {
        CameraMode modes[] = {
            CameraMode::Manual,
            CameraMode::AutoOrbit,
            CameraMode::Flythrough,
            CameraMode::Cinematic
        };
        m_glWidget->setCameraMode(modes[id]);
        m_glWidget->setFocus();
    });

    connect(m_glWidget, &GLWidget::cameraModeChanged,
            this, [this](CameraMode m) {
        int idx = static_cast<int>(m);
        if (auto *b = m_cameraButtonGroup->button(idx))
            b->setChecked(true);
    });

    // ---- Info ----
    auto *infoBox = new QGroupBox("Controls");
    auto *infoLayout = new QVBoxLayout(infoBox);
    m_infoLabel = new QLabel(
        "Right-drag: rotate camera\n"
        "Mouse wheel: zoom\n"
        "Left-drag: pan\n"
        "Space: next demo\n"
        "R: reset camera\n\n"
        "Auto camera modes fly the\n"
        "camera for you — drag the\n"
        "mouse to take back control.");
    m_infoLabel->setWordWrap(true);
    infoLayout->addWidget(m_infoLabel);
    panelLayout->addWidget(infoBox);

    m_fpsLabel = new QLabel("FPS: --");
    panelLayout->addWidget(m_fpsLabel);

    panelLayout->addStretch();
    rootLayout->addWidget(panel);

    setCentralWidget(central);

    connect(m_glWidget, &GLWidget::fpsUpdated,
            this, &MainWindow::onFpsUpdated);
}

void MainWindow::onFpsUpdated(float fps) {
    m_fpsLabel->setText(QString("FPS: %1").arg(fps, 0, 'f', 1));
}

void MainWindow::onDemoChanged(int index) {
    m_glWidget->setDemo(index);
    m_glWidget->setFocus();
}