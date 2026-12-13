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

    ifstream infile(filename);

    if (!infile.is_open()) {
        cerr << "Failed to open icon file: " << filename << endl;
        return;
    }

    string line;

    if (!getline(infile, line)) return;
    width_ = stoi(line)/4;

    if (!getline(infile, line)) return;
    height_ = stoi(line)/4;

    if (!getline(infile, line)) return;
    x_ = stoi(line);

    if (!getline(infile, line)) return;
    y_ = stoi(line);

    // Validate dimensions
    if (width_ <= 0 || height_ <= 0) {
        cerr << "Invalid icon dimensions: " << filename << endl;
        width_ = height_ = 0;
        return;
    }

    iconGrid_.assign(height_, vector<SDL_Color>(width_, {0,0,0,0}));

    for (int j = 0; j < height_; j++) {
        if (!getline(infile, line)) {
            cerr << "Missing icon row: " << filename << endl;
            iconGrid_.clear();
            width_ = height_ = 0;
            return;
        }

        if (line.size() != width_) {
            cerr << "Incorrect row width in: " << filename
                 << " Row: " << j
                 << " Expected: " << width_
                 << " Got: " << line.size() << endl;

            iconGrid_.clear();
            width_ = height_ = 0;
            return;
        }

        for (int i = 0; i < width_; i++) {
            auto it = COLORS.find(line[i]);

            if (it == COLORS.end()) {
                cerr << "Unknown color character: " << line[i] << endl;
                continue;
            }

            iconGrid_[j][i] = it->second;
        }
    }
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
    return x >= x_ && x < x_ + width_ &&
           y >= y_ && y < y_ + height_;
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
