#include <chrono>
#include <iostream>
#include <thread>
#include <SDL3/SDL.h>

#include "Icon.h"
#include "Simulation.h"
#include "Window.h"

constexpr int WINDOW_WIDTH {1600};
constexpr int WINDOW_HEIGHT {800};
constexpr int PIXEL_SIZE {4};
constexpr int CURSOR_SIZE {1};
constexpr int KEY_DELAY {10}; //frames
string type {"Sand"};

const string SAVE_LOCATION {"./saves/local_save.txt"};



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
    simulation.setCursor(CURSOR_SIZE);

    bool running = true;
    SDL_Event event;

    bool mouseDown = false;
    bool invOpen = false;
    int x {0};
    int y {0};

    simulation.load(SAVE_LOCATION);

    Icon saveIcon {"./assets/save_icon.txt"};

    SDL_HideCursor();

    Icon waterIcon {"./assets/water.txt","Water"};
    Icon sandIcon {"./assets/sand.txt","Sand"};

    vector<Icon*> materialIcons = {&waterIcon, &sandIcon};

    Window materialPicker = Window(
        WINDOW_WIDTH*2/3,
        WINDOW_HEIGHT*2/3,
        WINDOW_WIDTH/2-WINDOW_WIDTH/3,
        WINDOW_HEIGHT/2-WINDOW_HEIGHT/3,
        {40,40,40},
        PIXEL_SIZE);
    materialPicker.addIcons(materialIcons);

    int keyDelay = 0;
    //game loop
    while (running) {
        Uint64 frameStart = SDL_GetPerformanceCounter();
        this_thread::sleep_for(chrono::milliseconds(5));
        if (keyDelay > 0) {
            keyDelay--;
        }

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }

            if (event.type == SDL_EVENT_KEY_DOWN) {
                if (event.key.key == SDLK_TAB) {
                    if (keyDelay == 0) {
                        invOpen = !invOpen;
                        keyDelay = KEY_DELAY;
                        mouseDown = false;
                    }
                }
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
                    case SDLK_5:
                        type = "Honey";
                        break;
                    case SDLK_6:
                        type = "Steam";
                        break;
                    case SDLK_7:
                        type = "MoltenRock";
                        break;
                    case SDLK_8:
                        type = "Coal";
                        break;
                    case SDLK_9:
                        type = "CopperPowder";
                        break;
                    case SDLK_Q:
                        type = "HEAT";
                        break;
                    case SDLK_A:
                        type = "HEAT2";
                        break;
                    case SDLK_Z:
                        type = "HEAT3";
                        break;
                    case SDLK_W:
                        type = "COLD";
                        break;
                    case SDLK_S:
                        type = "COLD2";
                        break;
                    case SDLK_X:
                        type = "COLD3";
                        break;
                    default: break;
                }
            }

            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                if (saveIcon.inBounds(event.button.x, event.button.y)) {
                    if (simulation.save(SAVE_LOCATION)) {
                        cout << "Saved!\n";
                    } else {cout << "Failed to save\n";}
                }else if (!invOpen) {
                    mouseDown = true;
                } else {
                    for (auto& m : materialIcons) {
                        if (m->inBounds(event.button.x, event.button.y)) {
                            type = m->type();
                            for (auto& i : materialIcons) {
                                i->setBorderColor({0,0,0,255});
                            }
                            m->setBorderColor({230,230,230,255});
                        }
                    }
                }
            } else if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
                mouseDown = false;
            }
            x = static_cast<int>(event.button.x) / PIXEL_SIZE;
            y = static_cast<int>(event.button.y) / PIXEL_SIZE;
        }
        if (mouseDown) {
            simulation.clickEvent(type,x,y);
            //simulation.addPixel(type, x, y);
        }
        simulation.update();
        simulation.render(renderer);

        if (invOpen) {
            materialPicker.draw(renderer);
        }

        simulation.renderMouse(x,y,renderer);

        saveIcon.draw(renderer, PIXEL_SIZE);



        SDL_RenderPresent(renderer);
        Uint64 frameEnd = SDL_GetPerformanceCounter();

        double frameTime = (double)(frameEnd - frameStart)
                           / SDL_GetPerformanceFrequency();

        double fps = 1.0 / frameTime;

        //std::cout << "FPS: " << fps << "\n";
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

