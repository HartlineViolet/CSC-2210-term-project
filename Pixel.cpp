#include "Pixel.h"
#include "SDL3/SDL_pixels.h"

#include <iostream>
#include <vector>
#include <string>

using namespace std;

Pixel::Pixel(int x, int y) :
    x_{x}, y_{y}, color_{SDL_Color{255,255,255,255}} {}

Pixel::Pixel(int x, int y, SDL_Color color) : x_{x}, y_{y}, color_{color} {}

SDL_Color Pixel::getColor() const {
    return color_;
}

int Pixel::getX() const {
    return x_;
}
int Pixel::getY() const {
    return y_;
}

void Pixel::setPos(int x, int y) {
    x_ = x;
    y_ = y;
}

void Pixel::setColor(SDL_Color color) {
    color_ = color;
}


void Pixel::describe() const {
    cout << "(" << getX() << ", " << getY() << "), "
    << "(" << (int)getColor().r << ", " << (int)getColor().g << ", " << (int)getColor().b << ")"
    << endl;
}

int Pixel::random(int a, int b) {
    return a + rand() % (b - a + 1);
}
