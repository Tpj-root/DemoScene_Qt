// A tiny orbit camera.
//   • target is always at the origin
//   • yaw rotates around Y axis
//   • pitch tilts up/down
//   • distance controls zoom
// The camera MATRIX is what OpenGL applies to the modelview stack.

#ifndef CAMERA_H
#define CAMERA_H

#include <QOpenGLFunctions_2_1>

class OrbitCamera {
public:
    OrbitCamera();

    void apply(QOpenGLFunctions_2_1 *gl) const;
    void rotate(float dx, float dy);
    void zoom(float delta);
    void pan(float dx, float dy);
    void reset();

    float yaw()      const { return m_yaw; }
    float pitch()    const { return m_pitch; }
    float distance() const { return m_distance; }

private:
    float m_yaw;       // degrees, rotates around Y
    float m_pitch;     // degrees, tilts up/down
    float m_distance;  // units from origin
    float m_panX, m_panY;   // pan offset in camera space
};

#endif