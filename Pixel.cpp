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

void Pixel::move(const int x, const int y, const int dir) {
    switch (dir) {
        case 1: //up
            setPos(x, y-8);
            break;
        case 2: //up,right
            setPos(x+8, y-8);
            break;
        case 3: //right
            setPos(x+8, y);
            break;
        case 4: //down,right
            setPos(x+8, y+8);
            break;
        case 5: //down
            setPos(x, y+8);
            break;
        case 6: //down, left
            setPos(x-8, y+8);
            break;
        case 7: //left
            setPos(x-8, y);
            break;
        case 8: //up,left
            setPos(x-8, y-8);
            break;
        default: break; //moves nowhere
    }
}
