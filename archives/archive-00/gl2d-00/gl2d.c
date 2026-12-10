#include "gl2d.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static int g_width  = 0;
static int g_height = 0;

static void gl2dSetColor(GLuint color) {
    GLubyte r = (GLubyte)((color >> 24) & 0xFF);
    GLubyte g = (GLubyte)((color >> 16) & 0xFF);
    GLubyte b = (GLubyte)((color >>  8) & 0xFF);
    GLubyte a = (GLubyte)( color        & 0xFF);
    glColor4ub(r, g, b, a);
}

static void gl2dSetupOrtho(int width, int height) {
    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    /* Top-left (0, 0) to bottom-right (width, height) pixel space */
    glOrtho(0.0, (GLdouble)width, (GLdouble)height, 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

int glScreen(int width, int height, char *title) {
    if (width <= 0 || height <= 0) {
        return 0;
    }

    if (!glfwInit()) {
        return 0;
    }

    /* GLFW 2.7.9 window creation */
    if (!glfwOpenWindow(width, height, 8, 8, 8, 8, 0, 0, GLFW_WINDOW)) {
        glfwTerminate();
        return 0;
    }

    if (title != 0) {
        glfwSetWindowTitle(title);
    }

    g_width  = width;
    g_height = height;

    gl2dSetupOrtho(g_width, g_height);
    return 1;
}

int gl2dIsOpen(void) {
    return glfwGetWindowParam(GLFW_OPENED) ? 1 : 0;
}

void gl2dSwap(void) {
    int w = 0, h = 0;
    glfwSwapBuffers();
    glfwGetWindowSize(&w, &h);
    if (w > 0 && h > 0 && (w != g_width || h != g_height)) {
        g_width  = w;
        g_height = h;
        gl2dSetupOrtho(g_width, g_height);
    }
}

void gl2dClose(void) {
    glfwTerminate();
}

void glClearScreen(GLuint color) {
    GLfloat r = ((color >> 24) & 0xFF) / 255.0f;
    GLfloat g = ((color >> 16) & 0xFF) / 255.0f;
    GLfloat b = ((color >>  8) & 0xFF) / 255.0f;
    GLfloat a = ( color        & 0xFF) / 255.0f;

    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void glPset(int x, int y, GLuint color) {
    gl2dSetColor(color);
    glBegin(GL_POINTS);
        glVertex2i(x, y);
    glEnd();
}

void glLine(int x1, int y1, int x2, int y2, GLuint color) {
    gl2dSetColor(color);
    glBegin(GL_LINES);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
    glEnd();
}

void glRect(int x, int y, int w, int h, GLuint color) {
    int x2 = x + w;
    int y2 = y + h;

    gl2dSetColor(color);
    glBegin(GL_LINE_LOOP);
        glVertex2i(x,  y);
        glVertex2i(x2, y);
        glVertex2i(x2, y2);
        glVertex2i(x,  y2);
    glEnd();
}

void glFillRect(int x, int y, int w, int h, GLuint color) {
    int x2 = x + w;
    int y2 = y + h;

    gl2dSetColor(color);
    glBegin(GL_QUADS);
        glVertex2i(x,  y);
        glVertex2i(x2, y);
        glVertex2i(x2, y2);
        glVertex2i(x,  y2);
    glEnd();
}

void glCircle(int cx, int cy, int r, GLuint color) {
    int i, segments;
    if (r <= 0) {
        glPset(cx, cy, color);
        return;
    }

    segments = r * 2;
    if (segments < 24) segments = 24;
    if (segments > 360) segments = 360;

    gl2dSetColor(color);
    glBegin(GL_LINE_LOOP);
    for (i = 0; i < segments; ++i) {
        double angle = (2.0 * M_PI * i) / (double)segments;
        int px = cx + (int)floor(cos(angle) * r + 0.5);
        int py = cy + (int)floor(sin(angle) * r + 0.5);
        glVertex2i(px, py);
    }
    glEnd();
}

void glFillCircle(int cx, int cy, int r, GLuint color) {
    int i, segments;
    if (r <= 0) {
        glPset(cx, cy, color);
        return;
    }

    segments = r * 2;
    if (segments < 24) segments = 24;
    if (segments > 360) segments = 360;

    gl2dSetColor(color);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2i(cx, cy);
        for (i = 0; i <= segments; ++i) {
            double angle = (2.0 * M_PI * (i % segments)) / (double)segments;
            int px = cx + (int)floor(cos(angle) * r + 0.5);
            int py = cy + (int)floor(sin(angle) * r + 0.5);
            glVertex2i(px, py);
        }
    glEnd();
}
