#include <GL/gl2d.h>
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

static GLuint gl2dLoadTargaTexture(const char *filename, int *outTexW, int *outTexH) {
    GLuint texID = 0;
    GLint texW = 0;
    GLint texH = 0;

    if (!filename) {
        return 0;
    }

    glGenTextures(1, &texID);
    if (texID == 0) {
        return 0;
    }

    glBindTexture(GL_TEXTURE_2D, texID);
    if (!glfwLoadTexture2D(filename, GLFW_ORIGIN_UL_BIT)) {
        glBindTexture(GL_TEXTURE_2D, 0);
        glDeleteTextures(1, &texID);
        return 0;
    }

    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &texW);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &texH);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glBindTexture(GL_TEXTURE_2D, 0);

    if (outTexW) {
        *outTexW = (int)texW;
    }
    if (outTexH) {
        *outTexH = (int)texH;
    }

    return texID;
}

static int gl2dCircleSegments(int r) {
    int segments = r * 2;
    if (segments < 24) segments = 24;
    if (segments > 360) segments = 360;
    return segments;
}

static void gl2dComputeUV(const glImage *spr, int flipmode,
                          float *u0, float *v0, float *u1, float *v1) {
    float left   = spr->u_off;
    float top    = spr->v_off;
    float right  = spr->u_off + spr->u_width;
    float bottom = spr->v_off + spr->v_height;

    if (flipmode & GL2D_FLIP_H) {
        float tmp = left;
        left = right;
        right = tmp;
    }

    if (flipmode & GL2D_FLIP_V) {
        float tmp = top;
        top = bottom;
        bottom = tmp;
    }

    *u0 = left;
    *v0 = top;
    *u1 = right;
    *v1 = bottom;
}

static void gl2dDrawSpriteQuad(float x0, float y0, float x1, float y1,
                               int flipmode, const glImage *spr) {
    float u0, v0, u1, v1;

    gl2dComputeUV(spr, flipmode, &u0, &v0, &u1, &v1);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, spr->textureID);
    glColor4ub(255, 255, 255, 255);

    glBegin(GL_QUADS);
        glTexCoord2f(u0, v0); glVertex2f(x0, y0);
        glTexCoord2f(u1, v0); glVertex2f(x1, y0);
        glTexCoord2f(u1, v1); glVertex2f(x1, y1);
        glTexCoord2f(u0, v1); glVertex2f(x0, y1);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

static void gl2dDrawSpriteTransformed(const int x, const int y,
                                   const int angle, const float scale,
                                   const int flipmode, const glImage *spr) {
    float scaledW;
    float scaledH;
    float cx;
    float cy;
    float halfW;
    float halfH;

    if (!spr || spr->textureID == 0 || scale <= 0.0f) {
        return;
    }

    scaledW = (float)spr->width * scale;
    scaledH = (float)spr->height * scale;
    cx = (float)x + scaledW * 0.5f;
    cy = (float)y + scaledH * 0.5f;
    halfW = scaledW * 0.5f;
    halfH = scaledH * 0.5f;

    glPushMatrix();
    glTranslatef(cx, cy, 0.0f);
    if (angle != 0) {
        glRotatef((GLfloat)angle, 0.0f, 0.0f, 1.0f);
    }
    gl2dDrawSpriteQuad(-halfW, -halfH, halfW, halfH, flipmode, spr);
    glPopMatrix();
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

    segments = gl2dCircleSegments(r);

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

    segments = gl2dCircleSegments(r);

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

GLuint glLoadSprite(const char *filename,
                    glImage *sprite,
                    int width,
                    int height) {
    int texW = 0;
    int texH = 0;
    GLuint texID;

    if (!filename || !sprite) {
        return 0;
    }

    texID = gl2dLoadTargaTexture(filename, &texW, &texH);
    if (texID == 0) {
        return 0;
    }

    sprite->width     = (width > 0) ? width : texW;
    sprite->height    = (height > 0) ? height : texH;
    sprite->u_off     = 0.0f;
    sprite->v_off     = 0.0f;
    sprite->u_width   = (texW > 0) ? ((float)sprite->width / (float)texW) : 1.0f;
    sprite->v_height  = (texH > 0) ? ((float)sprite->height / (float)texH) : 1.0f;
    sprite->textureID = texID;

    return texID;
}

GLuint glLoadSpriteset(const char *filename,
                       glImage *sprite,
                       int width,
                       int height,
                       int numframes,
                       const unsigned int *texcoords) {
    int texW = 0;
    int texH = 0;
    float sheetW;
    float sheetH;
    GLuint texID;
    int i;

    if (!filename || !sprite || !texcoords || numframes <= 0) {
        return 0;
    }

    texID = gl2dLoadTargaTexture(filename, &texW, &texH);
    if (texID == 0) {
        return 0;
    }

    sheetW = (width > 0)  ? (float)width  : (float)texW;
    sheetH = (height > 0) ? (float)height : (float)texH;
    if (sheetW <= 0.0f || sheetH <= 0.0f) {
        glDeleteTextures(1, &texID);
        return 0;
    }

    for (i = 0; i < numframes; ++i) {
        unsigned int fx = texcoords[i * 4 + 0];
        unsigned int fy = texcoords[i * 4 + 1];
        unsigned int fw = texcoords[i * 4 + 2];
        unsigned int fh = texcoords[i * 4 + 3];

        sprite[i].width     = (int)fw;
        sprite[i].height    = (int)fh;
        sprite[i].u_off     = (float)fx / sheetW;
        sprite[i].v_off     = (float)fy / sheetH;
        sprite[i].u_width   = (float)fw / sheetW;
        sprite[i].v_height  = (float)fh / sheetH;
        sprite[i].textureID = texID;
    }

    return texID;
}

void glSprite(const int x, const int y, const int flipmode, const glImage *spr) {
    if (!spr || spr->textureID == 0) {
        return;
    }

    gl2dDrawSpriteQuad((float)x,
                       (float)y,
                       (float)(x + spr->width),
                       (float)(y + spr->height),
                       flipmode,
                       spr);
}

void glSpriteScale(const int x, const int y, const float scale,
                   const int flipmode, const glImage *spr) {
    gl2dDrawSpriteTransformed(x, y, 0, scale, flipmode, spr);
}

void glSpriteRotate(const int x, const int y, const int angle,
                    const int flipmode, const glImage *spr) {
    gl2dDrawSpriteTransformed(x, y, angle, 1.0f, flipmode, spr);
}

void glSpriteRotateScale(const int x, const int y, const int angle,
                         const float scale, const int flipmode, const glImage *spr) {
    gl2dDrawSpriteTransformed(x, y, angle, scale, flipmode, spr);
}
