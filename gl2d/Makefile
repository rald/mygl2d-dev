.PHONY: clean

gl2d.def: bin/gl2d.dll
	../tcc/tcc -impdef bin/gl2d.dll -o bin/gl2d.def
	cp bin/gl2d.def ../tcc/lib/

bin/gl2d.dll: src/gl2d.c include/GL/gl2d.h
	gcc src/gl2d.c -o bin/gl2d.dll -shared -O2 -Wall -I. -Iinclude -I../glfw/include -L. -L../glfw/bin -Wl,--export-all-symbols -lglfw -lopengl32 -lgdi32 -lm
	cp bin/gl2d.dll ../game/bin/

clean:
	rm -f bin/gl2d.dll
	rm -f bin/gl2d.def

