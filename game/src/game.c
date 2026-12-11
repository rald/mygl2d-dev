#include <windows.h>
#include <math.h>
#include <time.h>

#include <GL/gl2d.h>

#include "types.h"
#include "gameboy-4.h"

#define GAME_TITLE "MyGL2DTest"

#define WIDTH 160
#define HEIGHT 144
#define ZOOM_SIZE 4

#define SCREEN_WIDTH (WIDTH * ZOOM_SIZE)
#define SCREEN_HEIGHT (HEIGHT * ZOOM_SIZE)

void pset(int x,int y,u8 colorIdx) {
	glFillRect(
		x*ZOOM_SIZE,
		y*ZOOM_SIZE,
		ZOOM_SIZE,
		ZOOM_SIZE,
		GAMEBOY4[colorIdx]
	);
}

static void setup(void) {
	srand((unsigned int)time(NULL));
	glClearScreen(GAMEBOY4[0]);
}

static void draw(float dt) {
	pset(rand()%WIDTH,rand()%HEIGHT,rand()%4);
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
