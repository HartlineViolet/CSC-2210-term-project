#ifndef CSC_2210_TERM_PROJECT_SIMULATION_H
#define CSC_2210_TERM_PROJECT_SIMULATION_H

#include <vector>
#include <memory>

#include "Pixel.h"

class Simulation {
private:
    int width_;
    int height_;
    std::vector<std::vector<std::unique_ptr<Pixel>>> grid_;

public:
    Simulation(int width, int height);

    bool isEmpty(int x, int y) const;

    bool movePixel(Pixel& pixel, int newX, int newY);

    void addPixel(std::unique_ptr<Pixel> pixel);

    void update();

    void render(SDL_Renderer* renderer) const;
};


#endif //CSC_2210_TERM_PROJECT_SIMULATION_H
