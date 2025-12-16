#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

int main() {
    int width, height, channels;

    unsigned char* img = stbi_load("input.png", &width, &height, &channels, 3);
    if (!img) {
        printf("Errore nel caricare l'immagine\n");
        return 1;
    }
    channels = 3;
 
    for (int i = 0; i < width && i < height; i++) {
        int idx1 = (i * width + i)/ channels;
        img[idx1] = 0;
        img[idx1 + 1] = 0;
        img[idx1 + 2] = 0;

        int idx2 = (i * width + (width - 1 - i))/ channels;
        img[idx2] = 0;
        img[idx2 + 1] = 0;
        img[idx2 + 2] = 0;
    }
    stbi_write_bmp("output.bmp", width, height, channels, img);
    stbi_image_free(img);

    printf("Conversione completata: output.bmp\n");
    return 0;
}
