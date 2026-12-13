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
    for (uint32_t y = 0; y < TEXTURE_ATLAS_HEIGHT; ++y) {
        for (uint32_t x = 0; x < TEXTURE_ATLAS_WIDTH; ++x) {
            const uint32_t tile = (y / TEXTURE_ATLAS_TILE) * 4u + x / TEXTURE_ATLAS_TILE;
            const uint32_t lx = x % TEXTURE_ATLAS_TILE;
            const uint32_t ly = y % TEXTURE_ATLAS_TILE;
            int variation = (int)((lx * 17u + ly * 29u + (lx * ly) % 37u) % 31u) - 15;
            /* A cor vem do vertice: o tile so da o detalhe, em tons de
             * cinza com media ~0,90. O tile 6 e branco liso. */
            const uint32_t v = tile == 6u ? 255u : (uint32_t)(230 + variation * 3 / 2);
            TEXTURE_ATLAS_PIXELS_DATA[y * TEXTURE_ATLAS_WIDTH + x] =
                0xFF000000u | (v << 16) | (v << 8) | v;
        }
    }
}

#endif
