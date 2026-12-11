#include <windows.h>
#include <math.h>

#include <GL/gl2d.h>

#include "uvcoord_sprite.h"
#include "gameboy-4.h"

#define GAME_TITLE "MyGL2DTest"

#define GAP 2
#define ZOOM_SIZE 4
#define CELL_SIZE 4
#define WIDTH 10
#define HEIGHT 20

#define SCREEN_WIDTH (CELL_SIZE * WIDTH * ZOOM_SIZE)
#define SCREEN_HEIGHT (CELL_SIZE * HEIGHT * ZOOM_SIZE)

static void setup(void) {
}

static void draw(float dt) {
	glClearScreen(GAMEBOY4[2]);
	
	for(int j=0; j<HEIGHT; j++) {
		for(int i=0; i<WIDTH; i++) {
			glRect(
					i*CELL_SIZE*ZOOM_SIZE,
					j*CELL_SIZE*ZOOM_SIZE,
					CELL_SIZE*ZOOM_SIZE,
					CELL_SIZE*ZOOM_SIZE,
					GAMEBOY4[0]
			);
			glFillRect(
					i*CELL_SIZE*ZOOM_SIZE+GAP,
					j*CELL_SIZE*ZOOM_SIZE+GAP,
					CELL_SIZE*ZOOM_SIZE-GAP*2,
					CELL_SIZE*ZOOM_SIZE-GAP*2,
					GAMEBOY4[0]
			);
		}			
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
