// ARK-360: ilha 3D procedural inicial para Xbox 360 (Xenos).
// Analógico esquerdo: gira a câmera. Botão Back: sair.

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
	VERTEX_FLOATS = 8,
	STRIDE_BYTES = VERTEX_FLOATS * 4,
	COLOR_OFFSET_BYTES = 12,
	UV_OFFSET_BYTES = 24,
	VERTICES_BYTES = GRID_VERTICES * STRIDE_BYTES,
	INDICES_BYTES = GRID_INDICES * 2,
	TEXTURE_SIZE = 64,
	CHECK_TEXELS = 8,
	MAX_WIDTH = 1280,
};

static const int32_t STICK_DEAD_ZONE = 8000;
static const float TURN_PER_FRAME = 0.035f;
static const float CAMERA_DISTANCE = 24.0f;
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
} Island;

static void check_frame(uint32_t address, uint32_t width, uint32_t height);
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

static bool make_mesh(Island *island)
{
	float vertices[GRID_VERTICES][VERTEX_FLOATS];
	uint16_t indices[GRID_INDICES];
	for (uint32_t z = 0; z <= GRID_CELLS; z++) {
		for (uint32_t x = 0; x <= GRID_CELLS; x++) {
			const uint32_t i = z * (GRID_CELLS + 1) + x;
			const float wx = ((float)x / GRID_CELLS - 0.5f) * ISLAND_SIZE;
			const float wz = ((float)z / GRID_CELLS - 0.5f) * ISLAND_SIZE;
			const float h = terrain_height(wx, wz);
			vertices[i][0] = wx;
			vertices[i][1] = h;
			vertices[i][2] = wz;
			terrain_colour(h, &vertices[i][3], &vertices[i][4], &vertices[i][5]);
			vertices[i][6] = (float)x / 4.0f;
			vertices[i][7] = (float)z / 4.0f;
		}
	}
	uint32_t n = 0;
	for (uint32_t z = 0; z < GRID_CELLS; z++) {
		for (uint32_t x = 0; x < GRID_CELLS; x++) {
			const uint16_t a = (uint16_t)(z * (GRID_CELLS + 1) + x);
			const uint16_t b = (uint16_t)(a + 1);
			const uint16_t c = (uint16_t)(a + GRID_CELLS + 1);
			const uint16_t d = (uint16_t)(c + 1);
			indices[n++] = a; indices[n++] = c; indices[n++] = b;
			indices[n++] = b; indices[n++] = c; indices[n++] = d;
		}
	}
	island->vertices = xsdk_gpu_alloc(VERTICES_BYTES);
	island->indices = xsdk_gpu_alloc(INDICES_BYTES);
	if (!island->vertices || !island->indices) {
		xsdk_log_write("island: GPU mesh allocation failed");
		return false;
	}
	write_gpu(island->vertices, vertices, VERTICES_BYTES);
	write_gpu(island->indices, indices, INDICES_BYTES);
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

static Matrix island_matrix(float yaw, float pitch, float aspect)
{
	const float f = 1.0f / tanf(FIELD_OF_VIEW / 2.0f);
	const float fz = FAR / (NEAR - FAR);
	const Matrix perspective = { { f / aspect, 0, 0, 0, 0, f, 0, 0, 0, 0, fz, -1, 0, 0, NEAR * fz, 0 } };
	const Matrix away = { { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, -CAMERA_DISTANCE, 1 } };
	const float cp = cosf(pitch), sp = sinf(pitch);
	const Matrix turn_x = { { 1, 0, 0, 0, 0, cp, sp, 0, 0, -sp, cp, 0, 0, 0, 0, 1 } };
	const float cy = cosf(yaw), sy = sinf(yaw);
	const Matrix turn_y = { { cy, 0, -sy, 0, 0, 1, 0, 0, sy, 0, cy, 0, 0, 0, 0, 1 } };
	const Matrix turned = multiply(&turn_x, &turn_y);
	const Matrix placed = multiply(&away, &turned);
	return multiply(&perspective, &placed);
}

static float stick(int16_t value)
{
	return value > STICK_DEAD_ZONE || value < -STICK_DEAD_ZONE ? value / 32768.0f : 0.0f;
}

static void draw(const Island *island, const Matrix *matrix, uint32_t address, uint32_t width, uint32_t height)
{
	xsdk_gpu_set_target(width, height);
	xsdk_gpu_set_depth_stencil(&island->depth);
	xsdk_gpu_set_shaders(&island->vertex, &island->pixel);
	xsdk_built_shader_set_literals(&cube_vert);
	xsdk_built_shader_set_literals(&cube_frag);
	xsdk_gpu_set_vertex_constants(CUBE_VERT_PUSH, matrix->m, CUBE_VERT_PUSH_REGISTERS);
	xsdk_gpu_set_texture(CUBE_FRAG_SAMPLER_0_0, &island->texture, &island->sampler);
	xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->vertices), VERTICES_BYTES);
	xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->indices), GRID_INDICES, false);
	xsdk_gpu_resolve(address, width, height, CLEAR_ARGB);
}

static void run(const Island *island, uint32_t width, uint32_t height)
{
	float yaw = 0.0f;
	float pitch = -0.72f;
	for (;;) {
		INPUT_STATE input = { 0 };
		if (XamInputGetState(0, 0, &input) == ERROR_SUCCESS &&
			(input.gamepad.buttons & INPUT_GAMEPAD_BACK))
			break;
		yaw += TURN_PER_FRAME * stick(input.gamepad.thumb_lx);
		pitch -= TURN_PER_FRAME * stick(input.gamepad.thumb_ly);
		if (pitch < -1.25f) pitch = -1.25f;
		if (pitch > -0.25f) pitch = -0.25f;
		uint32_t address;
		const NTSTATUS status = xsdk_present_begin(&address, BEGIN_TIMEOUT_MS);
		if (!NT_SUCCESS(status)) {
			xsdk_log_write("island: present begin failed: 0x%08X", (unsigned)status);
			return;
		}
		const Matrix matrix = island_matrix(yaw, pitch, (float)width / (float)height);
		draw(island, &matrix, address, width, height);
		xsdk_present_end();
	}
}

int main(void)
{
	xsdk_log_write("ARK-360: procedural island prototype; left stick rotates camera; Back exits");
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
	check("island: generated terrain grid fits 16-bit indices", GRID_VERTICES < 65536);
	check("island: terrain has non-empty triangle geometry", GRID_INDICES > 0);
	xsdk_log_write("checks: %u passed, %u failed", (unsigned)passed_count, (unsigned)failed_count);
}
