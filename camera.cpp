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
    m_mode     = CameraMode::Manual;
    m_time     = 0.0f;
}

// ------------------------------------------------------------
//  Mode switching
// ------------------------------------------------------------
void OrbitCamera::setMode(CameraMode m) {
    if (m == m_mode) return;
    m_mode = m;
    m_time = 0.0f;                 // restart animation clock
    if (m_mode != CameraMode::Manual) {
        m_panX = m_panY = 0.0f;    // centre the view
    }
}

// ------------------------------------------------------------
//  Per-frame update for auto modes
// ------------------------------------------------------------
void OrbitCamera::update(float dt) {
    if (m_mode == CameraMode::Manual) return;

    m_time += dt;

    switch (m_mode) {

    // Smooth, constant-speed horizontal orbit
    case CameraMode::AutoOrbit:
        m_yaw      = m_time * 25.0f;
        m_pitch    = -30.0f;
        m_distance = 15.0f;
        break;

    // Dramatic 3D wandering path — fast, sweeping
    case CameraMode::Flythrough:
        m_yaw      = m_time * 30.0f
                   + 20.0f * sinf(m_time * 0.4f);
        m_pitch    = -35.0f
                   + 25.0f * sinf(m_time * 0.9f);
        m_distance = 10.0f
                   +  8.0f * sinf(m_time * 0.6f);
        break;

    // Very slow, meditative breathing orbit
    case CameraMode::Cinematic:
        m_yaw      = m_time * 12.0f
                   + 20.0f * sinf(m_time * 0.15f);
        m_pitch    = -25.0f
                   + 10.0f * sinf(m_time * 0.30f);
        m_distance = 14.0f
                   +  3.0f * sinf(m_time * 0.20f);
        break;

    case CameraMode::Manual:
        break;
    }
}

// ------------------------------------------------------------
//  Manual controls
// ------------------------------------------------------------
void OrbitCamera::rotate(float dx, float dy) {
    m_yaw   += dx * 0.4f;
    m_pitch += dy * 0.4f;
    m_pitch  = std::max(-89.0f, std::min(89.0f, m_pitch));
}

void OrbitCamera::zoom(float delta) {
    m_distance *= (delta > 0) ? 1.10f : 0.90f;
    m_distance  = std::max(1.0f, std::min(100.0f, m_distance));
}

void OrbitCamera::pan(float dx, float dy) {
    m_panX += dx * 0.02f;
    m_panY -= dy * 0.02f;
}

// ------------------------------------------------------------
//  Apply to OpenGL modelview (identical to old version)
// ------------------------------------------------------------
void OrbitCamera::apply(QOpenGLFunctions_2_1 *gl) const {
    gl->glLoadIdentity();
    gl->glTranslatef(m_panX, m_panY, -m_distance);
    gl->glRotatef(m_pitch, 1.0f, 0.0f, 0.0f);
    gl->glRotatef(m_yaw,   0.0f, 1.0f, 0.0f);
}

// ------------------------------------------------------------
//  World position for HUD / debug (inverse of apply)
// ------------------------------------------------------------
void OrbitCamera::worldPosition(float *outX, float *outY, float *outZ) const {
    const float D2R = (float)M_PI / 180.0f;
    float yawR   = m_yaw   * D2R;
    float pitchR = m_pitch * D2R;

    // Start at (0, 0, distance), then undo pitch, then undo yaw
    float x = 0.0f, y = 0.0f, z = m_distance;

    float ny = y * cosf(-pitchR) - z * sinf(-pitchR);
    float nz = y * sinf(-pitchR) + z * cosf(-pitchR);
    y = ny; z = nz;

    float nx = x * cosf(-yawR) + z * sinf(-yawR);
    nz       = -x * sinf(-yawR) + z * cosf(-yawR);
    x = nx; z = nz;

    *outX = x + m_panX;
    *outY = y + m_panY;
    *outZ = z;
}