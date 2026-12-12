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
    rootLayout->addWidget(m_glWidget, 1);   // stretch = 1 (takes most space)

    // --- Right: control panel ---
    auto *panel = new QWidget;
    panel->setFixedWidth(230);
    auto *panelLayout = new QVBoxLayout(panel);

    // Demo buttons
    auto *demoBox = new QGroupBox("Demos");
    auto *demoLayout = new QVBoxLayout(demoBox);

    QStringList demoNames = {
        "1. Points",
        "2. Lines",
        "3. Circles",
        "4. Bezier Curves",
        "5. Sine Waves",
        "6. Spiral",
        "7. Everything"
    };
    auto *btnGroup = new QButtonGroup(this);
    for (int i = 0; i < demoNames.size(); ++i) {
        auto *b = new QPushButton(demoNames[i]);
        b->setCheckable(true);
        if (i == 0) b->setChecked(true);
        btnGroup->addButton(b, i);
        demoLayout->addWidget(b);
    }
    connect(btnGroup, QOverload<int>::of(&QButtonGroup::buttonClicked),
            this, &MainWindow::onDemoChanged);

    panelLayout->addWidget(demoBox);

    // Info box
    auto *infoBox = new QGroupBox("Controls");
    auto *infoLayout = new QVBoxLayout(infoBox);
    m_infoLabel = new QLabel(
        "Right-drag: rotate camera\n"
        "Mouse wheel: zoom\n"
        "Left-drag: pan\n"
        "Space: next demo\n"
        "R: reset camera");
    m_infoLabel->setWordWrap(true);
    infoLayout->addWidget(m_infoLabel);
    panelLayout->addWidget(infoBox);

    // FPS
    m_fpsLabel = new QLabel("FPS: --");
    panelLayout->addWidget(m_fpsLabel);

    panelLayout->addStretch();
    rootLayout->addWidget(panel);

    setCentralWidget(central);

    // Connect GL widget signals
    connect(m_glWidget, &GLWidget::fpsUpdated, this, &MainWindow::onFpsUpdated);
}

void MainWindow::onFpsUpdated(float fps) {
    m_fpsLabel->setText(QString("FPS: %1").arg(fps, 0, 'f', 1));
}

void MainWindow::onDemoChanged(int index) {
    m_glWidget->setDemo(index);
    // keep focus on GL widget so keyboard works
    m_glWidget->setFocus();
}