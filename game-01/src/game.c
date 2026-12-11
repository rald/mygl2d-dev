#include <windows.h>
#include <math.h>

#include <GL/gl2d.h>

#include "uvcoord_sprite.h"
#include "sweetie-16.h"

#define GAME_TITLE "GL2D Feature Showcase"
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static glImage spriteFrames[SPRITE_NUM_IMAGES];
static GLuint spriteTex = 0;

static int spriteFrameIndex = 0;
static float spriteAnimTimer = 0.0f;
static const float spriteFrameDuration = 0.08f;

/* Interactive player sprite */
static float playerX = 392.0f;
static float playerY = 480.0f;
static const float playerSpeed = 240.0f;
static int playerFlip = GL2D_FLIP_NONE;

/* Global animation time */
static float totalTime = 0.0f;

static void setup(void) {
	spriteFrameIndex = 0;
	spriteAnimTimer = 0.0f;
	totalTime = 0.0f;

	spriteTex = glLoadSpriteset("assets/sprite.tga",
								spriteFrames,
								SPRITE_BITMAP_WIDTH, SPRITE_BITMAP_HEIGHT,
								SPRITE_NUM_IMAGES, sprite_texcoords);
}

static void update(float dt) {
	totalTime += dt;

	spriteAnimTimer += dt;
	while (spriteAnimTimer >= spriteFrameDuration) {
		spriteAnimTimer -= spriteFrameDuration;
		spriteFrameIndex = (spriteFrameIndex + 1) % SPRITE_NUM_IMAGES;
	}

	if (glfwGetKey(GLFW_KEY_LEFT) == GLFW_PRESS || glfwGetKey('A') == GLFW_PRESS) {
		playerX -= playerSpeed * dt;
		playerFlip = GL2D_FLIP_H;
	}
	if (glfwGetKey(GLFW_KEY_RIGHT) == GLFW_PRESS || glfwGetKey('D') == GLFW_PRESS) {
		playerX += playerSpeed * dt;
		playerFlip = GL2D_FLIP_NONE;
	}
	if (glfwGetKey(GLFW_KEY_UP) == GLFW_PRESS || glfwGetKey('W') == GLFW_PRESS) {
		playerY -= playerSpeed * dt;
	}
	if (glfwGetKey(GLFW_KEY_DOWN) == GLFW_PRESS || glfwGetKey('S') == GLFW_PRESS) {
		playerY += playerSpeed * dt;
	}

	const glImage *frame = &spriteFrames[spriteFrameIndex];
	float maxX = (float)(SCREEN_WIDTH - frame->width);
	float maxY = (float)(SCREEN_HEIGHT - frame->height);
	if (playerX < 0.0f) playerX = 0.0f;
	if (playerX > maxX) playerX = maxX;
	if (playerY < 0.0f) playerY = 0.0f;
	if (playerY > maxY) playerY = maxY;
}

static void drawPaletteBar(void) {
	int s = 32;
	int g = 8;
	glFillRect(0, 0, SCREEN_WIDTH, s + g * 2, SWEETIE16[15]);
	for (int i = 0; i < 16; i++) {
		int x = i * (s + g) + g;
		glFillRect(x, g, s, s, SWEETIE16[i]);
		glRect(x, g, s, s, (i == 0 || i == 15) ? SWEETIE16[13] : SWEETIE16[0]);
	}
}

