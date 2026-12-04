#include "Pixel.h"

#include <algorithm>

#include "SDL3/SDL_pixels.h"

#include <iostream>
#include <algorithm>
#include <utility>
#include <vector>
#include <string>
#include <unordered_map>


#include "Simulation.h"

using namespace std;

const vector<string> metals = {"Steel","MoltenSteel",
    "CopperPowder", "Copper", "MoltenCopper",
    "GoldPowder","Gold","MoltenGold"};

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

string Pixel::getState() const {
    return state_;
}

void Pixel::setConductivity(float conductivity) {
    conductivity_ = conductivity;
}

int Pixel::random(int a, int b) {
    return a + rand() % (b - a + 1);
}

void Pixel::tempInteraction(Simulation& simulation) {
    float temp = temp_;
    int x = x_;
    int y = y_;
    SDL_Color c = color_;
    if (temp_ > meltTemp_) {
        simulation.setPixel(meltType_, x_, y_);
        //cout << meltType_ << endl;
        simulation.setTemp(x,y,temp);
        if (std::count(metals.begin(), metals.end(), type_) >= 1) {
            simulation.setColor(x,y,c);
        }
        return;
    } if (temp_ < freezeTemp_) {
        simulation.setPixel(freezeType_, x_, y_);
        simulation.setTemp(x,y,temp);
        if (std::count(metals.begin(), metals.end(), type_) >= 1) {
            simulation.setColor(x,y,c);
        }
        return;
    }

    //finish

    if (std::count(metals.begin(), metals.end(), type_) >= 1) {
        float heat = std::clamp(
    (temp_ - baseTemp_) / (meltTemp_ - baseTemp_),
    0.0f,
    1.0f);

        // Heating color
        SDL_Color target;

        // Red -> Orange -> Yellow -> White
        if (heat < 0.33f) {
            float t = heat / 0.33f;
            target = {
                255,
                static_cast<Uint8>(40 + 80 * t),
                static_cast<Uint8>(120 * t),
                255
            };
        }
        else if (heat < 0.66f) {
            float t = (heat - 0.33f) / 0.33f;
            target = {
                255,
                static_cast<Uint8>(120 + 100 * t),
                static_cast<Uint8>(40 + 40 * t),
                255
            };
        }
        else {
            float t = (heat - 0.66f) / 0.34f;
            target = {
                255,
                static_cast<Uint8>(220 + 35 * t),
                static_cast<Uint8>(80 + 175 * t),
                255
            };
        }

        // Preserve the original color when cold
        float intensity = heat * 0.85f;

        color_ = {
            static_cast<Uint8>(baseColor_.r * (1.0f - intensity) + target.r * intensity),
            static_cast<Uint8>(baseColor_.g * (1.0f - intensity) + target.g * intensity),
            static_cast<Uint8>(baseColor_.b * (1.0f - intensity) + target.b * intensity),
            baseColor_.a
        };
    }
}

void Pixel::materialInteraction(Simulation &simulation) {}

void Pixel::setMeltTemp(float temp) {
    meltTemp_ = temp;
}

void Pixel::setFreezeTemp(float temp) {
    freezeTemp_ = temp;
}

void Pixel::setMeltType(string type) {
    meltType_ = type;
}

void Pixel::setFreezeType(string type) {
    freezeType_ = type;
}