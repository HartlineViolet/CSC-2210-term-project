#include "Pixel.h"
#include "SDL3/SDL_pixels.h"

#include <iostream>
#include <utility>
#include <vector>
#include <string>

using namespace std;

Pixel::Pixel(int x, int y) :
    x_{x}, y_{y}, color_{SDL_Color{255,255,255,255}} {}

Pixel::Pixel(int x, int y, SDL_Color color) : x_{x}, y_{y}, color_{color} {}

SDL_Color Pixel::getColor() const {
    return color_;
}

SDL_Color Pixel::getBaseColor() const {
    return baseColor_;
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
    << "(" << static_cast<int>(getColor().r) << ", "
    << static_cast<int>(getColor().g) << ", "
    << static_cast<int>(getColor().b) << ")"
    << endl;
}

string Pixel::getType() const {
    return type_;
}

float Pixel::getTemp() const {
    return temp_;
}

void Pixel::setTemp(float temp) {
    temp_ = temp;
}

void Pixel::setType(const string& type) {
    type_ = type;
}

float Pixel::getConductivity() const {
    return conductivity_;
}

void Pixel::setConductivity(float conductivity) {
    conductivity_ = conductivity;
}

int Pixel::random(int a, int b) {
    return a + rand() % (b - a + 1);
}

void Pixel::tempInteraction(Simulation& simulation) {

}