// ARK-360: ilha 3D procedural inicial para Xbox 360 (Xenos).
// Analógico esquerdo: movimenta o sobrevivente com intensidade gradual. Botão Back: sair.

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "ark360_shaders.h"
#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/shader.h"
#include "xsdk/splash.h"
#include "xsdk/texture.h"

enum {
	SPLASH_MS = 1500,
	BUFFERS = 2,
	SWAP_INTERVAL = 1,
	BEGIN_TIMEOUT_MS = 5000,
	FENCE_TIMEOUT_MS = 1000,
	CLEAR_ARGB = 0xFF87CEEB,
	GRID_CELLS = 32,
	GRID_VERTICES = (GRID_CELLS + 1) * (GRID_CELLS + 1),
	GRID_INDICES = GRID_CELLS * GRID_CELLS * 6,
	SCENE_MAX_VERTICES = 12000,
	SCENE_MAX_INDICES = 12000,
	VERTEX_FLOATS = 8,
	STRIDE_BYTES = VERTEX_FLOATS * 4,
	COLOR_OFFSET_BYTES = 12,
	UV_OFFSET_BYTES = 24,
	VERTICES_BYTES = SCENE_MAX_VERTICES * STRIDE_BYTES,
	INDICES_BYTES = SCENE_MAX_INDICES * 2,
	TEXTURE_SIZE = 64,
	CHECK_TEXELS = 8,
	MAX_WIDTH = 1280,
};

static const int32_t STICK_DEAD_ZONE = 8000;
static const float TURN_PER_FRAME = 0.035f;
static const float CAMERA_DISTANCE = 9.0f;
static const float PLAYER_SPEED = 0.085f;
static const float CAMERA_SMOOTHING = 0.12f;
static const float FIELD_OF_VIEW = 1.0f;
static const float NEAR = 0.1f;
static const float FAR = 100.0f;
static const float ISLAND_SIZE = 24.0f;

static const XsdkVertexElement layout[] = {
	{ .usage = XSDK_USAGE_POSITION, .format = XSDK_VERTEX_FLOAT3, .offset_bytes = 0 },
	{ .usage = XSDK_USAGE_COLOR, .format = XSDK_VERTEX_FLOAT3, .offset_bytes = COLOR_OFFSET_BYTES },
	{ .usage = XSDK_USAGE_TEXCOORD, .format = XSDK_VERTEX_FLOAT2, .offset_bytes = UV_OFFSET_BYTES },
};

typedef struct { float m[16]; } Matrix;

typedef struct {
	XsdkShader vertex;
	XsdkShader pixel;
	XsdkTexture texture;
	XsdkSamplerState sampler;
	XsdkDepthStencilState depth;
	volatile uint32_t *vertices;
	volatile uint32_t *indices;
	uint32_t index_count;
	volatile uint32_t *player_vertices;
	volatile uint32_t *player_indices;
	uint32_t player_index_count;
} Island;

static void log_checks(void);

static void write_gpu(volatile uint32_t *memory, const void *data, uint32_t size_bytes)
{
	for (uint32_t i = 0; i < size_bytes / 4; i++) {
		uint32_t word;
		memcpy(&word, (const uint8_t *)data + i * 4, 4);
		memory[i] = word;
	}
	xsdk_gpu_invalidate(xsdk_gpu_address(memory), size_bytes);
}

// Relevo determinístico: praia baixa, colinas centrais e pequenas elevações.
static float terrain_height(float x, float z)
{
	const float broad = 1.35f * sinf(x * 0.34f) * cosf(z * 0.27f);
	const float ridge = 1.8f * expf(-((x + 2.8f) * (x + 2.8f) + (z - 1.5f) * (z - 1.5f)) / 30.0f);
	const float hill = 2.4f * expf(-((x - 4.0f) * (x - 4.0f) + (z + 3.0f) * (z + 3.0f)) / 18.0f);
	const float shore = 0.55f * (fabsf(x) + fabsf(z)) / ISLAND_SIZE;
	return broad + ridge + hill - shore;
}

static void terrain_colour(float height, float *r, float *g, float *b)
{
	if (height < 0.25f) { *r = 0.76f; *g = 0.68f; *b = 0.42f; }
	else if (height > 2.0f) { *r = 0.42f; *g = 0.39f; *b = 0.28f; }
	else { *r = 0.24f; *g = 0.55f; *b = 0.20f; }
}

