#include <chrono>
#include <iostream>
#include <memory>
#include <thread>
#include <SDL3/SDL.h>

#include "Simulation.h"
#include "Sand.h"
#include "Rock.h"

constexpr int WINDOW_WIDTH {800};
constexpr int WINDOW_HEIGHT {800};
constexpr int PIXEL_SIZE {8};
const string TYPE {"Rock"};

int main(int argc, char* argv[]) {

    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "Test window",
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    Simulation simulation(100, 100);

    bool running = true;
    SDL_Event event;

    //game loop
    while (running) {
        this_thread::sleep_for(chrono::milliseconds(50));
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }

            //rework later this checks all mouse clicks, bad
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                int x = static_cast<int>(event.button.x) / PIXEL_SIZE;
                int y = static_cast<int>(event.button.y) / PIXEL_SIZE;

                if (TYPE == "Sand") {
                    simulation.addPixel(std::make_unique<Sand>(x, y));
                } else if (TYPE == "Rock") {
                    simulation.addPixel(std::make_unique<Rock>(x, y));
                }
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