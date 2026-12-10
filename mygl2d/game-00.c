#include <windows.h>

#include "gl2d.h"

int main(void) {
    if (!glScreen(800, 600, "gl2d - GLFW 2.7.9 + OpenGL 1.0")) {
        return 1;
    }

    while (gl2dIsOpen()) {
        glClearScreen(GL2D_RGB(24, 28, 36));

        glFrect(80, 90, 200, 120, GL2D_RGBA(56, 189, 248, 255));
        glRect(80, 90, 200, 120, GL2D_RGB(255, 255, 255));

        glLine(80, 260, 420, 380, GL2D_RGB(250, 204, 21));

        glFcirc(560, 220, 75, GL2D_RGBA(244, 63, 94, 220));
        glCirc(560, 220, 75, GL2D_RGB(255, 255, 255));

        glPset(400, 300, GL2D_RGB(74, 222, 128));

        gl2dSwap();
    }

    gl2dClose();
    return 0;
}