static float scene_vertices[SCENE_MAX_VERTICES][VERTEX_FLOATS];
static uint16_t scene_indices[SCENE_MAX_INDICES];

static bool add_triangle(uint32_t *vertex_count, uint32_t *index_count,
                         const float *a, const float *b, const float *c)
{
	if (*vertex_count + 3 > SCENE_MAX_VERTICES || *index_count + 3 > SCENE_MAX_INDICES)
		return false;
	const float *points[3] = { a, b, c };
	for (uint32_t p = 0; p < 3; p++) {
		memcpy(scene_vertices[*vertex_count], points[p], sizeof scene_vertices[0]);
		scene_indices[*index_count] = (uint16_t)*vertex_count;
		(*vertex_count)++;
		(*index_count)++;
	}
	return true;
}

static bool add_quad(uint32_t *vc, uint32_t *ic,
                     const float *a, const float *b, const float *c, const float *d)
{
	return add_triangle(vc, ic, a, b, c) && add_triangle(vc, ic, a, c, d);
}

static void make_point(float *v, float x, float y, float z,
                       float r, float g, float b, float u, float t)
{
	v[0] = x; v[1] = y; v[2] = z;
	v[3] = r; v[4] = g; v[5] = b;
	v[6] = u; v[7] = t;
}

static bool add_box(uint32_t *vc, uint32_t *ic, float x, float y, float z,
                    float hx, float hy, float hz, float r, float g, float b)
{
	float p[8][VERTEX_FLOATS];
	for (uint32_t i = 0; i < 8; i++)
		make_point(p[i], x + ((i & 1) ? hx : -hx),
			y + ((i & 2) ? hy : -hy), z + ((i & 4) ? hz : -hz),
			r, g, b, (float)(i & 1), (float)((i >> 1) & 1));
	static const uint8_t faces[6][4] = {
		{0, 2, 3, 1}, {4, 5, 7, 6}, {0, 1, 5, 4},
		{2, 6, 7, 3}, {0, 4, 6, 2}, {1, 3, 7, 5}
	};
	for (uint32_t i = 0; i < 6; i++)
		if (!add_quad(vc, ic, p[faces[i][0]], p[faces[i][1]],
			p[faces[i][2]], p[faces[i][3]]))
			return false;
	return true;
}

static bool add_pyramid(uint32_t *vc, uint32_t *ic, float x, float y, float z,
                        float radius, float height, float r, float g, float b)
{
	float base[4][VERTEX_FLOATS], tip[VERTEX_FLOATS];
	make_point(base[0], x-radius, y, z-radius, r, g, b, 0, 0);
	make_point(base[1], x+radius, y, z-radius, r, g, b, 1, 0);
	make_point(base[2], x+radius, y, z+radius, r, g, b, 1, 1);
	make_point(base[3], x-radius, y, z+radius, r, g, b, 0, 1);
	make_point(tip, x, y+height, z, r, g, b, 0.5f, 0.5f);
	for (uint32_t i = 0; i < 4; i++)
		if (!add_triangle(vc, ic, base[i], base[(i+1)&3], tip))
			return false;
	return true;
}

