#include "Icon.h"

#include <fstream>
#include <iostream>
#include <string>

using namespace std;

Icon::Icon(string filename) {
    ifstream infile;
    infile.open(filename.c_str());
    if (infile.is_open()) {
        string line;
        getline(infile,line);
        height_ = stoi(line);
        getline(infile,line);
        width_ = stoi(line);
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
                switch (c) {
                    case '1':
                        iconGrid_[j][i] = 1;
                        break;
                    case '0':
                        iconGrid_[j][i] = 0;
                        break;
                    default: break;
                }
                i++;
            }
            j++;
        }
    }
    infile.close();
}


void Icon::draw(SDL_Renderer* renderer, int pixelSize) {
    for (int y = height_ - 1; y >= 0; y--) {
        for (int x = 0; x < width_; x++) {
            if (iconGrid_[y][x] == 0) {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            }
            cout << iconGrid_[y][x];
            SDL_FRect rect = {
                static_cast<float>(x_ + x*4),
                static_cast<float>(y_ + y*4),
                4,
                4
            };

            SDL_RenderFillRect(renderer, &rect);
        }
    }
}
