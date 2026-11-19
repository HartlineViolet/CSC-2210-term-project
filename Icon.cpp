#include "Icon.h"

#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

unordered_map<char, SDL_Color> COLORS;

void initColors() {
    COLORS['0'] = {0,0,0,0};
    COLORS['w'] = {255,255,255,255};
    COLORS['r'] = {255,0,0,255};
    COLORS['g'] = {0,255,0,255};
    COLORS['b'] = {0,0,255,255};
}


Icon::Icon(string filename) {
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
            if (!iconGrid_[y][x].a) {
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

bool Icon::inBounds(int x, int y) const {
    return x >= x_ && x <= x_ + width_ && y >= y_ && y <= y_ + height_;
}
