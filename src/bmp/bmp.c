#include "bmp.h"
#include <stdio.h>
#include <stdlib.h>

#pragma pack(1)
typedef struct {
    unsigned short bfType;
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;
} BMPFileHeader;

typedef struct {
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
} BMPInfoHeader;
#pragma pack()

Image* read_bmp(const char* path){
    FILE* fp = fopen(path, "rb");
    if(!fp) return NULL;

    BMPFileHeader fh;
    BMPInfoHeader ih;
    fread(&fh, sizeof(fh), 1, fp);
    fread(&ih, sizeof(ih), 1, fp);

    if(fh.bfType != 0x4D42){
        fclose(fp);
        return NULL;
    }

    int channels = ih.biBitCount / 8;
    Image* img = create_image(ih.biWidth, abs(ih.biHeight), channels);

    fseek(fp, fh.bfOffBits, SEEK_SET);
    fread(img->data, ih.biSizeImage, 1, fp);

    fclose(fp);
    return img;
}

int write_bmp(const char* path, const Image* img){
    FILE* fp = fopen(path, "wb");
    if(!fp) return 0;

    int imgSize = img->width * img->height * img->channels;
    BMPFileHeader fh = {0x4D42, 54 + imgSize, 0, 0, 54};
    BMPInfoHeader ih = {40, img->width, img->height, 1, img->channels*8, 0, imgSize, 0, 0, 0, 0};

    fwrite(&fh, sizeof(fh), 1, fp);
    fwrite(&ih, sizeof(ih), 1, fp);
    fwrite(img->data, imgSize, 1, fp);

    fclose(fp);
    return 1;
}
