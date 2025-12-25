#include "scale.h"
#include <math.h>
#include <stdlib.h>

Image* scale_nearest(const Image* img, int percent){
    double s = percent / 100.0;
    int w = (int)(img->width * s);
    int h = (int)(img->height * s);

    Image* out = create_image(w, h, img->channels);

    for(int y=0; y<h; y++){
        for(int x=0; x<w; x++){
            int sx = (int)(x / s);
            int sy = (int)(y / s);
            if(sx >= img->width) sx = img->width - 1;
            if(sy >= img->height) sy = img->height - 1;

            for(int k=0; k<img->channels; k++){
                out->data[(y*w+x)*img->channels + k] =
                img->data[(sy*img->width+sx)*img->channels + k];
            }
        }
    }
    return out;
}

Image* scale_bilinear(const Image* img, int percent){ return NULL; }
Image* scale_bicubic(const Image* img, int percent){ return NULL; }
