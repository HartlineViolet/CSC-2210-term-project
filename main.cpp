#include <chrono>
#include <iostream>
#include <memory>
#include <thread>
#include <SDL3/SDL.h>

#include "Simulation.h"
#include "powders/Sand.h"
#include "solids/Rock.h"
#include "liquids/Water.h"
#include "immovable_materials/Steel.h"

constexpr int WINDOW_WIDTH {1600};
constexpr int WINDOW_HEIGHT {800};
constexpr int PIXEL_SIZE {8};
string type {"Steel"};

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "Test window",
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    Simulation simulation(WINDOW_WIDTH/PIXEL_SIZE, WINDOW_HEIGHT/PIXEL_SIZE);

    bool running = true;
    SDL_Event event;

    bool mouseDown = false;
    int x {0};
    int y {0};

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
            if (type == "Sand") {
                simulation.addPixel(make_unique<Sand>(x, y));
            } else if (type == "Rock") {
                simulation.addPixel(make_unique<Rock>(x, y));
            } else if (type == "Water") {
                simulation.addPixel(make_unique<Water>(x, y));
            } else if (type == "Steel") {
                simulation.addPixel(make_unique<Steel>(x, y));
            }
        }
        simulation.update();
        simulation.render(renderer);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}