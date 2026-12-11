#ifndef GAMEBOY_4_H
#define GAMEBOY_4_H

#include <GL/gl2d.h>

/* GameBoy-4 Palette */
static const GLuint GAMEBOY4[4] = {
	GL2D_RGB(  8,  24,  32), /* #081820 Darkest Green  */
	GL2D_RGB( 52, 104,  86), /* #346856 Dark Green     */
	GL2D_RGB(136, 192, 112), /* #88C070 Light Green    */
	GL2D_RGB(224, 248, 208)  /* #E0F8D0 Lightest Green */
};

/* Helper to apply custom alpha (0-255) to any GameBoy-4 color */
static GLuint gameboyAlpha(int index, GLubyte alpha) {
	return (GAMEBOY4[index] & 0xFFFFFF00u) | (GLuint) alpha;
}

#endif /* GAMEBOY_4_H */
