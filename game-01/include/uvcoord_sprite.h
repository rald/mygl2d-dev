#ifndef SPRITE__H
#define SPRITE__H

#define SPRITE_BITMAP_WIDTH   64
#define SPRITE_BITMAP_HEIGHT  16
#define SPRITE_NUM_IMAGES      4

		//  Format:
		//  U,V,Width,Height

const unsigned int sprite_texcoords[] = {
	0, 0, 16, 16,				// 0
	16, 0, 16, 16,				// 1
	32, 0, 16, 16,				// 2
	48, 0, 16, 16,				// 3 
};

#endif
