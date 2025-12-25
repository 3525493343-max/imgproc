#include "bmp/bmp.h"
#include <stdio.h>

int main(){
    Image* img = read_bmp("test.bmp");
    if(!img){
        printf("Read failed!\n");
        return 1;
    }
    printf("Read BMP success! %dx%d\n", img->width, img->height);
    write_bmp("out.bmp", img);
    printf("Write BMP success!\n");
    free_image(img);
    return 0;
}
