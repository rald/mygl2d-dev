#ifndef GL2D_H
#define GL2D_H

#include <GL/glfw.h>

/* Pack 8-bit R, G, B, A channels into a 32-bit 0xRRGGBBAA color */
#define GL2D_RGBA(r, g, b, a) \
    ( (GLuint)(((GLuint)((r) & 0xFF) << 24) | \
              ((GLuint)((g) & 0xFF) << 16) | \
              ((GLuint)((b) & 0xFF) <<  8) | \
              ((GLuint)((a) & 0xFF))) )

#define GL2D_RGB(r, g, b) GL2D_RGBA((r), (g), (b), 255)

typedef enum GL2D_FLIP_MODE {
    GL2D_FLIP_NONE = 1 << 0,
    GL2D_FLIP_V    = 1 << 1,
    GL2D_FLIP_H    = 1 << 2
} GL2D_FLIP_MODE;

typedef struct glImage {
    int    width;
    int    height;
    float  u_off;
    float  v_off;
    float  u_width;
    float  v_height;
    GLuint textureID;
} glImage;

/* Window & frame lifecycle (GLFW 2.7.9) */
int  glScreen(int width, int height, char *title);
int  gl2dIsOpen(void);
void gl2dSwap(void);
void gl2dClose(void);

/* 2D primitives */
void glClearScreen(GLuint color);
void glPset(int x, int y, GLuint color);
void glLine(int x1, int y1, int x2, int y2, GLuint color);
void glRect(int x, int y, int w, int h, GLuint color);
void glFillRect(int x, int y, int w, int h, GLuint color);
void glCircle(int cx, int cy, int r, GLuint color);
void glFillCircle(int cx, int cy, int r, GLuint color);

/* Sprite & Targa loading / drawing */
GLuint glLoadSprite(const char *filename,
                    glImage *sprite,
                    int width,
                    int height);

/*
 * Initializes a spriteset using per-frame coordinates (x, y, w, h) inside
 * a bitmap of size (width x height). Returns the OpenGL texture ID, or 0 on failure.
 */
GLuint glLoadSpriteset(const char *filename,
                       glImage *sprite,
                       int width,
                       int height,
                       int numframes,
                       const unsigned int *texcoords);

void glSprite(const int x, const int y, const int flipmode, const glImage *spr);
void glSpriteScale(const int x, const int y, const float scale, const int flipmode, const glImage *spr);
void glSpriteRotate(const int x, const int y, const int angle, const int flipmode, const glImage *spr);
void glSpriteRotateScale(const int x, const int y, const int angle, const float scale, const int flipmode, const glImage *spr);

#endif /* GL2D_H */
