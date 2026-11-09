#ifndef CSC_2210_TERM_PROJECT_SIMULATION_H
#define CSC_2210_TERM_PROJECT_SIMULATION_H

#include <vector>
#include <memory>

#include "Pixel.h"

using namespace std;

class Simulation {
private:
    int width_;
    int height_;
    vector<vector<unique_ptr<Pixel>>> grid_;
    int pixelSize_;
    void addHelper(unique_ptr<Pixel> pixel);
public:
    Simulation(int width, int height, int pixelSize);

    bool isEmpty(int x, int y) const;

    bool movePixel(Pixel& pixel, int newX, int newY);

    void addPixel(string type, int x, int y);

    void setPixel(unique_ptr<Pixel> pixel);

    void update();

    void render(SDL_Renderer* renderer) const;

    bool save(const string& filename) const;
    bool load(const string& filename);
};


#endif //CSC_2210_TERM_PROJECT_SIMULATION_H
