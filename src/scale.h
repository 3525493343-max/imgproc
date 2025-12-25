#ifndef SCALE_H
#define SCALE_H
#include "image.h"

Image* scale_nearest(const Image* img, int percent);
Image* scale_bilinear(const Image* img, int percent);
Image* scale_bicubic(const Image* img, int percent);

#endif