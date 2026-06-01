#include "..\\..\\GL\\SDLbin\\SDL3-3.4.2\\include\\SDL3\\SDL.h"
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow("Gallery Wall", 1000, 650, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

    // Load wall background
    SDL_Surface* wallSurface = IMG_Load("C:/Users/oghos/OneDrive/Desktop/Gift/wall2.jpg");
    SDL_Texture* wallTexture = SDL_CreateTextureFromSurface(renderer, wallSurface);
    SDL_DestroySurface(wallSurface);

    // Load the three scene images
    SDL_Surface* surface1 = IMG_Load("C:/Users/oghos/OneDrive/Pictures/Screenshots/hexagon.png");
    SDL_Texture* scene1 = SDL_CreateTextureFromSurface(renderer, surface1);
    SDL_DestroySurface(surface1);

    SDL_Surface* surface2 = IMG_Load("C:/Users/oghos/Downloads/scene2.png");
    SDL_Texture* scene2 = SDL_CreateTextureFromSurface(renderer, surface2);
    SDL_DestroySurface(surface2);

    SDL_Surface* surface3 = IMG_Load("C:/Users/oghos/Downloads/Beach Render 2.png");
    SDL_Texture* scene3 = SDL_CreateTextureFromSurface(renderer, surface3);
    SDL_DestroySurface(surface3);

    // Frame border thickness
    float border = 12.0f;

    // Frame positions - all sitting nicely inside the wall
    // Top row: two frames side by side
    SDL_FRect frame1 = { 60.0f,  60.0f,  380.0f, 260.0f };
    SDL_FRect frame2 = { 520.0f, 60.0f,  420.0f, 260.0f };
    // Bottom row: one frame centered
    SDL_FRect frame3 = { 280.0f, 360.0f, 380.0f, 240.0f };

    // Scene rects (inset by border thickness to sit inside the frame)
    SDL_FRect scene1Rect = { frame1.x + border, frame1.y + border, frame1.w - border * 2, frame1.h - border * 2 };
    SDL_FRect scene2Rect = { frame2.x + border, frame2.y + border, frame2.w - border * 2, frame2.h - border * 2 };
    SDL_FRect scene3Rect = { frame3.x + border, frame3.y + border, frame3.w - border * 2, frame3.h - border * 2 };

    bool running = true;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT)
                running = false;
        }

        // 1. Draw wall background stretched to fill whole window
        SDL_RenderTexture(renderer, wallTexture, NULL, NULL);

        // 2. Draw frame 1 (gold border, then scene inside)
        SDL_SetRenderDrawColor(renderer, 180, 140, 30, 255);
        SDL_RenderFillRect(renderer, &frame1);
        SDL_RenderTexture(renderer, scene1, NULL, &scene1Rect);

        // 3. Draw frame 2
        SDL_SetRenderDrawColor(renderer, 180, 140, 30, 255);
        SDL_RenderFillRect(renderer, &frame2);
        SDL_RenderTexture(renderer, scene2, NULL, &scene2Rect);

        // 4. Draw frame 3
        SDL_SetRenderDrawColor(renderer, 180, 140, 30, 255);
        SDL_RenderFillRect(renderer, &frame3);
        SDL_RenderTexture(renderer, scene3, NULL, &scene3Rect);

        // 5. Present to screen
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(scene1);
    SDL_DestroyTexture(scene2);
    SDL_DestroyTexture(scene3);
    SDL_DestroyTexture(wallTexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}