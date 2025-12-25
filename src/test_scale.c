#include "scale.h"
#include <stdio.h>
#include <assert.h>

int main(){
    Image* img = load_bmp("test.bmp");
    assert(img != NULL);

    Image* s = scale_nearest(img, 50);
    assert(s != NULL);
    assert(s->width == img->width/2);
    assert(s->height == img->height/img->width/2);

    printf("Nearest scaling test passed!\n");

    free_image(img);
    free_image(s);
    return 0;
}