static bool make_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	// Água: plano azul abaixo da costa, grande o suficiente para cercar a ilha.
	float water[4][VERTEX_FLOATS];
	make_point(water[0], -20, -2.25f, -20, 0.10f, 0.42f, 0.68f, 0, 0);
	make_point(water[1],  20, -2.25f, -20, 0.10f, 0.42f, 0.68f, 8, 0);
	make_point(water[2],  20, -2.25f,  20, 0.08f, 0.34f, 0.60f, 8, 8);
	make_point(water[3], -20, -2.25f,  20, 0.08f, 0.34f, 0.60f, 0, 8);
	if (!add_quad(&vc, &ic, water[0], water[1], water[2], water[3]))
		return false;

	// Terreno 32x32 com areia, grama e encostas rochosas.
	float grid[GRID_VERTICES][VERTEX_FLOATS];
	for (uint32_t z = 0; z <= GRID_CELLS; z++) {
		for (uint32_t x = 0; x <= GRID_CELLS; x++) {
			const uint32_t i = z * (GRID_CELLS + 1) + x;
			const float wx = ((float)x / GRID_CELLS - 0.5f) * ISLAND_SIZE;
			const float wz = ((float)z / GRID_CELLS - 0.5f) * ISLAND_SIZE;
			const float h = terrain_height(wx, wz);
			float r, g, b;
			terrain_colour(h, &r, &g, &b);
			make_point(grid[i], wx, h, wz, r, g, b, (float)x / 4.0f, (float)z / 4.0f);
		}
	}
	for (uint32_t z = 0; z < GRID_CELLS; z++) {
		for (uint32_t x = 0; x < GRID_CELLS; x++) {
			const uint32_t a = z * (GRID_CELLS + 1) + x;
			const uint32_t b = a + 1;
			const uint32_t c = a + GRID_CELLS + 1;
			const uint32_t d = c + 1;
			if (!add_triangle(&vc, &ic, grid[a], grid[c], grid[b]) ||
			    !add_triangle(&vc, &ic, grid[b], grid[c], grid[d]))
				return false;
		}
	}

	// Primeiro T-Rex low-poly: corpo, pescoço, cabeça, mandíbula,
	// braços curtos, duas pernas e cauda segmentada.
	{
		const float tx = 0.0f, tz = -0.2f;
		const float ground = terrain_height(tx, tz);
		const float skin_r = 0.34f, skin_g = 0.43f, skin_b = 0.22f;
		const float belly_r = 0.66f, belly_g = 0.61f, belly_b = 0.39f;
		if (!add_box(&vc, &ic, tx, ground + 1.25f, tz,
		             0.78f, 0.68f, 1.12f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx, ground + 1.88f, tz + 0.82f,
		             0.43f, 0.66f, 0.42f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx, ground + 2.30f, tz + 1.22f,
		             0.58f, 0.43f, 0.66f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx, ground + 1.99f, tz + 1.55f,
		             0.49f, 0.13f, 0.58f, belly_r, belly_g, belly_b) ||
		    !add_box(&vc, &ic, tx, ground + 1.48f, tz + 1.05f,
		             0.20f, 0.22f, 0.28f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx - 0.49f, ground + 1.48f, tz + 0.78f,
		             0.16f, 0.28f, 0.18f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx + 0.49f, ground + 1.48f, tz + 0.78f,
		             0.16f, 0.28f, 0.18f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx - 0.43f, ground + 0.52f, tz - 0.35f,
		             0.28f, 0.58f, 0.34f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx + 0.43f, ground + 0.52f, tz - 0.35f,
		             0.28f, 0.58f, 0.34f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx - 0.43f, ground + 0.12f, tz + 0.02f,
		             0.34f, 0.13f, 0.48f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx + 0.43f, ground + 0.12f, tz + 0.02f,
		             0.34f, 0.13f, 0.48f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx, ground + 1.43f, tz - 1.35f,
		             0.57f, 0.43f, 0.72f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx, ground + 1.35f, tz - 2.15f,
		             0.36f, 0.29f, 0.60f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx, ground + 1.29f, tz - 2.77f,
		             0.17f, 0.17f, 0.43f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, tx - 0.36f, ground + 2.42f, tz + 1.72f,
		             0.09f, 0.09f, 0.07f, 0.95f, 0.82f, 0.22f) ||
		    !add_box(&vc, &ic, tx + 0.36f, ground + 2.42f, tz + 1.72f,
		             0.09f, 0.09f, 0.07f, 0.95f, 0.82f, 0.22f))
			return false;
		xsdk_log_write("trex: low-poly body, head, jaw, arms, legs and tail generated");
	}

	// Árvores low-poly: tronco cúbico e duas copas em camadas.
	static const float trees[][2] = {
		{-8,-7}, {-6,-2}, {-9,3}, {-5,7}, {-2,-8}, {1,-7},
		{3,-4}, {7,-7}, {9,-2}, {8,4}, {5,8}, {1,7},
		{-7,8}, {-10,0}, {10,7}, {-3,3}
	};
	for (uint32_t i = 0; i < sizeof trees / sizeof trees[0]; i++) {
		const float x = trees[i][0], z = trees[i][1];
		const float y = terrain_height(x, z);
		if (!add_box(&vc, &ic, x, y + 0.65f, z, 0.18f, 0.65f, 0.18f,
		             0.34f, 0.19f, 0.08f) ||
		    !add_pyramid(&vc, &ic, x, y + 1.0f, z, 0.95f, 1.8f,
		                 0.08f, 0.34f, 0.12f) ||
		    !add_pyramid(&vc, &ic, x, y + 2.0f, z, 0.68f, 1.45f,
		                 0.10f, 0.43f, 0.14f))
			return false;
	}

	// Pedras facetadas espalhadas pela praia e pelas encostas.
	static const float rocks[][2] = {
		{-10,-5}, {-8,5}, {-4,-10}, {-1,9}, {4,-9}, {7,1},
		{10,5}, {3,5}, {-6,1}, {0,-3}, {9,-5}, {-10,8}
	};
	for (uint32_t i = 0; i < sizeof rocks / sizeof rocks[0]; i++) {
		const float x = rocks[i][0], z = rocks[i][1];
		const float y = terrain_height(x, z) + 0.12f;
		if (!add_pyramid(&vc, &ic, x, y, z, 0.42f + (i % 3) * 0.12f,
		                 0.45f + (i % 2) * 0.22f, 0.39f, 0.40f, 0.36f))
			return false;
	}

	// Vegetação baixa: pequenos tufos verdes em posições determinísticas.
	for (uint32_t i = 0; i < 44; i++) {
		const float x = -9.5f + (float)((i * 37) % 190) / 10.0f;
		const float z = -9.0f + (float)((i * 61) % 180) / 10.0f;
		const float y = terrain_height(x, z) + 0.04f;
		if (!add_pyramid(&vc, &ic, x, y, z, 0.16f + (i % 3) * 0.04f,
		                 0.22f + (i % 4) * 0.05f, 0.16f, 0.48f, 0.12f))
			return false;
	}

	island->vertices = xsdk_gpu_alloc(VERTICES_BYTES);
	island->indices = xsdk_gpu_alloc(INDICES_BYTES);
	if (!island->vertices || !island->indices) {
		xsdk_log_write("island: GPU scene allocation failed");
		return false;
	}
	island->index_count = ic;
	write_gpu(island->vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->indices, scene_indices, ic * 2);

	// Malha independente do sobrevivente para permitir movimento sem deslocar a ilha.
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, 1.05f, 0, 0.34f, 0.55f, 0.22f, 0.42f, 0.25f, 0.12f) ||
	    !add_box(&vc, &ic, 0, 1.78f, 0.08f, 0.27f, 0.27f, 0.25f, 0.72f, 0.52f, 0.35f) ||
	    !add_box(&vc, &ic, -0.20f, 0.48f, 0, 0.14f, 0.48f, 0.16f, 0.18f, 0.20f, 0.24f) ||
	    !add_box(&vc, &ic, 0.20f, 0.48f, 0, 0.14f, 0.48f, 0.16f, 0.18f, 0.20f, 0.24f) ||
	    !add_box(&vc, &ic, -0.43f, 1.08f, 0.02f, 0.12f, 0.42f, 0.14f, 0.62f, 0.43f, 0.28f) ||
	    !add_box(&vc, &ic, 0.43f, 1.08f, 0.02f, 0.12f, 0.42f, 0.14f, 0.62f, 0.43f, 0.28f))
		return false;
	island->player_vertices = xsdk_gpu_alloc(512 * STRIDE_BYTES);
	island->player_indices = xsdk_gpu_alloc(512 * 2);
	if (!island->player_vertices || !island->player_indices) {
		xsdk_log_write("survivor: GPU allocation failed");
		return false;
	}
	island->player_index_count = ic;
	write_gpu(island->player_vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->player_indices, scene_indices, ic * 2);
	xsdk_log_write("survivor: player mesh generated: %u vertices", (unsigned)vc);
	xsdk_log_write("island: scene generated: %u vertices, %u indices",
		(unsigned)(GRID_VERTICES + vc), (unsigned)island->index_count);
	return true;
}

