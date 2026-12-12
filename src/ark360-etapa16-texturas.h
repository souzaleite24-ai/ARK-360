#ifndef ARK360_ETAPA16_TEXTURAS_H
#define ARK360_ETAPA16_TEXTURAS_H

#include <stdint.h>

#define TEXTURE_ATLAS_WIDTH 512
#define TEXTURE_ATLAS_HEIGHT 256
#define TEXTURE_ATLAS_TILE 128
#define TEXTURE_ATLAS_PIXELS 131072
#define WATER_TEXTURE_WIDTH 128
#define WATER_TEXTURE_HEIGHT 128
#define WATER_TEXTURE_PIXELS 16384

/* Atlas substituto procedural: areia, grama, rocha, casca, folhas,
 * escamas, branco e um tile de reserva. Formato A8R8G8B8. */
static uint32_t TEXTURE_ATLAS_PIXELS_DATA[TEXTURE_ATLAS_PIXELS];
static const uint32_t WATER_TEXTURE_PIXELS_DATA[1] = { 0xFFB8DCEB };

static void texture_atlas_generate(void)
{
    static const uint32_t base[8][3] = {
        {194, 164, 105}, {66, 132, 54}, {112, 112, 112},
        {105, 65, 35}, {42, 112, 48}, {92, 105, 118},
        {255, 255, 255}, {72, 92, 55}
    };
    for (uint32_t y = 0; y < TEXTURE_ATLAS_HEIGHT; ++y) {
        for (uint32_t x = 0; x < TEXTURE_ATLAS_WIDTH; ++x) {
            const uint32_t tile = (y / TEXTURE_ATLAS_TILE) * 4u + x / TEXTURE_ATLAS_TILE;
            const uint32_t lx = x % TEXTURE_ATLAS_TILE;
            const uint32_t ly = y % TEXTURE_ATLAS_TILE;
            int variation = (int)((lx * 17u + ly * 29u + (lx * ly) % 37u) % 31u) - 15;
            if (tile == 6u) variation = 0;
            uint32_t c[3];
            for (int k = 0; k < 3; ++k) {
                int v = (int)base[tile][k] + variation;
                if (v < 0) v = 0;
                if (v > 255) v = 255;
                c[k] = (uint32_t)v;
            }
            TEXTURE_ATLAS_PIXELS_DATA[y * TEXTURE_ATLAS_WIDTH + x] =
                0xFF000000u | (c[0] << 16) | (c[1] << 8) | c[2];
        }
    }
}

#endif
