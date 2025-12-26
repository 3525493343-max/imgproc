#include "mirror.h"
#include <algorithm>

void mirrorH(Image &img) {
    int w = img.width;
    int h = img.height;
    int c = img.channels;
    auto &data = img.data;
    for(int y = 0; y < h; y++){
        for(int x = 0; x < w/2; x++){
            for(int k = 0; k < c; k++){
                int i1 = (y*w + x)*c + k;
                int i2 = (y*w + (w-1-x))*c + k;
                std::swap(data[i1], data[i2]);
            }
        }
    }
}

void mirrorV(Image &img) {
    int w = img.width;
    int h = img.height;
    int c = img.channels;
    auto &data = img.data;
    for(int y = 0; y < h/2; y++){
        for(int x = 0; x < w; x++){
            for(int k = 0; k < c; k++){
                int i1 = (y*w + x)*c + k;
                int i2 = ((h-1-y)*w + x)*c + k;
                std::swap(data[i1], data[i2]);
            }
        }
    }
}