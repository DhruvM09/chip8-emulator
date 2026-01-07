
#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <stdio.h>
#include "chip8.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 320


/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{	
	int res = load_game(argv[1]);
	if(res == 0){
		printf("Failed to load game.\n");
		return 1;
	}


    SDL_SetAppMetadata("chip8", "1.0", "");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("chip8", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
	// //Enable VSync
    //         if( SDL_SetRenderVSync( renderer, 1 ) == false )
    //         {
    //             SDL_Log( "Could not enable VSync! SDL error: %s\n", SDL_GetError() );
    //         }
    SDL_SetRenderLogicalPresentation(renderer, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{

	if(event->type == SDL_EVENT_KEY_DOWN) {
		switch(event->key.key) {
			case SDLK_1: key[0x1] = 1; break;
			case SDLK_2: key[0x2] = 1; break;
			case SDLK_3: key[0x3] = 1; break;
			case SDLK_4: key[0xC] = 1; break;

			case SDLK_Q: key[0x4] = 1; break;
			case SDLK_W: key[0x5] = 1; break;
			case SDLK_E: key[0x6] = 1; break;
			case SDLK_R: key[0xD] = 1; break;

			case SDLK_A: key[0x7] = 1; break;
			case SDLK_S: key[0x8] = 1; break;
			case SDLK_D: key[0x9] = 1; break;
			case SDLK_F: key[0xE] = 1; break;

			case SDLK_Z: key[0xA] = 1; break;
			case SDLK_X: key[0x0] = 1; break;
			case SDLK_C: key[0xB] = 1; break;
			case SDLK_V: key[0xF] = 1; break;
		}
	}
	if(event->type == SDL_EVENT_KEY_UP) {
		switch(event->key.key) {
			case SDLK_1: key[0x1] = 0; break;
			case SDLK_2: key[0x2] = 0; break;
			case SDLK_3: key[0x3] = 0; break;
			case SDLK_4: key[0xC] = 0; break;

			case SDLK_Q: key[0x4] = 0; break;
			case SDLK_W: key[0x5] = 0; break;
			case SDLK_E: key[0x6] = 0; break;
			case SDLK_R: key[0xD] = 0; break;

			case SDLK_A: key[0x7] = 0; break;
			case SDLK_S: key[0x8] = 0; break;
			case SDLK_D: key[0x9] = 0; break;
			case SDLK_F: key[0xE] = 0; break;

			case SDLK_Z: key[0xA] = 0; break;
			case SDLK_X: key[0x0] = 0; break;
			case SDLK_C: key[0xB] = 0; break;
			case SDLK_V: key[0xF] = 0; break;
		}
	}
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
		//emulation loop
		chip8_emulate_cycle();
		// debugRender();
	
    SDL_FRect rects[64*32];
    // const Uint64 now = SDL_GetTicks();

    /* we'll have the rectangles grow and shrink over a few seconds. */
    // const float direction = ((now % 2000) >= 1000) ? 1.0f : -1.0f;
    const float scale = 10;
	for (int y = 0; y < 32; ++y) {
		for (int x = 0; x < 64; ++x) {
			rects[y * 64 + x].x = x * scale;
			rects[y * 64 + x].y = y * scale;
			rects[y * 64 + x].w =  scale;
			rects[y * 64 + x].h =  scale;

			SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);  /* black*/
			if(gfx[y*64 + x] == 1)
				SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);  /* white, full alpha */
				
			SDL_RenderFillRect(renderer,  &rects[y*64 + x]);
		}
	}

    SDL_RenderPresent(renderer);  /* put it all on the screen! */
	SDL_Delay(2); //slow down emulation speed

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
}
