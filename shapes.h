// All drawing primitives in one place.
// Each function is small, self-contained, and does exactly one thing.
// This is where you learn how OpenGL actually draws things.

#ifndef SHAPES_H
#define SHAPES_H

#include <QOpenGLFunctions_2_1>

namespace shapes {

// --- Background helpers ---
void drawAxes (QOpenGLFunctions_2_1 *gl, float size = 2.0f);
void drawGrid (QOpenGLFunctions_2_1 *gl, int halfLines = 10, float spacing = 1.0f);

// --- Points / dots ---
void drawPoint(QOpenGLFunctions_2_1 *gl,
               float x, float y, float z,
               float r, float g, float b,
               float size = 6.0f);

void drawPointCloud(QOpenGLFunctions_2_1 *gl, int count, int seed);

// --- Lines ---
void drawLine(QOpenGLFunctions_2_1 *gl,
              float x1, float y1, float z1,
              float x2, float y2, float z2,
              float r, float g, float b,
              float width = 1.0f);

void drawLineStrip(QOpenGLFunctions_2_1 *gl,
                   const float *xyz, int pointCount,
                   float r, float g, float b,
                   float width = 1.0f);

// --- Curves ---
void drawCircle(QOpenGLFunctions_2_1 *gl,
                float cx, float cy, float cz, float radius,
                float r, float g, float b,
                int segments = 48);

void drawBezierCurve(QOpenGLFunctions_2_1 *gl,
                     // 4 control points (cubic Bezier)
                     float p0x, float p0y, float p0z,
                     float p1x, float p1y, float p1z,
                     float p2x, float p2y, float p2z,
                     float p3x, float p3y, float p3z,
                     float r, float g, float b,
                     int segments = 40);

void drawSineWave(QOpenGLFunctions_2_1 *gl,
                  float amplitude, float frequency, float length,
                  float r, float g, float b,
                  int segments = 128);

void drawSpiral(QOpenGLFunctions_2_1 *gl,
                float maxRadius, int turns,
                float r, float g, float b,
                int segmentsPerTurn = 48);

} // namespace shapes

#endif