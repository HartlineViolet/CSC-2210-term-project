#include "Simulation.h"

#include <iostream>
#include <fstream>
#include <sstream>

#include "immovable_materials/Steel.h"
#include "liquids/Water.h"
#include "powders/Sand.h"
#include "solids/Rock.h"

using namespace std;

Simulation::Simulation(int width, int height, int pixelSize)
    : width_{width},
      height_{height}, pixelSize_ {pixelSize} {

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
void Simulation::addPixel(string type, int x, int y) {
    if (type == "Sand") {
        addHelper(make_unique<Sand>(x, y));
    } else if (type == "Rock") {
        addHelper(make_unique<Rock>(x, y));
    } else if (type == "Water") {
        addHelper(make_unique<Water>(x, y));
    } else if (type == "Steel") {
        addHelper(make_unique<Steel>(x, y));
    }
}

void Simulation::addHelper(unique_ptr<Pixel> pixel) {
    int x = pixel->getX();
    int y = pixel->getY();
    if (isEmpty(x, y)) {
        grid_[y][x] = std::move(pixel);
    }
}

/*
 * set a pixel to the grid
 */
void Simulation::setPixel(std::unique_ptr<Pixel> pixel) {
    int x = pixel->getX();
    int y = pixel->getY();

    grid_[y][x] = std::move(pixel);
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
                static_cast<float>(pixel->getX() * pixelSize_),
                static_cast<float>(pixel->getY() * pixelSize_),
                static_cast<float>(pixelSize_),
                static_cast<float>(pixelSize_)
            };

            SDL_RenderFillRect(renderer, &rect);

        }
    }

    //SDL_RenderPresent(renderer);
}

bool Simulation::save(const string& filename) const{
    ofstream outfile;
    outfile.open(filename.c_str());
    if (outfile.is_open()) {
        for (int y = height_ - 1; y >= 0; y--) {
            for (int x = 0; x < width_; x++) {
                if (grid_[y][x] != nullptr) {
                    outfile << x << " " << y << " "
                    << grid_[y][x]->getType() << " "
                    << grid_[y][x]->getTemp() << " " << endl;
                }
            }
        }
        outfile.close();
        return true;
    }
    return false;

}

bool Simulation::load(const string& filename) {
    ifstream infile;
    infile.open(filename.c_str());
    if (infile.is_open()) {
        string line;
        while (getline(infile, line)) {
            int x = -1;
            int y = -1;
            string type;
            int temp = -1;

            istringstream iss(line);
            if (iss >> x >> y >> type >> temp) {
                addPixel(type, x, y);
                grid_[y][x]->setTemp(temp);
            }
        }
        infile.close();
        return true;
    }
    return false;
}