static void drawPrimitivesShowcase(void) {
	/* 1. glPset: Twinkling starfield in the background */
	for (int i = 0; i < 40; i++) {
		int sx = (i * 197 + 43) % SCREEN_WIDTH;
		int sy = 60 + ((i * 113 + 29) % (SCREEN_HEIGHT - 80));
		double wave = 0.5 + 0.5 * sin((double)totalTime * 3.0 + (double)i);
		GLubyte alpha = (GLubyte)(100.0 + 155.0 * wave);
		glPset(sx, sy, sweetieAlpha(12, alpha));
	}

	/* 2. glFillRect & glRect: Overlapping alpha-blended boxes (Top-Left Panel) */
	glFillRect(24, 68, 220, 160, sweetieAlpha(8, 180));
	glRect(24, 68, 220, 160, SWEETIE16[10]);

	glFillRect(50, 95, 80, 80, sweetieAlpha(2, 200));
	glRect(50, 95, 80, 80, SWEETIE16[4]);

	glFillRect(95, 125, 80, 80, sweetieAlpha(11, 160));
	glRect(95, 125, 80, 80, SWEETIE16[12]);

	/* 3. glLine: Rotating geometric starburst (Top-Center Panel) */
	glFillRect(270, 68, 240, 160, sweetieAlpha(8, 180));
	glRect(270, 68, 240, 160, SWEETIE16[10]);

	int cx = 390;
	int cy = 148;
	for (int i = 0; i < 12; i++) {
		double angle = (double)totalTime * 1.2 + (double)i * (M_PI / 6.0);
		int x2 = cx + (int)(cos(angle) * 60.0);
		int y2 = cy + (int)(sin(angle) * 60.0);
		glLine(cx, cy, x2, y2, SWEETIE16[4 + (i % 8)]);
	}

	/* 4. glCircle & glFillCircle: Pulsing concentric & orbiting circles (Top-Right Panel) */
	glFillRect(536, 68, 240, 160, sweetieAlpha(8, 180));
	glRect(536, 68, 240, 160, SWEETIE16[10]);

	int ccx = 656;
	int ccy = 148;
	int pulseR = 20 + (int)(12.0 * sin((double)totalTime * 3.5));
	glFillCircle(ccx, ccy, pulseR, sweetieAlpha(3, 180));
	glCircle(ccx, ccy, 45, SWEETIE16[5]);
	glCircle(ccx, ccy, 62, SWEETIE16[11]);

	double orbitAngle = (double)totalTime * 2.5;
	int orbX = ccx + (int)(cos(orbitAngle) * 45.0);
	int orbY = ccy + (int)(sin(orbitAngle) * 45.0);
	glFillCircle(orbX, orbY, 10, SWEETIE16[4]);
}

static void drawSpritesShowcase(void) {
	const glImage *frame = &spriteFrames[spriteFrameIndex];

	/* Panel for Sprite Transformations */
	glFillRect(24, 252, 752, 180, sweetieAlpha(8, 180));
	glRect(24, 252, 752, 180, SWEETIE16[10]);

	/* 1. glSprite with Flip Modes */
	glSprite(70,  320, GL2D_FLIP_NONE, frame);
	glSprite(120, 320, GL2D_FLIP_H, frame);
	glSprite(170, 320, GL2D_FLIP_V, frame);
	glSprite(220, 320, GL2D_FLIP_H | GL2D_FLIP_V, frame);

	/* 2. glSpriteScale: Pulsing scale */
	float scale = (float)(2.0 + 1.0 * sin((double)totalTime * 3.0));
	glSpriteScale(340, 310, scale, GL2D_FLIP_NONE, frame);

	/* 3. glSpriteRotate: Continuous rotation */
	int angle = (int)(totalTime * 120.0f) % 360;
	glSpriteRotate(500, 320, angle, GL2D_FLIP_NONE, frame);

	/* 4. glSpriteRotateScale: Combined rotation + scaling */
	float comboScale = (float)(2.5 + 0.8 * cos((double)totalTime * 2.5));
	int comboAngle = (int)(-totalTime * 90.0f) % 360;
	glSpriteRotateScale(650, 305, comboAngle, comboScale, GL2D_FLIP_NONE, frame);

	/* Interactive Player Sprite (Arrow keys / WASD) */
	glFillRect(24, 452, 752, 124, sweetieAlpha(15, 160));
	glRect(24, 452, 752, 124, SWEETIE16[14]);
	glSpriteScale((int)roundf(playerX), (int)roundf(playerY), 2.0f, playerFlip, frame);
}

static void draw(void) {
	glClearScreen(SWEETIE16[0]);

	drawPaletteBar();
	drawPrimitivesShowcase();
	drawSpritesShowcase();
}

int main(void) {
	if (!glScreen(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE)) {
		return 1;
	}

	glfwSwapInterval(1);
	setup();

	double prevTime = glfwGetTime();

	while (gl2dIsOpen()) {
		double currTime = glfwGetTime();
		float dt = (float)(currTime - prevTime);
		prevTime = currTime;

		if (dt > 0.1f) dt = 0.1f;
		if (dt < 0.0f) dt = 0.0f;

		if (glfwGetKey(GLFW_KEY_ESC) == GLFW_PRESS) {
			glfwCloseWindow();
			break;
		}

		update(dt);
		draw();
		gl2dSwap();
	}

	gl2dClose();
	return 0;
}