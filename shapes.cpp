#include "shapes.h"
#include <QtMath>
#include <cmath>

namespace shapes {

// ============================================================
//  BACKGROUND
// ============================================================

void drawAxes(QOpenGLFunctions_2_1 *gl, float size) {
    gl->glLineWidth(2.0f);
    gl->glBegin(GL_LINES);
        gl->glColor3f(1, 0, 0);   // X = red
        gl->glVertex3f(0, 0, 0);
        gl->glVertex3f(size, 0, 0);

        gl->glColor3f(0, 1, 0);   // Y = green
        gl->glVertex3f(0, 0, 0);
        gl->glVertex3f(0, size, 0);

        gl->glColor3f(0, 0, 1);   // Z = blue
        gl->glVertex3f(0, 0, 0);
        gl->glVertex3f(0, 0, size);
    gl->glEnd();
}

void drawGrid(QOpenGLFunctions_2_1 *gl, int halfLines, float spacing) {
    gl->glLineWidth(1.0f);
    gl->glColor3f(0.25f, 0.25f, 0.30f);   // dim grey
    gl->glBegin(GL_LINES);

    float extent = halfLines * spacing;

    for (int i = -halfLines; i <= halfLines; ++i) {
        float p = i * spacing;
        // line parallel to Z axis
        gl->glVertex3f(p, 0, -extent);
        gl->glVertex3f(p, 0,  extent);
        // line parallel to X axis
        gl->glVertex3f(-extent, 0, p);
        gl->glVertex3f( extent, 0, p);
    }
    gl->glEnd();
}

// ============================================================
//  POINTS / DOTS
// ============================================================

void drawPoint(QOpenGLFunctions_2_1 *gl,
               float x, float y, float z,
               float r, float g, float b, float size)
{
    gl->glPointSize(size);
    gl->glBegin(GL_POINTS);
        gl->glColor3f(r, g, b);
        gl->glVertex3f(x, y, z);
    gl->glEnd();
}

void drawPointCloud(QOpenGLFunctions_2_1 *gl, int count, int seed) {
    // Simple pseudo-random dot cloud (deterministic for learning)
    unsigned int s = (unsigned int)seed;
    auto rand01 = [&s]() {
        s = s * 1103515245u + 12345u;
        return (float)((s >> 16) & 0x7FFF) / 32767.0f;
    };

    gl->glPointSize(4.0f);
    gl->glBegin(GL_POINTS);
    for (int i = 0; i < count; ++i) {
        float x = rand01() * 10.0f - 5.0f;
        float y = rand01() * 6.0f;
        float z = rand01() * 10.0f - 5.0f;
        gl->glColor3f(rand01(), rand01(), rand01());  // rainbow!
        gl->glVertex3f(x, y, z);
    }
    gl->glEnd();
}

// ============================================================
//  LINES
// ============================================================

void drawLine(QOpenGLFunctions_2_1 *gl,
              float x1, float y1, float z1,
              float x2, float y2, float z2,
              float r, float g, float b, float width)
{
    gl->glLineWidth(width);
    gl->glBegin(GL_LINES);
        gl->glColor3f(r, g, b);
        gl->glVertex3f(x1, y1, z1);
        gl->glVertex3f(x2, y2, z2);
    gl->glEnd();
}

void drawLineStrip(QOpenGLFunctions_2_1 *gl,
                   const float *xyz, int pointCount,
                   float r, float g, float b, float width)
{
    gl->glLineWidth(width);
    gl->glBegin(GL_LINE_STRIP);
        gl->glColor3f(r, g, b);
        for (int i = 0; i < pointCount; ++i) {
            gl->glVertex3f(xyz[i*3+0], xyz[i*3+1], xyz[i*3+2]);
        }
    gl->glEnd();
}

// ============================================================
//  CURVES
// ============================================================

void drawCircle(QOpenGLFunctions_2_1 *gl,
                float cx, float cy, float cz, float radius,
                float r, float g, float b, int segments)
{
    gl->glLineWidth(2.0f);
    gl->glBegin(GL_LINE_LOOP);      // like LINE_STRIP but auto-closes
        gl->glColor3f(r, g, b);
        for (int i = 0; i < segments; ++i) {
            float angle = 2.0f * M_PI * i / segments;
            gl->glVertex3f(cx + radius * cosf(angle),
                           cy + radius * sinf(angle),
                           cz);
        }
    gl->glEnd();
}

void drawBezierCurve(QOpenGLFunctions_2_1 *gl,
                     float p0x, float p0y, float p0z,
                     float p1x, float p1y, float p1z,
                     float p2x, float p2y, float p2z,
                     float p3x, float p3y, float p3z,
                     float r, float g, float b, int segments)
{
    // Cubic Bezier formula:
    //   B(t) = (1-t)³·P0 + 3(1-t)²t·P1 + 3(1-t)t²·P2 + t³·P3
    gl->glLineWidth(2.5f);
    gl->glBegin(GL_LINE_STRIP);
        gl->glColor3f(r, g, b);
        for (int i = 0; i <= segments; ++i) {
            float t = (float)i / segments;
            float it = 1.0f - t;

            float a = it * it * it;
            float bb = 3.0f * it * it * t;
            float c = 3.0f * it * t * t;
            float d = t * t * t;

            float x = a*p0x + bb*p1x + c*p2x + d*p3x;
            float y = a*p0y + bb*p1y + c*p2y + d*p3y;
            float z = a*p0z + bb*p1z + c*p2z + d*p3z;
            gl->glVertex3f(x, y, z);
        }
    gl->glEnd();

    // Draw the control points so you can see what shapes the curve
    drawPoint(gl, p0x, p0y, p0z, 1.0f, 0.8f, 0.2f, 8.0f);
    drawPoint(gl, p1x, p1y, p1z, 0.5f, 0.9f, 0.5f, 8.0f);
    drawPoint(gl, p2x, p2y, p2z, 0.5f, 0.9f, 0.5f, 8.0f);
    drawPoint(gl, p3x, p3y, p3z, 1.0f, 0.8f, 0.2f, 8.0f);
}

void drawSineWave(QOpenGLFunctions_2_1 *gl,
                  float amplitude, float frequency, float length,
                  float r, float g, float b, int segments)
{
    gl->glLineWidth(2.5f);
    gl->glBegin(GL_LINE_STRIP);
        gl->glColor3f(r, g, b);
        for (int i = 0; i <= segments; ++i) {
            float t = (float)i / segments;
            float x = -length * 0.5f + t * length;
            float y = amplitude * sinf(2.0f * M_PI * frequency * t);
            gl->glVertex3f(x, y, 0.0f);
        }
    gl->glEnd();
}

void drawSpiral(QOpenGLFunctions_2_1 *gl,
                float maxRadius, int turns,
                float r, float g, float b, int segmentsPerTurn)
{
    int total = turns * segmentsPerTurn;
    gl->glLineWidth(2.0f);
    gl->glBegin(GL_LINE_STRIP);
        for (int i = 0; i <= total; ++i) {
            float t = (float)i / total;         // 0 → 1 over whole spiral
            float angle = 2.0f * M_PI * turns * t;
            float radius = maxRadius * t;       // grows linearly

            float x = radius * cosf(angle);
            float y = radius * sinf(angle);
            float z = t * 4.0f;                 // rise a bit as it spins

            // Fade colour from blue → red over the spiral
            gl->glColor3f(r * t + 0.2f, g, b * (1.0f - t) + 0.2f);
            gl->glVertex3f(x, y, z);
        }
    gl->glEnd();
}

} // namespace shapes