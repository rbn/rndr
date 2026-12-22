SRC = src
BIN = bin
OBJ = $(BIN)/obj
TARGET = $(BIN)/main
CC = gcc
CPPFLAGS = -I$(SRC) -I/usr/local/include -MMD -MP
CFLAGS = -Wall -Wextra -g
LDFLAGS = -L/usr/local/lib

WEB_BIN = $(BIN)/web
WEB_TARGET = $(WEB_BIN)/index.html
WEB_CC = emcc
RAYLIB_SRC = ../raylib/src
WEB_CPPFLAGS = -I$(RAYLIB_SRC) -DPLATFORM_WEB
WEB_CFLAGS = -Wall -Wextra -g
WEB_LDLIBS = $(RAYLIB_SRC)/libraylib.web.a -s USE_GLFW=3
HDRS = $(wildcard $(SRC)/*.h)
WEB_LIB = $(RAYLIB_SRC)/libraylib.web.a
WEB_LDLIBS = $(WEB_LIB) -s USE_GLFW=3
WEB_SHELL = web/shell.html


ifeq ($(OS),Windows_NT)
    LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
else
    LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

SRCS = $(SRC)/main.c $(SRC)/mat.c $(SRC)/vec.c $(SRC)/renderer.c
OBJS = $(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

.PHONY: all run clean web serve

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN)
	$(CC) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

$(OBJ)/%.o: $(SRC)/%.c | $(OBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BIN) $(OBJ) $(WEB_BIN):
	mkdir -p $@

run: $(TARGET)
	$(TARGET)

clean:
	rm -rf $(OBJ) $(TARGET) $(WEB_BIN)

-include $(DEPS)

serve: web
	python3 -m http.server 8000 --bind 127.0.0.1 --directory $(WEB_BIN)

web: $(WEB_TARGET)

$(WEB_TARGET): $(SRCS) $(HDRS) $(WEB_LIB) $(WEB_SHELL) | $(WEB_BIN)
	$(WEB_CC) $(WEB_CPPFLAGS) $(WEB_CFLAGS) $(SRCS) -o $@ $(WEB_LDLIBS) --shell-file $(WEB_SHELL)