static bool make_texture(Island *island)
{
	const NTSTATUS status = xsdk_texture_create(
		&island->texture, XSDK_FORMAT_A8R8G8B8, TEXTURE_SIZE, TEXTURE_SIZE, 1, true);
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("island: texture creation failed: 0x%08X", (unsigned)status);
		return false;
	}
	static uint32_t texels[TEXTURE_SIZE][TEXTURE_SIZE];
	for (uint32_t y = 0; y < TEXTURE_SIZE; y++)
		for (uint32_t x = 0; x < TEXTURE_SIZE; x++)
			texels[y][x] = (x / CHECK_TEXELS + y / CHECK_TEXELS) % 2 ? 0xFFE8E8E8 : 0xFFFFFFFF;
	xsdk_texture_upload(&island->texture, 0, texels, sizeof texels[0]);
	xsdk_gpu_invalidate(island->texture.address, island->texture.size_bytes);
	const XsdkSampler sampler = {
		.mag_filter = XSDK_FILTER_LINEAR, .min_filter = XSDK_FILTER_LINEAR,
		.mip_filter = XSDK_FILTER_POINT, .address_u = XSDK_ADDRESS_WRAP,
		.address_v = XSDK_ADDRESS_WRAP
	};
	xsdk_texture_sampler_state(&island->sampler, &sampler);
	return true;
}

