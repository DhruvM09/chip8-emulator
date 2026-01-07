#include "chip8.h"
#include <stdio.h>
#include <stdlib.h>

unsigned short opcode;
unsigned char memory[4096];
// unsigned char buffer[4096];
// int bufferSize;
unsigned char V[16];//registers V0 to VF
unsigned short I; //index register
unsigned short pc;//program counter
unsigned char gfx[64 * 32];
unsigned char delay_timer;
unsigned char sound_timer;
unsigned short stack[16];
unsigned short sp;
unsigned char key[16];
unsigned char chip8_fontset[80] =
{ 
  0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
  0x20, 0x60, 0x20, 0x20, 0x70, // 1
  0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
  0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
  0x90, 0x90, 0xF0, 0x10, 0x10, // 4
  0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
  0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
  0xF0, 0x10, 0x20, 0x40, 0x40, // 7
  0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
  0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
  0xF0, 0x90, 0xF0, 0x90, 0x90, // A
  0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
  0xF0, 0x80, 0x80, 0x80, 0xF0, // C
  0xE0, 0x90, 0x90, 0x90, 0xE0, // D
  0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
  0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

void chip8_initialize() {
    // Initialization code here
  pc     = 0x200;  // Program counter starts at 0x200
  opcode = 0;      // Reset current opcode	
  I      = 0;      // Reset index register
  sp     = 0;      // Reset stack pointer
 
	// Clear display
	for(int i = 0; i < 2048; ++i)
		gfx[i] = 0;

	// Clear stack
	for(int i = 0; i < 16; ++i)
		stack[i] = 0;

	for(int i = 0; i < 16; ++i)
		key[i] = V[i] = 0;

	// Clear memory
	for(int i = 0; i < 4096; ++i)
		memory[i] = 0;
	
 
  // Load fontset
for(int i = 0; i < 80; ++i)
    memory[i] = chip8_fontset[i];

    // load program into memory
// for(int i = 0; i < bufferSize; ++i)
  // memory[i + 512] = buffer[i];
}

void chip8_emulate_cycle() {
    // Emulation cycle code here
    opcode = memory[pc] << 8 | memory[pc + 1];

    // Decode opcode
  switch(opcode & 0xF000)
  {    
    
    case 0x0000:
      switch(opcode & 0x00FF)
      {
        case 0x00E0: // 00E0: Clears the screen
          // Execute opcode
          for(int i = 0; i < 64 * 32; ++i)
            gfx[i] = 0;
          pc += 2;
        break;
        
        case 0x00EE: // 00EE: Returns from subroutine
          // Execute opcode
          --sp;		
          pc = stack[sp];
          pc += 2;
        break;
        
        default:
          printf ("Unknown opcode: 0x%X\n", opcode);
      }
    break;
 
    case 0x1000:

      pc = opcode & 0x0FFF; // 1NNN: Jumps to address NNN

    break;

    case 0x2000: // 2NNN: Calls subroutine at NNN
      // Execute opcode
      stack[sp] = pc;
      ++sp;
      pc = opcode & 0x0FFF;
      break;
    
    case 0x3000: // 3XNN: Skips the next instruction if VX equals NN
      int x = (opcode & 0x0F00) >> 8;
      if(V[x] == (opcode & 0x00FF))
        pc += 4;
      else
        pc += 2;
    break;

    case 0x4000: // 4XNN: Skips the next instruction if VX doesn't equal NN
      x = (opcode & 0x0F00) >> 8;
      if(V[x] != (opcode & 0x00FF))
        pc += 4;
      else
        pc += 2;

    break;

    case 0x5000: // 5XY0: Skips the next instruction if VX equals VY
      x = (opcode & 0x0F00) >> 8;
      int y = (opcode & 0x00F0) >> 4;
      if(V[x] == V[y])
        pc += 4;
      else
        pc += 2;
    break;

    case 0x6000: // 6XNN: Sets VX to NN
      x = (opcode & 0x0F00) >> 8;
      V[x] = opcode & 0x00FF;
      pc += 2;
    break;

    case 0x7000: // 7XNN: Adds NN to VX (Carry flag is not changed)
      x = (opcode & 0x0F00) >> 8;
      V[x] += opcode & 0x00FF;
      pc += 2;
    break;
    case 0x8000:
      {
        x = (opcode & 0x0F00) >> 8;
        y = (opcode & 0x00F0) >> 4;
        switch(opcode & 0x000F)
        {
          case 0x0000: // 8XY0: Sets VX to the value of VY
            V[x] = V[y];
            pc += 2;
          break;

          case 0x0001: // 8XY1: Sets VX to VX or VY (Bitwise OR operation)
            V[x] |= V[y];
            pc += 2;
          break;

          case 0x0002: // 8XY2: Sets VX to VX and VY (Bitwise AND operation)
            V[x] &= V[y];
            pc += 2;
          break;

          case 0x0003: // 8XY3: Sets VX to VX xor VY
            V[x] ^= V[y];
            pc += 2;
          break;
        
          case 0x0004: // 8XY4: Adds VY to VX. VF is set to 1 when there's a carry, and to 0 when there isn't
            if(V[y] > (0xFF - V[x]))
              V[0xF] = 1; //carry
            else
              V[0xF] = 0;
            V[x] += V[y];
            pc += 2;
          break;
          
          case 0x0005: // 8XY5: VY is subtracted from VX. VF is set to 0 when there's a borrow, and 1 when there isn't
            if(V[x] < V[y])
              V[0xF] = 0; //there is a borrow
            else
              V[0xF] = 1;
            V[x] -= V[y];
            pc += 2;
           break;

           case 0x0006: // 8XY6: Stores the least significant bit of VX in VF and then shifts VX to the right by 1
                V[0xF] = V[x] & 0x1;
                V[x] >>= 1;
                pc += 2;
            break;
            case 0x0007: // 8XY7: Sets VX to VY minus VX. VF is set to 0 when there's a borrow, and 1 when there isn't
                if(V[y] < V[x])
                    V[0xF] = 0; //there is a borrow
                else
                    V[0xF] = 1;
                V[x] = V[y] - V[x];
                pc += 2;
            break;

            case 0x000E: // 8XYE: Stores the most significant bit of VX in VF and then shifts VX to the left by 1
                V[0xF] = (V[x] & 0x80) >> 7;
                V[x] <<= 1;
                pc += 2;

          default:
            printf ("Unknown opcode: 0x%X\n", opcode);
        }
      }
    break;

    case 0x9000: // 9XY0: Skips the next instruction if VX doesn't equal VY
      x = (opcode & 0x0F00) >> 8;
      y = (opcode & 0x00F0) >> 4;
      if(V[x] != V[y])
        pc += 4;
      else
        pc += 2;
    break;

    case 0xA000: // ANNN: Sets I to the address NNN
      // Execute opcode
      I = opcode & 0x0FFF;
      pc += 2;
    break;
 
    case 0xB000: // BNNN: Jumps to the address NNN plus V0
      // Execute opcode
      pc = (opcode & 0x0FFF) + V[0];
      break;
    case 0xC000: // CXNN: Sets VX to the result of a bitwise and operation on a random number and NN
      x = (opcode & 0x0F00) >> 8;
      V[x] = (rand() % 256) & (opcode & 0x00FF);
      pc += 2;
    break;
    
      case 0xD000:
        {
            // DXYN: Draws a sprite at coordinate (VX, VY) that has a width of 8 pixels and a height of N pixels
            x = V[(opcode & 0x0F00) >> 8];
            y = V[(opcode & 0x00F0) >> 4];
            unsigned short height = opcode & 0x000F;
            unsigned short pixel;
     
            V[0xF] = 0;
            for (int yline = 0; yline < height; yline++)
            {
            pixel = memory[I + yline];
            for(int xline = 0; xline < 8; xline++)
            {
                if((pixel & (0x80 >> xline)) != 0)
                {
                if(gfx[(x + xline + ((y + yline) * 64))] == 1)
                    V[0xF] = 1;                                 
                gfx[x + xline + ((y + yline) * 64)] ^= 1;
                }
            }
            }
     
            pc += 2;
        }
        break;
        case 0xE000:
          {
            x = (opcode & 0x0F00) >> 8;
            switch(opcode & 0x00FF)
            {
              case 0x009E: // EX9E: Skips the next instruction if the key stored in VX is pressed
                if(key[V[x]] != 0)
                  pc += 4;
                else
                  pc += 2;
              break;
     
              case 0x00A1: // EXA1: Skips the next instruction if the key stored in VX isn't pressed
                if(key[V[x]] == 0)
                  pc += 4;
                else
                  pc += 2;
              break;
              default:
                printf ("Unknown opcode: 0x%X\n", opcode);
            }
          }
          break;
    case 0xF000:
      {
        x = (opcode & 0x0F00) >> 8;
        switch(opcode & 0x00FF)
        {
          case 0x0007: // FX07: Sets VX to the value of the delay timer
            V[x] = delay_timer;
            pc += 2;
          break;
     
          case 0x000A: // FX0A: A key press is awaited, and then stored in VX
            {
              int key_press = 0;
     
              for(int i = 0; i < 16; ++i)
              {
                if(key[i] != 0)
                {
                  V[x] = i;
                  key_press = 1;
                }
              }
     
              // If we didn't receive a keypress, skip this cycle and try again.(not incrementing pc)
              if(key_press == 0)
                return;
     
              pc += 2;
            }
          break;
     
          case 0x0015: // FX15: Sets the delay timer to VX
            delay_timer = V[x];
            pc += 2;
          break;
     
          case 0x0018: // FX18: Sets the sound timer to VX
            sound_timer = V[x];
            pc += 2;
          break;
     
          case 0x001E: // FX1E: Adds VX to I VF is not affected

            I += V[x];
            pc += 2;
            break;
        
          case 0x0029: // FX29: Sets I to the location of the sprite for the character in VX. Characters 0-F (in hexadecimal) are represented by a 4x5 font
            I = V[x] * 5;
            pc += 2;
            break;
            case 0x0033: // FX33: Stores the binary-coded decimal representation of VX at the addresses I, I plus 1, and I plus 2
                memory[I]     = V[x] / 100;
                memory[I + 1] = (V[x] / 10) % 10;
                memory[I + 2] = (V[x] % 100) % 10;
                pc += 2;
            break;
            case 0x0055: // FX55: Stores V0 to VX in memory starting at address I
                for (int i = 0; i <= x; ++i)
                    memory[I + i] = V[i];

                // On the original interpreter, when the operation is done, I = I + X + 1.
                I += x + 1;
                pc += 2;
                break;
            case 0x0065: // FX65: Fills V0 to VX with values from memory starting at address I
                for (int i = 0; i <= x; ++i)
                    V[i] = memory[I + i];

                // On the original interpreter, when the operation is done, I = I + X + 1.
                I += x + 1;
                pc += 2;
            break;

          default:
            printf ("Unknown opcode: 0x%X\n", opcode);
        }
      }
      break;

 
    default:
      printf ("Unknown opcode: 0x%X\n", opcode);
  }  
 
  // Update timers
  if(delay_timer > 0)
    --delay_timer;
 
  if(sound_timer > 0)
  {
    if(sound_timer == 1)
      printf("BEEP!\n");
    --sound_timer;
  }  

}

void debugRender()
{
	// Draw
  //screen coordinates
  //(0,0) ...........
  // ................
  //.................(64,32)
	for(int y = 0; y < 32; ++y)
	{
		for(int x = 0; x < 64; ++x)
		{
			if(gfx[(y*64) + x] == 0) 
				printf("O");
			else 
				printf(" ");
		}
		printf("\n");
	}
	printf("\n");
}
int load_game(const char* filename) {
    // Load graphics from file into buffer
    chip8_initialize();
	printf("Loading: %s\n", filename);
		
	// Open file
	FILE * pFile = fopen(filename, "rb");
	if (pFile == NULL)
	{
		fputs ("File error", stderr); 
		return 0;
	}

	// Check file size
	fseek(pFile , 0 , SEEK_END);
	long lSize = ftell(pFile);
	rewind(pFile);
	printf("Filesize: %d\n", (int)lSize);
	
	// Allocate memory to contain the whole file
	char * buffer = (char*)malloc(sizeof(char) * lSize);
	if (buffer == NULL) 
	{
		fputs ("Memory error", stderr); 
		return 0;
	}

	// Copy the file into the buffer
	size_t result = fread (buffer, 1, lSize, pFile);
	if (result != lSize) 
	{
		fputs("Reading error",stderr); 
		return 0;
	}

	// Copy buffer to Chip8 memory
	if((4096-512) > lSize)
	{
		for(int i = 0; i < lSize; ++i)
			memory[i + 512] = buffer[i];
	}
	else
		printf("Error: ROM too big for memory");
	
	// Close file, free buffer
	fclose(pFile);
	free(buffer);

	return 1;
}
