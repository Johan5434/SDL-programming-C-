CC := clang
CFLAGS = -Wall -O2 -I/opt/homebrew/opt/sdl2/include
LDFLAGS = -L/opt/homebrew/opt/sdl2/lib -lSDL2 -Wl,-rpath,/opt/homebrew/opt/sdl2/lib

program: main.c
	$(CC) $(CFLAGS) main.c -o program $(LDFLAGS)

clean:
	rm -f program

.PHONY: clean
