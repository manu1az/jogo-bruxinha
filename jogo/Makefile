PROJECT_NAME ?= jogo_gato
SRC = main.c jogo.c player.c mapa.c eventos.c
OBJS = $(SRC:.c=.o)

CC = gcc
CFLAGS = -Wall -std=c99 -Wno-missing-braces -g

ifeq ($(OS),Windows_NT)
	EXT = .exe
	RAYLIB_PATH ?= C:/raylib/raylib
	COMPILER_PATH ?= C:/raylib/w64devkit/bin
	export PATH := $(COMPILER_PATH):$(PATH)
	CFLAGS += $(RAYLIB_PATH)/src/raylib.rc.data -Wl,--subsystem,windows
	INCLUDE_PATHS = -I. -I$(RAYLIB_PATH)/src
	LDFLAGS = -L. -L$(RAYLIB_PATH)/src
	LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
	RM = del /Q
else
	EXT =
	INCLUDE_PATHS = -I. -I/usr/local/include
	LDFLAGS = -L. -L/usr/local/lib
	LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
	RM = rm -f
endif

all: $(PROJECT_NAME)$(EXT)

$(PROJECT_NAME)$(EXT): $(OBJS)
	$(CC) -o $@ $(OBJS) $(CFLAGS) $(INCLUDE_PATHS) $(LDFLAGS) $(LDLIBS)

%.o: %.c
	$(CC) -c $< -o $@ $(CFLAGS) $(INCLUDE_PATHS)

clean:
	$(RM) *.o $(PROJECT_NAME)$(EXT)