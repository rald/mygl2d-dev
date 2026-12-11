.PHONY: all run clean

all: game.exe

game.exe: src/game.c
	../tcc/tcc src/game.c -o bin/game.exe \
		-I. -Iinclude -I../tcc/winapi/include -I../tcc/winapi/include/winapi -I../gl2d/include -I../glfw/include \
		-L. -L../gl2d/bin -L../glfw/bin \
		-lgl2d -lglfw -lopengl32 -lglu32 -Wl,-subsystem=gui 

clean:
	rm -f bin/game.exe