static bool make_island(Island *island)
{
	NTSTATUS status = xsdk_shader_load(&island->vertex, cube_vert.container, cube_vert.container_bytes);
	if (NT_SUCCESS(status))
		status = xsdk_shader_load(&island->pixel, cube_frag.container, cube_frag.container_bytes);
	if (NT_SUCCESS(status))
		status = xsdk_shader_set_vertex_layout(
			&island->vertex, layout, sizeof layout / sizeof layout[0], (const uint32_t[]){ STRIDE_BYTES });
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("island: shader loading failed: 0x%08X", (unsigned)status);
		return false;
	}
	const XsdkDepthStencil depth = {
		.depth_test = true, .depth_write = true, .depth_compare = XSDK_COMPARE_LESS_EQUAL,
	};
	xsdk_gpu_depth_stencil_state(&island->depth, &depth);
	return make_mesh(island) && make_texture(island);
}

static Matrix multiply(const Matrix *a, const Matrix *b)
{
	Matrix product;
	for (uint32_t column = 0; column < 4; column++)
		for (uint32_t row = 0; row < 4; row++) {
			float sum = 0.0f;
			for (uint32_t k = 0; k < 4; k++)
				sum += a->m[k * 4 + row] * b->m[column * 4 + k];
			product.m[column * 4 + row] = sum;
		}
	return product;
}

static Matrix translation(float x, float y, float z)
{
	const Matrix t = { { 1,0,0,0, 0,1,0,0, 0,0,1,0, x,y,z,1 } };
	return t;
}

static Matrix rotation_y(float angle)
{
	const float c = cosf(angle), s = sinf(angle);
	const Matrix r = { { c,0,-s,0, 0,1,0,0, s,0,c,0, 0,0,0,1 } };
	return r;
}

static Matrix island_matrix(float yaw, float pitch, float player_x, float player_y, float player_z, float aspect)
{
	const float f = 1.0f / tanf(FIELD_OF_VIEW / 2.0f);
	const float fz = FAR / (NEAR - FAR);
	const Matrix perspective = { { f / aspect, 0, 0, 0, 0, f, 0, 0, 0, 0, fz, -1, 0, 0, NEAR * fz, 0 } };
	const Matrix away = { { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1.15f, -CAMERA_DISTANCE, 1 } };
	const float cp = cosf(pitch), sp = sinf(pitch);
	const Matrix turn_x = { { 1, 0, 0, 0, 0, cp, sp, 0, 0, -sp, cp, 0, 0, 0, 0, 1 } };
	const float cy = cosf(yaw), sy = sinf(yaw);
	const Matrix turn_y = { { cy, 0, -sy, 0, 0, 1, 0, 0, sy, 0, cy, 0, 0, 0, 0, 1 } };
	const Matrix turned = multiply(&turn_x, &turn_y);
	const Matrix player_translation = translation(-player_x, -player_y, -player_z);
	const Matrix camera_rotation = multiply(&turned, &player_translation);
	const Matrix placed = multiply(&away, &camera_rotation);
	return multiply(&perspective, &placed);
}

