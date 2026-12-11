#include <windows.h>
#include <math.h>

#include "gl2d.h"

#include "uvcoord_sprite.h"

#define GAME_TITLE "MyGL2DTest"
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

/* Sweetie-16 Palette (by GrafxKid) */
static const GLuint SWEETIE16[16] = {
    GL2D_RGB(26, 28, 44),       /*  0: #1a1c2c - Deep Navy (Background) */
    GL2D_RGB(93, 39, 93),       /*  1: #5d275d - Dark Purple */
    GL2D_RGB(177, 62, 83),      /*  2: #b13e53 - Crimson */
    GL2D_RGB(239, 125, 87),     /*  3: #ef7d57 - Orange */
    GL2D_RGB(255, 205, 117),    /*  4: #ffcd75 - Yellow */
    GL2D_RGB(167, 240, 112),    /*  5: #a7f070 - Lime */
    GL2D_RGB(56, 183, 100),     /*  6: #38b764 - Green */
    GL2D_RGB(37, 113, 121),     /*  7: #257179 - Teal */
    GL2D_RGB(41, 54, 111),      /*  8: #29366f - Dark Blue */
    GL2D_RGB(59, 93, 201),      /*  9: #3b5dc9 - Blue */
    GL2D_RGB(65, 166, 246),     /* 10: #41a6f6 - Sky Blue */
    GL2D_RGB(115, 239, 247),    /* 11: #73eff7 - Cyan */
    GL2D_RGB(244, 244, 244),    /* 12: #f4f4f4 - White */
    GL2D_RGB(148, 176, 194),    /* 13: #94b0c2 - Light Grey */
    GL2D_RGB(86, 108, 134),     /* 14: #566c86 - Slate Grey */
    GL2D_RGB(51, 60, 87)        /* 15: #333c57 - Dark Grey */
};

/* Helper to apply custom alpha (0-255) to any Sweetie-16 color */
static GLuint sweetieAlpha(int index, GLubyte alpha) {
    return (SWEETIE16[index] & 0xFFFFFF00u) | (GLuint) alpha;
}

int main(void) {
    if(!glScreen(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE)) {
        return 1;
    }

    glfwSwapInterval(1);

    glImage spriteFrames[SPRITE_NUM_IMAGES];
    GLuint spriteTex = glLoadSpriteset("sprite.tga",
                                       spriteFrames,
                                       SPRITE_BITMAP_WIDTH, SPRITE_BITMAP_HEIGHT,
                                       SPRITE_NUM_IMAGES,
                                       sprite_texcoords);


    int spriteFrameIndex = 0;
    int spriteAnimationDelay = 0;

    while(gl2dIsOpen()) {
        if(glfwGetKey(GLFW_KEY_ESC) == GLFW_PRESS) {
            glfwCloseWindow();
            break;
        }

        glClearScreen(SWEETIE16[0]);

        int s = 32;
        int g = 8;
        glFillRect(0, 0, 16 * (s + g) + g, s + g + g, SWEETIE16[15]);
        for(int i = 0; i < 16; i++) {
            glFillRect(i * (s + g) + g, g, s, s, SWEETIE16[i]);
            glRect(i * (s + g) + g, g, s, s, i == 0
                   || i == 15 ? SWEETIE16[13] : SWEETIE16[0]);
        }

        glSprite(0, 0, GL2D_FLIP_NONE, &spriteFrames[spriteFrameIndex]);

        spriteAnimationDelay++;
        if(spriteAnimationDelay >= 60) {
            spriteAnimationDelay = 0;
            spriteFrameIndex = (spriteFrameIndex + 1) % 4;
        }

        gl2dSwap();
    }

    gl2dClose();
    return 0;
}
