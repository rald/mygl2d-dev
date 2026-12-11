#include <windows.h>
#include <math.h>

#include <GL/gl2d.h>

#include "uvcoord_sprite.h"
#include "sweetie-16.h"

#define GAME_TITLE "MyGL2DTest"
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

static glImage spriteFrames[SPRITE_NUM_IMAGES];
static GLuint spriteTex = 0;
static int spriteFrameIndex = 0;
static float spriteAnimTimer = 0.0f;
static const float spriteFrameDuration = 0.05f;	/* seconds per frame */

static float spriteX = 0.0f;
static float spriteY = 0.0f;
static const float spriteSpeed = 240.0f;	/* pixels per second */

static void setup(void) {
	spriteFrameIndex = 0;
	spriteAnimTimer = 0.0f;
	spriteX = 0.0f;
	spriteY = 0.0f;
	spriteTex = glLoadSpriteset("assets/sprite.tga",
								spriteFrames,
								SPRITE_BITMAP_WIDTH, SPRITE_BITMAP_HEIGHT,
								SPRITE_NUM_IMAGES, sprite_texcoords);
}

static void draw(float dt) {
	if(glfwGetKey(GLFW_KEY_LEFT) == GLFW_PRESS) {
		spriteX -= spriteSpeed * dt;
	}
	if(glfwGetKey(GLFW_KEY_RIGHT) == GLFW_PRESS) {
		spriteX += spriteSpeed * dt;
	}
	if(glfwGetKey(GLFW_KEY_UP) == GLFW_PRESS) {
		spriteY -= spriteSpeed * dt;
	}
	if(glfwGetKey(GLFW_KEY_DOWN) == GLFW_PRESS) {
		spriteY += spriteSpeed * dt;
	}

	const glImage *currentFrame = &spriteFrames[spriteFrameIndex];
	float maxX = (float)(SCREEN_WIDTH - currentFrame->width);
	float maxY = (float)(SCREEN_HEIGHT - currentFrame->height);
	if(maxX < 0.0f)
		maxX = 0.0f;
	if(maxY < 0.0f)
		maxY = 0.0f;

	if(spriteX < 0.0f)
		spriteX = 0.0f;
	if(spriteX > maxX)
		spriteX = maxX;
	if(spriteY < 0.0f)
		spriteY = 0.0f;
	if(spriteY > maxY)
		spriteY = maxY;

	glClearScreen(SWEETIE16[0]);

	int s = 32;
	int g = 8;
	glFillRect(0, 0, 16 * (s + g) + g, s + g + g, SWEETIE16[15]);
	for(int i = 0; i < 16; i++) {
		glFillRect(i * (s + g) + g, g, s, s, SWEETIE16[i]);
		glRect(i * (s + g) + g, g, s, s, i == 0
			   || i == 15 ? SWEETIE16[13] : SWEETIE16[0]);
	}

	glSprite((int)roundf(spriteX), (int)roundf(spriteY), GL2D_FLIP_NONE,
			 currentFrame);

	spriteAnimTimer += dt;
	while(spriteAnimTimer >= spriteFrameDuration) {
		spriteAnimTimer -= spriteFrameDuration;
		spriteFrameIndex = (spriteFrameIndex + 1) % 4;
	}
}

int main(void) {
	if(!glScreen(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE)) {
		return 1;
	}

	glfwSwapInterval(1);
	setup();

	double prevTime = glfwGetTime();

	while(gl2dIsOpen()) {
		double currTime = glfwGetTime();
		float dt = (float)(currTime - prevTime);
		prevTime = currTime;

		if(dt > 0.1f) {
			dt = 0.1f;
		}
		if(dt < 0.0f) {
			dt = 0.0f;
		}

		if(glfwGetKey(GLFW_KEY_ESC) == GLFW_PRESS) {
			glfwCloseWindow();
			break;
		}

		draw(dt);
		gl2dSwap();
	}

	gl2dClose();
	return 0;
}
