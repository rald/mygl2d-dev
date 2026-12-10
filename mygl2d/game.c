#include <windows.h>
#include <math.h>

#include "gl2d.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Sweetie-16 Palette (by GrafxKid) */
static const GLuint SWEETIE16[16] = {
    GL2D_RGB( 26,  28,  44), /*  0: #1a1c2c - Deep Navy (Background) */
    GL2D_RGB( 93,  39,  93), /*  1: #5d275d - Dark Purple */
    GL2D_RGB(177,  62,  83), /*  2: #b13e53 - Crimson */
    GL2D_RGB(239, 125,  87), /*  3: #ef7d57 - Orange */
    GL2D_RGB(255, 205, 117), /*  4: #ffcd75 - Yellow */
    GL2D_RGB(167, 240, 112), /*  5: #a7f070 - Lime */
    GL2D_RGB( 56, 183, 100), /*  6: #38b764 - Green */
    GL2D_RGB( 37, 113, 121), /*  7: #257179 - Teal */
    GL2D_RGB( 41,  54, 111), /*  8: #29366f - Dark Blue */
    GL2D_RGB( 59,  93, 201), /*  9: #3b5dc9 - Blue */
    GL2D_RGB( 65, 166, 246), /* 10: #41a6f6 - Sky Blue */
    GL2D_RGB(115, 239, 247), /* 11: #73eff7 - Cyan */
    GL2D_RGB(244, 244, 244), /* 12: #f4f4f4 - White */
    GL2D_RGB(148, 176, 194), /* 13: #94b0c2 - Light Grey */
    GL2D_RGB( 86, 108, 134), /* 14: #566c86 - Slate Grey */
    GL2D_RGB( 51,  60,  87)  /* 15: #333c57 - Dark Grey */
};

/* Helper to apply custom alpha (0-255) to any Sweetie-16 color */
static GLuint sweetieAlpha(int index, GLubyte alpha) {
    return (SWEETIE16[index] & 0xFFFFFF00u) | (GLuint)alpha;
}

int main(void) {
    int i, x, y;

    if (!glScreen(800, 600, "gl2d - Sweetie-16 Feature Showcase")) {
        return 1;
    }

    while (gl2dIsOpen()) {
        /* 1. Clear screen with Sweetie-16 #0 (#1a1c2c) */
        glClearScreen(SWEETIE16[0]);

        /* 2. Background pixel starfield using glPset */
        for (i = 0; i < 64; ++i) {
            x = (i * 137 + 29) % 800;
            y = (i * 251 + 43) % 480;
            glPset(x, y, SWEETIE16[(i % 3 == 0) ? 12 : (i % 2 == 0 ? 13 : 14)]);
        }

        /* 3. Subtle background grid using glLine */
        for (x = 40; x < 800; x += 40) {
            glLine(x, 20, x, 470, SWEETIE16[15]);
        }
        for (y = 20; y <= 460; y += 40) {
            glLine(40, y, 760, y, SWEETIE16[15]);
        }

        /* 4. Filled & Outlined Rectangles (glFrect + glRect) */
        glFrect(60, 50, 180, 110, SWEETIE16[8]);
        glRect(60, 50, 180, 110, SWEETIE16[11]);

        /* Overlapping alpha-blended rectangles (GL2D_RGBA) */
        glFrect(110, 90, 160, 100, sweetieAlpha(2, 200));
        glRect(110, 90, 160, 100, SWEETIE16[4]);

        glFrect(170, 130, 140, 90, sweetieAlpha(6, 180));
        glRect(170, 130, 140, 90, SWEETIE16[5]);

        /* 5. Lines & Radial Burst (glLine) */
        for (i = 0; i < 16; ++i) {
            double angle = (2.0 * M_PI * i) / 16.0;
            int x2 = 420 + (int)(cos(angle) * 90.0);
            int y2 = 150 + (int)(sin(angle) * 90.0);
            glLine(420, 150, x2, y2, SWEETIE16[i]);
        }
        glCirc(420, 150, 95, SWEETIE16[13]);

        /* 6. Filled & Outlined Circles with Alpha Blending (glFcirc + glCirc) */
        glFcirc(620, 140, 65, sweetieAlpha(9, 210));
        glCirc(620, 140, 65, SWEETIE16[12]);

        glFcirc(670, 180, 55, sweetieAlpha(3, 200));
        glCirc(670, 180, 55, SWEETIE16[4]);

        glFcirc(590, 200, 45, sweetieAlpha(1, 210));
        glCirc(590, 200, 45, SWEETIE16[10]);

        /* 7. Pixel-art / Concentric Ring + Crosshair (glPset + glLine + glCirc) */
        glCirc(200, 340, 70, SWEETIE16[7]);
        glCirc(200, 340, 45, SWEETIE16[10]);
        glFcirc(200, 340, 18, SWEETIE16[4]);
        glLine(120, 340, 280, 340, SWEETIE16[12]);
        glLine(200, 260, 200, 420, SWEETIE16[12]);

        /* 8. Stepped Bar Chart / Signal Meter (glFrect + glRect) */
        for (i = 0; i < 10; ++i) {
            int barH = 16 + i * 12;
            int bx = 360 + i * 36;
            int by = 420 - barH;
            glFrect(bx, by, 26, barH, SWEETIE16[2 + (i % 10)]);
            glRect(bx, by, 26, barH, SWEETIE16[12]);
        }

        /* 9. Sweetie-16 Palette Swatch Strip at Bottom */
        glFrect(30, 485, 740, 85, SWEETIE16[15]);
        glRect(30, 485, 740, 85, SWEETIE16[13]);

        for (i = 0; i < 16; ++i) {
            int sx = 46 + i * 44;
            int sy = 502;
            glFrect(sx, sy, 36, 50, SWEETIE16[i]);
            glRect(sx, sy, 36, 50, (i == 0 || i == 15) ? SWEETIE16[13] : SWEETIE16[0]);
        }

        gl2dSwap();
    }

    gl2dClose();
    return 0;
}