#pragma once

extern unsigned char key[16];
extern unsigned char gfx[64 * 32];
void chip8_initialize();
void chip8_emulate_cycle();
void debugRender();
int load_game(const char* filename);