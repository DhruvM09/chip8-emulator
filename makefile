
all:
	gcc -std=c17 main.c chip8.c -ISDL\include  -LSDL\lib -Wall -lmingw32 -lSDL3 -o chip8_emulator
graphics: 
	gcc -std=c17 graphics.c -ISDL\include -LSDL\lib -Wall -lmingw32 -lSDL3 -o graphics