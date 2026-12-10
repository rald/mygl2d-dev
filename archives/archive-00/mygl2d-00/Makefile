CC       := tcc
TARGET   := game.exe
SRCS     := game.c

INCLUDES := -I. \
            -I../tcc/winapi/include \
            -I../tcc/winapi/include/winapi \
            -I../gl2d \
            -I../glfw

LIB_DIRS := -L. \
            -L../gl2d \
            -L../glfw

LIBS     := -lglfw -lgl2d -lopengl32 -lglu32
LDFLAGS  := -Wl,-subsystem=gui
CFLAGS   := $(INCLUDES) $(LIB_DIRS) $(LDFLAGS)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(SRCS) -o $@ $(CFLAGS) $(LIBS)

clean:
	rm -f $(TARGET)
