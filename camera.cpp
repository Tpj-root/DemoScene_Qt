#include "camera.h"
#include <QtMath>
#include <algorithm>

OrbitCamera::OrbitCamera() { reset(); }

void OrbitCamera::reset() {
    m_yaw      = 45.0f;
    m_pitch    = -30.0f;
    m_distance = 15.0f;
    m_panX     = 0.0f;
    m_panY     = 0.0f;
}

void OrbitCamera::rotate(float dx, float dy) {
    m_yaw   += dx * 0.4f;
    m_pitch += dy * 0.4f;
    m_pitch = std::max(-89.0f, std::min(89.0f, m_pitch));
}

void OrbitCamera::zoom(float delta) {
    m_distance *= (delta > 0) ? 1.10f : 0.90f;
    m_distance = std::max(1.0f, std::min(100.0f, m_distance));
}

void OrbitCamera::pan(float dx, float dy) {
    m_panX += dx * 0.02f;
    m_panY -= dy * 0.02f;
}

void OrbitCamera::apply(QOpenGLFunctions_2_1 *gl) const {
    gl->glLoadIdentity();
    gl->glTranslatef(m_panX, m_panY, -m_distance);
    gl->glRotatef(m_pitch, 1.0f, 0.0f, 0.0f);
    gl->glRotatef(m_yaw,   0.0f, 1.0f, 0.0f);
}