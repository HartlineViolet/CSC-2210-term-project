#include "Icon.h"

#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

unordered_map<char, SDL_Color> COLORS;

void initColors() {
    COLORS['0'] = {0,0,0,0};
    COLORS['1'] = {0,0,0,255};
    COLORS['w'] = {255,255,255,255};
    COLORS['r'] = {255,0,0,255};
    COLORS['g'] = {0,255,0,255};
    COLORS['b'] = {84,192,255,255};
    COLORS['n'] = {135,227,255,255};
    COLORS['v'] = {153,248,255,255};
    COLORS['y'] = {237,197,109,255};
    COLORS['u'] = {214,160,66,255};
    COLORS['t'] = {235,185,99,255};
}

void Icon::initFile(string filename) {
    initColors();
    ifstream infile;
    infile.open(filename.c_str());
    if (infile.is_open()) {
        string line;
        getline(infile,line);
        width_ = stoi(line);
        getline(infile,line);
        height_ = stoi(line);
        getline(infile,line);
        x_ = stoi(line);
        getline(infile,line);
        y_ = stoi(line);

        iconGrid_.resize(height_);

        for (auto& row : iconGrid_) {
            row.resize(width_);
        }
        int j = 0 ;
        while (getline(infile, line)) {
            int i = 0;
            for (char c : line) {
                iconGrid_[j][i] = COLORS[c];
                i++;
            }
            j++;
        }
    }
    infile.close();
}


Icon::Icon(string filename) {
    initFile(filename);
}

Icon::Icon(string filename, string type) {
    initFile(filename);
    type_ = std::move(type);
}


void Icon::draw(SDL_Renderer* renderer, float pixelSize) {
    /*draws the hitbox for the icon
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_FRect back = {
        static_cast<float>(x_),
        static_cast<float>(y_),
        static_cast<float>(width_),
        static_cast<float>(height_)

    };
    SDL_RenderFillRect(renderer, &back);*/
    for (int y = height_ - 1; y >= 0; y--) {
        for (int x = 0; x < width_; x++) {
            if (iconGrid_[y][x].a == 0) {
                continue;
            }
            SDL_SetRenderDrawColor(renderer,
                iconGrid_[y][x].r, iconGrid_[y][x].g,
                iconGrid_[y][x].b, iconGrid_[y][x].a);
            SDL_FRect rect = {
                x_ + x*pixelSize,y_ + y*pixelSize,
                pixelSize,pixelSize
            };

            SDL_RenderFillRect(renderer, &rect);
        }
    }
}

void Icon::draw(SDL_Renderer* renderer, float pixelSize, SDL_Color borderColor) {
    SDL_SetRenderDrawColor(renderer,
        borderColor.r, borderColor.g,
        borderColor.b, borderColor.a);
    SDL_FRect rect = {x_-pixelSize,y_-pixelSize,
        static_cast<float>(width_)+pixelSize*2.f,
        static_cast<float>(height_)+pixelSize*2.f};
    SDL_RenderFillRect(renderer, &rect);
    draw(renderer, pixelSize);
}

bool Icon::inBounds(int x, int y) const {
    bool result = x >= x_ && x <= x_ + width_ && y >= y_ && y <= y_ + height_;
    return result;
}

void Icon::setPos(int x, int y) {
    x_ = x;
    y_ = y;
}

int Icon::getHeight() const {
    return height_;
}

int Icon::getWidth() const {
    return width_;
}

string Icon::type() const {
    return type_;
}

void Icon::setBorderColor(SDL_Color color) {
    borderColor_ = color;
}

SDL_Color Icon::borderColor() const {
    return borderColor_;
}
