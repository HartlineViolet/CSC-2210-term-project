#include <chrono>
#include <iostream>
#include <memory>
#include <thread>
#include <SDL3/SDL.h>

#include "Icon.h"
#include "Simulation.h"

constexpr int WINDOW_WIDTH {1600};
constexpr int WINDOW_HEIGHT {800};
constexpr int PIXEL_SIZE {4};
string type {"Sand"};

const string SAVE_LOCATION {"../local_save.txt"};

void renderGUI(SDL_Renderer* renderer) {
    float baseSize {PIXEL_SIZE * 8};
    float marginSize {PIXEL_SIZE * 8};
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);

    SDL_FRect base = {
        WINDOW_WIDTH - baseSize - marginSize,
        marginSize,
        baseSize,
        baseSize
    };

    SDL_RenderFillRect(renderer, &base);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "Test window",
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    Simulation simulation(WINDOW_WIDTH/PIXEL_SIZE, WINDOW_HEIGHT/PIXEL_SIZE, PIXEL_SIZE);

    bool running = true;
    SDL_Event event;

    bool mouseDown = false;
    int x {0};
    int y {0};

    simulation.load(SAVE_LOCATION);

    Icon icon {"./icon.txt"};

    //game loop
    while (running) {
        this_thread::sleep_for(chrono::milliseconds(5));

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }

            if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.key) {
                    case SDLK_1:
                        type = "Sand";
                        break;
                    case SDLK_2:
                        type = "Rock";
                        break;
                    case SDLK_3:
                        type = "Water";
                        break;
                    case SDLK_4:
                        type = "Steel";
                        break;
                    case SDLK_S:
                        if (simulation.save(SAVE_LOCATION)) {
                            cout << "Saved!\n";
                        } else {cout << "Failed to save\n";}
                }
            }

            //rework later this checks all mouse clicks, bad
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                mouseDown = true;
            } else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
                mouseDown = false;
            }
            x = static_cast<int>(event.button.x) / PIXEL_SIZE;
            y = static_cast<int>(event.button.y) / PIXEL_SIZE;
        }
        if (mouseDown) {
            simulation.addPixel(type, x, y);
        }
        simulation.update();
        simulation.render(renderer);

        renderGUI(renderer);
        icon.draw(renderer, PIXEL_SIZE);
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

