// Orbit camera with 4 modes:
//   Manual       – user drags with mouse (original behaviour)
//   AutoOrbit    – constant smooth orbit around the scene
//   Flythrough   – dramatic 3D sweeping "trajectory path" camera
//   Cinematic    – slow, calm breathing orbit
//
// When in any auto mode, call update(dt) each frame.
// The camera internally tracks a time counter and re-derives
// yaw / pitch / distance, so apply() works unchanged.

#ifndef CAMERA_H
#define CAMERA_H

#include <QOpenGLFunctions_2_1>

enum class CameraMode {
    Manual,
    AutoOrbit,
    Flythrough,
    Cinematic
};

class OrbitCamera {
public:
    OrbitCamera();

    // --- Mode control ---
    void       setMode(CameraMode m);
    CameraMode mode() const { return m_mode; }

    // --- Frame update: advances any active auto mode ---
    void update(float dt);

    // --- Applied to the OpenGL modelview stack (unchanged) ---
    void apply(QOpenGLFunctions_2_1 *gl) const;

    // --- Manual input (only effective in Manual mode) ---
    void rotate(float dx, float dy);
    void zoom(float delta);
    void pan(float dx, float dy);
    void reset();

    float yaw()      const { return m_yaw; }
    float pitch()    const { return m_pitch; }
    float distance() const { return m_distance; }

    // --- Compute current world-space camera position ---
    void worldPosition(float *x, float *y, float *z) const;

private:
    float m_yaw;
    float m_pitch;
    float m_distance;
    float m_panX, m_panY;

    CameraMode m_mode = CameraMode::Manual;
    float      m_time = 0.0f;    // seconds since mode entered
};

#endif