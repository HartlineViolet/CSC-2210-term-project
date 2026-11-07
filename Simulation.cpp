#include "Simulation.h"

#include <iostream>
#include <ostream>

using namespace std;

Simulation::Simulation(int width, int height)
    : width_{width},
      height_{height} {

    grid_.resize(height_);

    for (auto& row : grid_) {
        row.resize(width_);
    }
}

bool Simulation::isEmpty(int x, int y) const {

    if (x < 0 || x >= width_ || y < 0 || y >= height_)
        return false;

    return grid_[y][x] == nullptr;
}

//unused rn maybe used later
bool Simulation::movePixel(Pixel& pixel, int newX, int newY) {
    if (!isEmpty(newX, newY))
        return false;

    int oldX = pixel.getX();
    int oldY = pixel.getY();

    grid_[newY][newX] = std::move(grid_[oldY][oldX]);
    grid_[newY][newX]->setPos(newX, newY);

    return true;
}

/*
 * adds a pixel to the grid
 */
void Simulation::addPixel(std::unique_ptr<Pixel> pixel) {
    int x = pixel->getX();
    int y = pixel->getY();

    if (isEmpty(x, y)) {
        grid_[y][x] = std::move(pixel);
    }
}

/*
 * simply calls update on every non-null pixel
 */
void Simulation::update() {
    for (int y = height_ - 1; y >= 0; y--) {
        for (int x = 0; x < width_; x++) {
            if (grid_[y][x] != nullptr) {
                grid_[y][x]->update(*this);
            }
        }
    }
}

void Simulation::render(SDL_Renderer* renderer) const {

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    constexpr int PIXEL_SIZE = 8;

    for (const auto& row : grid_) {
        for (const auto& pixel : row) {

            if (pixel == nullptr)
                continue;

            SDL_Color color = pixel->getColor();

            SDL_SetRenderDrawColor(
                renderer,
                color.r,
                color.g,
                color.b,
                color.a
            );

            SDL_FRect rect = {
                static_cast<float>(pixel->getX() * PIXEL_SIZE),
                static_cast<float>(pixel->getY() * PIXEL_SIZE),
                static_cast<float>(PIXEL_SIZE),
                static_cast<float>(PIXEL_SIZE)
            };

            SDL_RenderFillRect(renderer, &rect);
        }
    }

    SDL_RenderPresent(renderer);
}