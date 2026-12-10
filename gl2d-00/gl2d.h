#ifndef GL2D_H
#define GL2D_H

#include <glfw.h>

/* Pack 8-bit R, G, B, A channels into a 32-bit 0xRRGGBBAA color */
#define GL2D_RGBA(r, g, b, a) \
    ( (GLuint)(((GLuint)((r) & 0xFF) << 24) | \
              ((GLuint)((g) & 0xFF) << 16) | \
              ((GLuint)((b) & 0xFF) <<  8) | \
              ((GLuint)((a) & 0xFF))) )

#define GL2D_RGB(r, g, b) GL2D_RGBA((r), (g), (b), 255)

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

#endif /* GL2D_H */