static float stick(int16_t value)
{
	const float normalized = value / 32768.0f;
	const float magnitude = fabsf(normalized);
	if (magnitude <= STICK_DEAD_ZONE / 32768.0f)
		return 0.0f;
	const float scaled = (magnitude - STICK_DEAD_ZONE / 32768.0f) /
		(1.0f - STICK_DEAD_ZONE / 32768.0f);
	return copysignf(scaled, normalized);
}

static void read_left_stick(const INPUT_STATE *input, float *x, float *y)
{
	*x = stick(input->gamepad.thumb_lx);
	*y = stick(input->gamepad.thumb_ly);

	// Limita a diagonal a 1.0 sem eliminar a intensidade escolhida no analógico.
	const float length = sqrtf((*x) * (*x) + (*y) * (*y));
	if (length > 1.0f) {
		*x /= length;
		*y /= length;
	}
}

static void normalize_move_vector(float *x, float *y)
{
	const float length = sqrtf((*x) * (*x) + (*y) * (*y));
	if (length > 1.0f) {
		*x /= length;
		*y /= length;
	}
}

static float smooth_angle(float current, float target, float amount)
{
	const float two_pi = 6.28318530718f;
	float delta = fmodf(target - current + 3.14159265359f, two_pi);
	if (delta < 0.0f)
		delta += two_pi;
	delta -= 3.14159265359f;
	return current + delta * amount;
}

static void draw(const Island *island, const Matrix *matrix, const Matrix *player_matrix, uint32_t address, uint32_t width, uint32_t height)
{
	xsdk_gpu_set_target(width, height);
	xsdk_gpu_set_depth_stencil(&island->depth);
	xsdk_gpu_set_shaders(&island->vertex, &island->pixel);
	xsdk_built_shader_set_literals(&cube_vert);
	xsdk_built_shader_set_literals(&cube_frag);
	xsdk_gpu_set_vertex_constants(CUBE_VERT_PUSH, matrix->m, CUBE_VERT_PUSH_REGISTERS);
	xsdk_gpu_set_texture(CUBE_FRAG_SAMPLER_0_0, &island->texture, &island->sampler);
	xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->vertices), VERTICES_BYTES);
	xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->indices), island->index_count, false);
	xsdk_gpu_set_vertex_constants(CUBE_VERT_PUSH, player_matrix->m, CUBE_VERT_PUSH_REGISTERS);
	xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->player_vertices), 512 * STRIDE_BYTES);
	xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->player_indices), island->player_index_count, false);
	xsdk_gpu_resolve(address, width, height, CLEAR_ARGB);
}

static void run(const Island *island, uint32_t width, uint32_t height)
{
	float camera_yaw = 0.0f;
	float camera_pitch = 0.48f;
	float target_camera_yaw = camera_yaw;
	float target_camera_pitch = camera_pitch;
	float player_x = -4.5f, player_z = -4.5f;
	float player_heading = 0.0f;
	for (;;) {
		INPUT_STATE input = { 0 };
		if (XamInputGetState(0, 0, &input) == ERROR_SUCCESS &&
			(input.gamepad.buttons & INPUT_GAMEPAD_BACK))
			break;

		// Analógico direito controla a câmera; esquerdo movimenta o sobrevivente com velocidade analógica gradual.
		target_camera_yaw += TURN_PER_FRAME * stick(input.gamepad.thumb_rx);
		target_camera_pitch -= TURN_PER_FRAME * stick(input.gamepad.thumb_ry);
		if (target_camera_pitch < 0.20f) target_camera_pitch = 0.20f;
		if (target_camera_pitch > 0.95f) target_camera_pitch = 0.95f;

		// Suaviza a perseguição da câmera e evita saltos ao cruzar +/- PI.
		camera_yaw = smooth_angle(camera_yaw, target_camera_yaw, CAMERA_SMOOTHING);
		camera_pitch += (target_camera_pitch - camera_pitch) * CAMERA_SMOOTHING;

		float move_x, move_z;
		read_left_stick(&input, &move_x, &move_z);
		const float move_length = sqrtf(move_x * move_x + move_z * move_z);
		if (move_length > 0.001f) {
			// Mantém a direção relativa à câmera e respeita a pressão do analógico.
			// Converte o vetor da câmera para o mundo usando a rotação inversa.
			// Assim, avançar continua seguindo a direção para a qual a câmera olha.
			const float world_x = move_x * cosf(camera_yaw) - move_z * sinf(camera_yaw);
			const float world_z = move_x * sinf(camera_yaw) + move_z * cosf(camera_yaw);
			player_x += world_x * PLAYER_SPEED;
			player_z += world_z * PLAYER_SPEED;
			player_heading = atan2f(world_x, world_z);
		}
		if (player_x < -10.0f) player_x = -10.0f;
		if (player_x > 10.0f) player_x = 10.0f;
		if (player_z < -10.0f) player_z = -10.0f;
		if (player_z > 10.0f) player_z = 10.0f;

		const float ground = terrain_height(player_x, player_z);
		const Matrix view = island_matrix(camera_yaw, camera_pitch, player_x, ground, player_z,
			(float)width / (float)height);
		const Matrix player_translation = translation(player_x, ground, player_z);
		const Matrix player_rotation = rotation_y(player_heading);
		const Matrix player_world = multiply(&player_translation, &player_rotation);
		const Matrix player_matrix = multiply(&view, &player_world);

		uint32_t address;
		const NTSTATUS status = xsdk_present_begin(&address, BEGIN_TIMEOUT_MS);
		if (!NT_SUCCESS(status)) {
			xsdk_log_write("island: present begin failed: 0x%08X", (unsigned)status);
			return;
		}
		draw(island, &view, &player_matrix, address, width, height);
		xsdk_present_end();
	}
}

