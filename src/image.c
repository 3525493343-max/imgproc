#include "image.h"
#include <stdlib.h>
#include <string.h>

Image* create_image(int width, int height, int channels) {
    Image* img = (Image*)malloc(sizeof(Image));
    if (!img) return NULL;
    
    img->width = width;
    img->height = height;
    img->channels = channels;
    
    size_t data_size = width * height * channels;
    img->data = (unsigned char*)malloc(data_size);
    if (!img->data) {
        free(img);
        return NULL;
    }
    
    memset(img->data, 0, data_size);
    return img;
}

void free_image(Image* img) {
    if (img) {
        free(img->data);
        free(img);
    }
}