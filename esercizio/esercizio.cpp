#define _CRT_SECURE_NO_WARNINGS_

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <iostream>

int main() {
    int width, height, channels;
    unsigned char* img = stbi_load("sfondo.png", &width, &height, &channels, 3);
    if (!img) {
        std::cerr << "Errore nel caricamento dell'immagine\n";
        return 1;
    }

    int size = width * height * 3;

    for (int i = 0; i < size; i++) {
        if (img[i] > 128)
            img[i] = 255 - img[i];
    }

    if (!stbi_write_png("output.png", width, height, 3, img, width * 3)) {
        std::cerr << "Errore nel salvataggio dell'immagine\n";
        stbi_image_free(img);
        return 1;
    }

    stbi_image_free(img);

    std::cout << "Filtro solarizzazione applicato con successo!\n";
    return 0;
}