#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <game/types.h>

static i32 const k_screen_width = 640;
static i32 const k_screen_height = 480;


int main(int argc, char* argv[])
{
    SDL_Log("Initializing app...");

    i32 retval = 0;
    SDL_Window* wnd = NULL;
    SDL_Surface* splash_image = NULL;
    SDL_Surface* wnd_surface = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) == false) {
        SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
        retval = 1;
        goto cleanup;
    }

    // Create hidden window to avoid a flash in case of a crash.
    wnd = SDL_CreateWindow("Hello, SDL!", k_screen_width, k_screen_height, SDL_WINDOW_HIDDEN);
    if (wnd == NULL) {
        SDL_Log("Failed to create an SDL window: %s", SDL_GetError());
        retval = 1;
        goto cleanup;
    }
    wnd_surface = SDL_GetWindowSurface(wnd);

    char const* filename = "hello-sdl3.bmp";
    splash_image = SDL_LoadBMP(filename);
    if (splash_image == NULL) {
        SDL_Log("Failed to load splash image (%s): %s", filename, SDL_GetError());
        retval = 1;
        goto cleanup;
    }

    SDL_ShowWindow(wnd);
    SDL_Log("App initialized. Hello, SDL!");

    bool should_quit = false;
    while (should_quit == false) {
        SDL_Event event;
        SDL_zero(event);
        while (SDL_PollEvent(&event) == true) {
            if (event.type == SDL_EVENT_QUIT) {
                should_quit = true;
            }
            else if (event.type == SDL_EVENT_KEY_UP) {
                if (event.key.key == SDLK_ESCAPE) {
                    should_quit = true;
                }
            }
        }
        // event loop

        SDL_FillSurfaceRect(wnd_surface, NULL, SDL_MapSurfaceRGB(wnd_surface, 0xFF, 0xFF, 0xFF));
        SDL_BlitSurface(splash_image, NULL, wnd_surface, NULL);
        SDL_UpdateWindowSurface(wnd);
    }
    // main loop

cleanup:
    if (splash_image != NULL) {
        SDL_DestroySurface(splash_image);
        splash_image = NULL;
    }
    if (wnd != NULL) {
        SDL_DestroyWindow(wnd);
        wnd = NULL;
        wnd_surface = NULL;
    }
    SDL_Quit();
    return retval;
}
