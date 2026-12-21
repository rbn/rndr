SRC = src
BIN = bin
OBJ = $(BIN)/obj
TARGET = $(BIN)/main

CC = gcc
CPPFLAGS = -I$(SRC) -I/usr/local/include -MMD -MP
CFLAGS = -Wall -Wextra -g
LDFLAGS = -L/usr/local/lib

ifeq ($(OS),Windows_NT)
    LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
else
    LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

SRCS = $(SRC)/main.c $(SRC)/mat.c $(SRC)/vec.c $(SRC)/renderer.c
OBJS = $(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN)
	$(CC) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

$(OBJ)/%.o: $(SRC)/%.c | $(OBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BIN) $(OBJ):
	mkdir -p $@

run: $(TARGET)
	$(TARGET)

clean:
	rm -rf $(OBJ) $(TARGET)

-include $(DEPS)
