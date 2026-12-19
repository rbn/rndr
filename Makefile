CC = gcc
CFLAGS = -Wall -Wextra -g -I/usr/local/include
LDFLAGS = -L/usr/local/lib
ifeq ($(OS),Windows_NT)
    LDLIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
else
    LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

main: main.c
	$(CC) $(CFLAGS) main.c -o main $(LDFLAGS) $(LDLIBS)

.PHONY: run clean

run: main
	./main

clean:
	rm -f main
