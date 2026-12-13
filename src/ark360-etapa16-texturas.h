#ifndef ARK360_ETAPA16_TEXTURAS_H
#define ARK360_ETAPA16_TEXTURAS_H

#include <stdint.h>

#define TEXTURE_ATLAS_WIDTH 512
#define TEXTURE_ATLAS_HEIGHT 512
#define TEXTURE_ATLAS_TILE 128
#define TEXTURE_ATLAS_PIXELS 262144
#define WATER_TEXTURE_WIDTH 128
#define WATER_TEXTURE_HEIGHT 128
#define WATER_TEXTURE_PIXELS 16384

/* Atlas substituto procedural: areia, grama, rocha, casca, folhas,
 * escamas, branco e um tile de reserva. Formato A8R8G8B8. */
#include <math.h>

static uint32_t TEXTURE_ATLAS_PIXELS_DATA[TEXTURE_ATLAS_PIXELS];
static const uint32_t WATER_TEXTURE_PIXELS_DATA[1] = { 0xFFB8DCEB };

/* Etapa 28.1.41: texturas procedurais em tons de cinza (a cor vem do
 * vertice). Todos os padroes repetem em 128 px, sem emenda. */
static uint32_t tex_hash(uint32_t x, uint32_t y, uint32_t seed)
{
    uint32_t h = x * 374761393u + y * 668265263u + seed * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

/* Ruido suave em 0..1 com celulas de "cell" px (divisor de 128). */
static float tex_noise(uint32_t x, uint32_t y, uint32_t cell, uint32_t seed)
{
    const uint32_t n = 128u / cell, ix = x / cell, iy = y / cell;
    float fx = (float)(x % cell) / (float)cell, fy = (float)(y % cell) / (float)cell;
    fx = fx * fx * (3.0f - 2.0f * fx);
    fy = fy * fy * (3.0f - 2.0f * fy);
    const float a = (float)(tex_hash(ix % n, iy % n, seed) & 255u);
    const float b = (float)(tex_hash((ix + 1u) % n, iy % n, seed) & 255u);
    const float c = (float)(tex_hash(ix % n, (iy + 1u) % n, seed) & 255u);
    const float d = (float)(tex_hash((ix + 1u) % n, (iy + 1u) % n, seed) & 255u);
    const float top = a + (b - a) * fx, bottom = c + (d - c) * fx;
    return (top + (bottom - top) * fy) / 255.0f;
}

/* Distancia com volta ao redor do tile. */
static int tex_wrap(int d)
{
    return ((d + 64) & 127) - 64;
}

/* Diferenca entre os dois pontos mais proximos (0 = borda da celula). */
static float tex_cell_edge(uint32_t x, uint32_t y, uint32_t seed)
{
    float d1 = 1e9f, d2 = 1e9f;
    for (uint32_t i = 0; i < 14u; ++i) {
        const int px = (int)(tex_hash(i, 1u, seed) & 127u);
        const int py = (int)(tex_hash(i, 2u, seed) & 127u);
        const int dx = tex_wrap((int)x - px), dy = tex_wrap((int)y - py);
        const float d = sqrtf((float)(dx * dx + dy * dy));
        if (d < d1) { d2 = d1; d1 = d; } else if (d < d2) d2 = d;
    }
    return d2 - d1;
}

/* Manchas alongadas (folhas e tufos): devolve o tom da que cobre o pixel. */
static float tex_blobs(uint32_t x, uint32_t y, uint32_t seed, uint32_t count,
                       int half_w, int half_h, float base)
{
    float v = base;
    for (uint32_t i = 0; i < count; ++i) {
        const int dy = tex_wrap((int)y - (int)(tex_hash(i, 2u, seed) & 127u));
        if (dy < -half_h || dy > half_h) continue;
        const int slant = (int)(tex_hash(i, 3u, seed) % 3u) - 1;
        const int dx = tex_wrap((int)x - (int)(tex_hash(i, 1u, seed) & 127u)) - slant * dy / 3;
        if (dx * dx * half_h * half_h + dy * dy * half_w * half_w >
            half_w * half_w * half_h * half_h) continue;
        v = 205.0f + (float)(tex_hash(i, 4u, seed) % 51u) - (float)(dy > 0 ? dy * 2 : 0);
    }
    return v;
}

static uint32_t tex_value(uint32_t tile, uint32_t x, uint32_t y)
{
    const float fine = tex_noise(x, y, 4u, 11u) - 0.5f;
    const float big = tex_noise(x, y, 32u, 23u) - 0.5f;
    float v = 235.0f;
    switch (tile) {
    case 0: /* areia: graos e ondulacoes */
        v = 232.0f + fine * 34.0f + big * 12.0f +
            13.0f * sinf(6.2831853f * (float)(y * 4u) / 128.0f + big * 6.0f);
        break;
    case 1: /* grama: tufos */
        v = tex_blobs(x, y, 31u, 260u, 2, 7, 196.0f) + fine * 14.0f + big * 20.0f;
        break;
    case 2: /* rocha: manchas e rachaduras */
        v = 232.0f + fine * 26.0f + (tex_noise(x, y, 16u, 41u) - 0.5f) * 44.0f;
        if (tex_cell_edge(x, y, 43u) < 1.6f) v -= 52.0f;
        break;
    case 3: /* madeira: veios verticais */
        v = 224.0f + 26.0f * sinf(6.2831853f * (float)(x * 9u) / 128.0f +
            (tex_noise(x, y, 16u, 53u) - 0.5f) * 5.0f) + fine * 20.0f;
        break;
    case 4: /* folhas */
        v = tex_blobs(x, y, 61u, 150u, 5, 8, 172.0f) + fine * 12.0f;
        break;
    case 5: { /* escamas em fileiras alternadas */
        const uint32_t row = y / 16u;
        const uint32_t sx = (x + (row & 1u) * 8u) & 15u;
        const float dx = ((float)sx - 7.5f) / 8.0f, dy = (float)(y & 15u) / 16.0f;
        const float r = dx * dx + dy * dy;
        v = r > 0.85f ? 178.0f : 250.0f - r * 42.0f;
        v += fine * 14.0f;
        break;
    }
    case 6: /* branco liso */
        return 255u;
    case 8: { /* T-Rex: couro granulado com listras escuras */
        v = 232.0f + fine * 30.0f;
        if (tex_cell_edge(x & 31u, y & 31u, 71u) < 1.5f) v -= 30.0f;
        const float stripe = sinf(6.2831853f * (float)(x * 3u) / 128.0f + big * 5.0f);
        if (stripe > 0.45f) v -= 55.0f * (stripe - 0.45f) / 0.55f + 12.0f;
        break;
    }
    case 9: /* Triceratops: placas grossas e enrugadas */
        v = 230.0f + big * 26.0f + fine * 22.0f +
            12.0f * sinf(6.2831853f * (float)(y * 9u) / 128.0f + tex_noise(x, y, 16u, 73u) * 7.0f);
        if (tex_cell_edge(x, y, 75u) < 2.6f) v -= 58.0f;
        break;
    case 10: /* Estegossauro: manchas */
        v = 236.0f + fine * 24.0f;
        if (tex_noise(x, y, 16u, 79u) > 0.62f) v -= 62.0f;
        else if (tex_noise(x, y, 8u, 81u) > 0.70f) v -= 28.0f;
        break;
    case 11: /* Pteranodonte: pele com pelos curtos */
        v = tex_blobs(x, y, 83u, 300u, 1, 5, 214.0f) + fine * 16.0f + big * 18.0f;
        break;
    case 12: /* morcego: pelagem */
        v = tex_blobs(x, y, 89u, 420u, 2, 6, 180.0f) + fine * 26.0f;
        break;
    case 13: { /* aranha: pelos e faixas em V */
        v = tex_blobs(x, y, 97u, 340u, 1, 6, 206.0f) + fine * 18.0f;
        const uint32_t dx = x % 64u < 32u ? x % 64u : 63u - x % 64u;
        if (((y + dx) & 31u) < 9u) v -= 55.0f;
        break;
    }
    case 14: { /* centopeia: aneis de quitina com brilho */
        const float t = (float)(y & 31u) / 31.0f;
        v = 255.0f - 60.0f * fabsf(t - 0.3f) + fine * 10.0f;
        if ((y & 31u) >= 28u) v = 150.0f;
        if (tex_noise(x, y, 4u, 101u) > 0.78f) v -= 24.0f;
        break;
    }
    case 15: { /* membrana das asas: veias */
        v = 232.0f + big * 20.0f + fine * 10.0f;
        const float a = sinf(6.2831853f * (float)((x + y / 2u) * 4u) / 128.0f + big * 3.0f);
        if (a > 0.93f) v -= 60.0f;
        if (tex_cell_edge(x, y, 103u) < 1.0f) v -= 22.0f;
        break;
    }
    default: /* reserva */
        v = 235.0f + fine * 16.0f;
        break;
    }
    return v < 0.0f ? 0u : v > 255.0f ? 255u : (uint32_t)v;
}

static void texture_atlas_generate(void)
{
    for (uint32_t y = 0; y < TEXTURE_ATLAS_HEIGHT; ++y) {
        for (uint32_t x = 0; x < TEXTURE_ATLAS_WIDTH; ++x) {
            const uint32_t tile = (y / TEXTURE_ATLAS_TILE) * 4u + x / TEXTURE_ATLAS_TILE;
            const uint32_t v = tex_value(tile, x % TEXTURE_ATLAS_TILE, y % TEXTURE_ATLAS_TILE);
            TEXTURE_ATLAS_PIXELS_DATA[y * TEXTURE_ATLAS_WIDTH + x] =
                0xFF000000u | (v << 16) | (v << 8) | v;
        }
    }
}

#endif