int main(void)
{
	xsdk_log_write("ARK-360: third-person survival prototype; left stick moves, right stick camera, Back exits");
	const NTSTATUS splash = xsdk_splash_show(SPLASH_MS);
	if (!NT_SUCCESS(splash))
		xsdk_log_write("island: splash failed: 0x%08X", (unsigned)splash);
	NTSTATUS status = xsdk_gpu_open();
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("island: GPU open failed: 0x%08X", (unsigned)status);
		return 1;
	}
	static Island island;
	if (!make_island(&island))
		return 1;
	uint32_t width = 0, height = 0;
	status = xsdk_present_open(XSDK_DISPLAY_720P, BUFFERS, SWAP_INTERVAL, &width, &height);
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("island: present open failed: 0x%08X", (unsigned)status);
		return 1;
	}
	run(&island, width, height);
	xsdk_present_close();
	xsdk_texture_free(&island.texture);
	xsdk_gpu_free(island.player_indices);
	xsdk_gpu_free(island.player_vertices);
	xsdk_gpu_free(island.indices);
	xsdk_gpu_free(island.vertices);
	xsdk_shader_free(&island.pixel);
	xsdk_shader_free(&island.vertex);
	status = xsdk_gpu_close();
	if (!NT_SUCCESS(status))
		xsdk_log_write("island: GPU close failed: 0x%08X", (unsigned)status);
	log_checks();
	return 0;
}

static uint32_t passed_count;
static uint32_t failed_count;

static void check(const char *name, bool passed)
{
	xsdk_log_write("%s: %s", passed ? "PASS" : "FAIL", name);
	passed_count += passed;
	failed_count += !passed;
}

static void log_checks(void)
{
	float diagonal_x = 1.0f, diagonal_y = 1.0f;
	normalize_move_vector(&diagonal_x, &diagonal_y);
	check("input: dead-zone center returns zero", stick(0) == 0.0f);
	check("input: full positive stick reaches full scale", stick(32767) > 0.99f);
	check("input: full negative stick reaches full scale", stick(-32768) < -0.99f);
	check("input: diagonal movement is capped at unit length",
		sqrtf(diagonal_x * diagonal_x + diagonal_y * diagonal_y) <= 1.0001f);
	check("camera: smoothing factor is between zero and one",
		CAMERA_SMOOTHING > 0.0f && CAMERA_SMOOTHING < 1.0f);
	check("island: generated terrain grid fits 16-bit indices", GRID_VERTICES < 65536);
	check("island: terrain has non-empty triangle geometry", GRID_INDICES > 0);
	check("island: scene buffers fit 16-bit indices", SCENE_MAX_VERTICES < 65536);
	xsdk_log_write("checks: %u passed, %u failed", (unsigned)passed_count, (unsigned)failed_count);
}
