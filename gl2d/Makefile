.PHONY: clean

gl2d.def: gl2d.dll
	tcc -impdef gl2d.dll -o gl2d.def
	cp gl2d.def ../tcc/lib/

gl2d.dll: gl2d.c gl2d.h
	gcc gl2d.c -o gl2d.dll -shared -O2 -Wall -I. -I..\glfw -L. -L..\glfw -Wl,--export-all-symbols -lglfw -lopengl32 -lgdi32 -lm
	cp gl2d.dll ../mygl2d/

clean:
	rm gl2d.dll
	rm gl2d.def
