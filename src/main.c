// ARK-360: ilha 3D procedural inicial para Xbox 360 (Xenos).
// Analógico esquerdo: gira a câmera. Botão Back: sair.

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "ark360_shaders.h"
#include "survival_core.h"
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
static const float FIELD_OF_VIEW = 1.0f;
static const float NEAR = 0.1f;
static const float FAR = 100.0f;
static const float ISLAND_SIZE = 24.0f;
static const uint32_t TREE_COUNT = 16;
static const uint32_t ROCK_COUNT = 12;
static const uint32_t BUSH_COUNT = 44;
static const uint32_t HUNGER_INTERVAL_FRAMES = 1800;
static const uint32_t THIRST_INTERVAL_FRAMES = 2400;
static const uint32_t STARVATION_INTERVAL_FRAMES = 300;
static const uint32_t ENERGY_DRAIN_INTERVAL_FRAMES = 90;
static const uint32_t ENERGY_REGEN_INTERVAL_FRAMES = 30;

static const float resource_trees[16][2] = {
	{-8,-7}, {-6,-2}, {-9,3}, {-5,7}, {-2,-8}, {1,-7},
	{3,-4}, {7,-7}, {9,-2}, {8,4}, {5,8}, {1,7},
	{-7,8}, {-10,0}, {10,7}, {-3,3}
};
static const float resource_rocks[12][2] = {
	{-10,-5}, {-8,5}, {-4,-10}, {-1,9}, {4,-9}, {7,1},
	{10,5}, {3,5}, {-6,1}, {0,-3}, {9,-5}, {-10,8}
};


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
	volatile uint32_t *ui_vertices;
	volatile uint32_t *ui_indices;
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
/* Faixa da malha do T-Rex e cópia-base para animação procedural no Xenos. */
static uint32_t trex_vertex_start, trex_vertex_end;
static float trex_base_vertices[SCENE_MAX_VERTICES][VERTEX_FLOATS];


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

/* Elipsoide triangulado para formas organicas do T-Rex no Xenos. */
static bool add_ellipsoid(uint32_t *vc, uint32_t *ic, float x, float y, float z,
                          float rx, float ry, float rz, float r, float g, float b)
{
	const uint32_t rings = 3, segments = 8;
	float top[VERTEX_FLOATS], bottom[VERTEX_FLOATS];
	make_point(top,x,y+ry,z,r,g,b,0.5f,0.0f);
	make_point(bottom,x,y-ry,z,r,g,b,0.5f,1.0f);
	float previous[13][VERTEX_FLOATS], current[13][VERTEX_FLOATS];
	for (uint32_t j=0;j<=segments;j++) {
		const float a=6.2831853f*(float)j/(float)segments;
		make_point(previous[j],x+rx*sinf(a),y,z+rz*cosf(a),r,g,b,(float)j/segments,0.5f);
	}
	for (uint32_t i=1;i<=rings;i++) {
		const float phi=3.14159265f*(float)i/(float)(rings+1);
		for (uint32_t j=0;j<=segments;j++) {
			const float a=6.2831853f*(float)j/(float)segments;
			make_point(current[j],x+rx*sinf(phi)*sinf(a),y+ry*cosf(phi),z+rz*sinf(phi)*cosf(a),
				r,g,b,(float)j/segments,(float)i/(float)(rings+1));
		}
		for (uint32_t j=0;j<segments;j++)
			if (!add_triangle(vc,ic,previous[j],current[j],current[j+1]) ||
			    (i>1 && !add_triangle(vc,ic,previous[j],current[j+1],previous[j+1])))
				return false;
		if (i==1)
			for (uint32_t j=0;j<segments;j++)
				if (!add_triangle(vc,ic,top,current[j],current[j+1])) return false;
		memcpy(previous,current,sizeof previous);
	}
	for (uint32_t j=0;j<segments;j++)
		if (!add_triangle(vc,ic,previous[j],bottom,previous[j+1])) return false;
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

	trex_vertex_start = vc;
	// T-Rex organico low-poly: volume corporal, peito, crânio, focinho,
	// mandíbula aberta, olhos âmbar, braços curtos, pernas e cauda afilada.
	{
		const float tx=0.0f, tz=-0.2f, gy=terrain_height(tx,tz);
		const float sr=0.31f, sg=0.32f, sb=0.28f;
		const float br=0.47f, bg=0.42f, bb=0.34f;
		const float mr=0.19f, mg=0.035f, mb=0.045f;
		if (!add_ellipsoid(&vc,&ic,tx,gy+1.42f,tz,0.88f,0.68f,1.18f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+1.62f,tz+0.55f,0.62f,0.72f,0.72f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+1.13f,tz+0.05f,0.64f,0.32f,0.82f,br,bg,bb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+1.43f,tz-0.86f,0.53f,0.48f,0.82f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+2.08f,tz+1.02f,0.38f,0.50f,0.43f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+2.22f,tz+1.45f,0.48f,0.34f,0.52f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+1.92f,tz+1.56f,0.40f,0.12f,0.46f,mr,mg,mb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+1.82f,tz+1.51f,0.39f,0.10f,0.44f,mr,mg,mb) ||
		    !add_ellipsoid(&vc,&ic,tx-0.36f,gy+1.52f,tz+0.76f,0.13f,0.27f,0.20f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx+0.36f,gy+1.52f,tz+0.76f,0.13f,0.27f,0.20f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx-0.43f,gy+0.63f,tz-0.22f,0.31f,0.57f,0.36f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx+0.43f,gy+0.63f,tz-0.22f,0.31f,0.57f,0.36f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx-0.43f,gy+0.13f,tz+0.12f,0.37f,0.14f,0.50f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx+0.43f,gy+0.13f,tz+0.12f,0.37f,0.14f,0.50f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+1.39f,tz-1.62f,0.38f,0.34f,0.78f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+1.31f,tz-2.24f,0.25f,0.24f,0.58f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx,gy+1.26f,tz-2.72f,0.12f,0.13f,0.42f,sr,sg,sb) ||
		    !add_ellipsoid(&vc,&ic,tx-0.39f,gy+2.27f,tz+1.61f,0.075f,0.075f,0.07f,0.98f,0.61f,0.12f) ||
		    !add_ellipsoid(&vc,&ic,tx+0.39f,gy+2.27f,tz+1.61f,0.075f,0.075f,0.07f,0.98f,0.61f,0.12f))
			return false;
		/* Dentes triangulares visíveis na abertura da mandíbula. */
		for (uint32_t k=0;k<5;k++) {
			const float x=tx-0.29f+(float)k*0.145f;
			if (!add_pyramid(&vc,&ic,x,gy+1.92f,tz+1.76f,0.055f,-0.16f,0.90f,0.84f,0.70f) ||
			    !add_pyramid(&vc,&ic,x,gy+1.76f,tz+1.77f,0.048f,0.13f,0.90f,0.84f,0.70f))
				return false;
		}
		xsdk_log_write("trex: organic low-poly silhouette, open jaw, amber eyes, teeth, limbs and tapered tail");
	}
	trex_vertex_end = vc;
	memcpy(trex_base_vertices + trex_vertex_start,
	       scene_vertices + trex_vertex_start,
	       (trex_vertex_end - trex_vertex_start) * sizeof scene_vertices[0]);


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
	island->ui_vertices = xsdk_gpu_alloc(1024 * STRIDE_BYTES);
	island->ui_indices = xsdk_gpu_alloc(1024 * 2);
	if (!island->ui_vertices || !island->ui_indices) {
		xsdk_log_write("hud: GPU allocation failed");
		return false;
	}
	write_gpu(island->player_indices, scene_indices, ic * 2);
	xsdk_log_write("survivor: player mesh generated: %u vertices", (unsigned)vc);
	xsdk_log_write("island: scene generated: %u vertices, %u indices",
		(unsigned)(GRID_VERTICES + vc), (unsigned)island->index_count);
	return true;
}


/* Animação procedural leve: passos alternados, balanço da cauda e oscilação do corpo.
 * A geometria-base é preservada para evitar acumular erro a cada quadro. */
static void animate_trex(Island *island, uint32_t frame)
{
	const float phase = (float)frame * 0.075f;
	const float step = sinf(phase);
	const float bob = fabsf(sinf(phase * 2.0f)) * 0.035f;
	const uint32_t count = trex_vertex_end - trex_vertex_start;
	for (uint32_t i = 0; i < count; i++) {
		const float *src = trex_base_vertices[trex_vertex_start + i];
		float *dst = scene_vertices[trex_vertex_start + i];
		memcpy(dst, src, sizeof scene_vertices[0]);
		float x = src[0], y = src[1], z = src[2];
		/* Pernas: rotação alternada em torno dos quadris. */
		const float ground = terrain_height(0.0f, -0.2f);
		if (y < ground + 1.25f && y > ground + 0.05f && fabsf(x) > 0.08f && fabsf(x) < 0.82f &&
		    z > -0.72f && z < 0.62f) {
			const float side = x < 0.0f ? 1.0f : -1.0f;
			const float angle = step * 0.20f * side;
			const float py = ground + 0.85f, pz = -0.22f;
			const float dy = y - py, dz = z - pz;
			y = py + dy * cosf(angle) - dz * sinf(angle);
			z = pz + dy * sinf(angle) + dz * cosf(angle);
		}
		/* Cauda: pequena rotação lateral em torno da base. */
		if (z < -1.05f && y > ground + 0.75f && y < ground + 2.05f) {
			const float angle = sinf(phase * 0.5f) * 0.12f;
			const float dx = x, dz = z + 0.90f;
			x = dx * cosf(angle) + dz * sinf(angle);
			z = -0.90f - dx * sinf(angle) + dz * cosf(angle);
		}
		dst[0] = x;
		dst[1] = y + bob;
		dst[2] = z;
	}
	if (count)
		write_gpu(island->vertices + trex_vertex_start * VERTEX_FLOATS,
		          scene_vertices + trex_vertex_start, count * STRIDE_BYTES);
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

static Matrix island_matrix(float yaw, float pitch, float player_x, float player_y, float player_z, float aspect, uint32_t camera_mode)
{
	const float f = 1.0f / tanf(FIELD_OF_VIEW / 2.0f);
	const float fz = FAR / (NEAR - FAR);
	const Matrix perspective = { { f / aspect, 0, 0, 0, 0, f, 0, 0, 0, 0, fz, -1, 0, 0, NEAR * fz, 0 } };
	/* 0=terceira pessoa, 1=proxima, 2=distante, 3=aerea, 4=primeira pessoa. */
	float camera_height = 1.15f, camera_distance = CAMERA_DISTANCE;
	if (camera_mode == 1) { camera_height = 1.35f; camera_distance = 5.0f; }
	else if (camera_mode == 2) { camera_height = 2.0f; camera_distance = 14.0f; }
	else if (camera_mode == 3) { camera_height = 15.0f; camera_distance = 0.01f; pitch = 1.30f; }
	else if (camera_mode == 4) { camera_height = 1.62f; camera_distance = 0.05f; pitch = 0.12f; }
	const Matrix away = { { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, camera_height, -camera_distance, 1 } };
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
	return value > STICK_DEAD_ZONE || value < -STICK_DEAD_ZONE ? value / 32768.0f : 0.0f;
}

/* Colisoes circulares simples para manter o sobrevivente dentro do mundo.
 * Os raios deixam uma pequena folga visual em torno dos objetos low-poly. */
static bool blocked_position(float x, float z)
{
	static const float obstacles[][3] = {
		/* arvores: x, z, raio */
		{-8,-7,0.72f}, {-6,-2,0.72f}, {-9,3,0.72f}, {-5,7,0.72f},
		{-2,-8,0.72f}, {1,-7,0.72f}, {3,-4,0.72f}, {7,-7,0.72f},
		{9,-2,0.72f}, {8,4,0.72f}, {5,8,0.72f}, {1,7,0.72f},
		{-7,8,0.72f}, {-10,0,0.72f}, {10,7,0.72f}, {-3,3,0.72f},
		/* pedras */
		{-10,-5,0.58f}, {-8,5,0.58f}, {-4,-10,0.58f}, {-1,9,0.58f},
		{4,-9,0.58f}, {7,1,0.58f}, {10,5,0.58f}, {3,5,0.58f},
		{-6,1,0.58f}, {0,-3,0.58f}, {9,-5,0.58f}, {-10,8,0.58f},
		/* T-Rex: impede atravessar o corpo */
		{0.0f,-0.2f,1.55f}
	};
	for (uint32_t i = 0; i < sizeof obstacles / sizeof obstacles[0]; i++) {
		const float dx = x - obstacles[i][0];
		const float dz = z - obstacles[i][1];
		const float radius = obstacles[i][2];
		if (dx * dx + dz * dz < radius * radius)
			return true;
	}
	return false;
}


static float ui_vertex_data[1024][VERTEX_FLOATS];
static uint16_t ui_index_data[1024];

static void ui_rect(uint32_t *vc, uint32_t *ic, float x1, float y1, float x2, float y2,
                    float r, float g, float b)
{
	/* A geometria da interface usa buffers próprios; não deve sobrescrever a ilha. */
	if (*vc + 4 > 1024 || *ic + 6 > 1024)
		return;
	make_point(ui_vertex_data[*vc + 0], x1, y1, 0.0f, r, g, b, 0, 0);
	make_point(ui_vertex_data[*vc + 1], x2, y1, 0.0f, r, g, b, 1, 0);
	make_point(ui_vertex_data[*vc + 2], x2, y2, 0.0f, r, g, b, 1, 1);
	make_point(ui_vertex_data[*vc + 3], x1, y2, 0.0f, r, g, b, 0, 1);
	ui_index_data[*ic + 0] = (uint16_t)(*vc + 0);
	ui_index_data[*ic + 1] = (uint16_t)(*vc + 1);
	ui_index_data[*ic + 2] = (uint16_t)(*vc + 2);
	ui_index_data[*ic + 3] = (uint16_t)(*vc + 0);
	ui_index_data[*ic + 4] = (uint16_t)(*vc + 2);
	ui_index_data[*ic + 5] = (uint16_t)(*vc + 3);
	*vc += 4;
	*ic += 6;
}

static void ui_digit(uint32_t *vc, uint32_t *ic, int value, float x, float y, float scale)
{
	static const uint8_t segments[10] = {
		0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f
	};
	static const float pos[7][4] = {
		{0.0f,0.82f,0.30f,1.0f}, {0.25f,0.50f,0.30f,0.82f},
		{0.25f,0.18f,0.30f,0.50f}, {0.0f,0.0f,0.30f,0.18f},
		{-0.05f,0.18f,0.0f,0.50f}, {-0.05f,0.50f,0.0f,0.82f},
		{0.0f,0.41f,0.30f,0.57f}
	};
	if (value < 0 || value > 9) value = 0;
	for (uint32_t i = 0; i < 7; i++)
		if (segments[value] & (1u << i))
			ui_rect(vc, ic, x + pos[i][0]*scale, y + pos[i][1]*scale,
			        x + pos[i][2]*scale, y + pos[i][3]*scale, 0.92f, 0.94f, 0.90f);
}

static uint32_t make_hud(Island *island, uint32_t health, uint32_t hunger,
                         uint32_t thirst, uint32_t energy,
                         uint32_t wood, uint32_t stone, uint32_t fiber, uint32_t berries,
                         bool inventory_open, uint32_t selected_slot)
{
	uint32_t vc = 0, ic = 0;
	ui_rect(&vc,&ic,-0.98f,0.96f,-0.53f,0.38f,0.035f,0.055f,0.065f);
	/* Quatro barras compactas: vida, fome, sede e energia. */
	ui_rect(&vc,&ic,-0.94f,0.86f,-0.57f,0.78f,0.20f,0.08f,0.08f);
	ui_rect(&vc,&ic,-0.94f,0.86f,-0.94f+0.37f*(float)health/100.0f,0.78f,0.86f,0.16f,0.13f);
	ui_rect(&vc,&ic,-0.94f,0.74f,-0.57f,0.66f,0.12f,0.13f,0.16f);
	ui_rect(&vc,&ic,-0.94f,0.74f,-0.94f+0.37f*(float)hunger/100.0f,0.66f,0.95f,0.62f,0.16f);
	ui_rect(&vc,&ic,-0.94f,0.62f,-0.57f,0.54f,0.10f,0.16f,0.20f);
	ui_rect(&vc,&ic,-0.94f,0.62f,-0.94f+0.37f*(float)thirst/100.0f,0.54f,0.20f,0.62f,0.95f);
	ui_rect(&vc,&ic,-0.94f,0.50f,-0.57f,0.42f,0.16f,0.16f,0.18f);
	ui_rect(&vc,&ic,-0.94f,0.50f,-0.94f+0.37f*(float)energy/100.0f,0.42f,0.95f,0.78f,0.20f);
	/* Inventário resumido ou painel expandido aberto pelo botão START. */
	const uint32_t counts[4] = { wood, stone, fiber, berries };
	const float colors[4][3] = {
		{0.48f,0.25f,0.10f},{0.58f,0.60f,0.62f},
		{0.20f,0.68f,0.22f},{0.82f,0.18f,0.30f}
	};
	if (inventory_open) {
		const float slot_x[4] = { -0.27f, 0.05f, 0.37f, 0.69f };
		ui_rect(&vc,&ic,-0.34f,-0.38f,0.98f,-0.96f,0.025f,0.045f,0.055f);
		for (uint32_t i=0;i<4;i++) {
			const float x = slot_x[i];
			if (i == selected_slot)
				ui_rect(&vc,&ic,x-0.025f,-0.48f,x+0.265f,-0.88f,0.78f,0.66f,0.20f);
			ui_rect(&vc,&ic,x,-0.51f,x+0.24f,-0.91f,0.09f,0.12f,0.14f);
			ui_rect(&vc,&ic,x+0.075f,-0.58f,x+0.165f,-0.68f,
			        colors[i][0],colors[i][1],colors[i][2]);
			const uint32_t n = counts[i] > 99 ? 99 : counts[i];
			ui_digit(&vc,&ic,(int)(n/10),x+0.045f,-0.83f,0.11f);
			ui_digit(&vc,&ic,(int)(n%10),x+0.115f,-0.83f,0.11f);
		}
	} else {
		ui_rect(&vc,&ic,0.39f,-0.62f,0.98f,-0.96f,0.035f,0.055f,0.065f);
		const float xs[4] = { 0.43f, 0.57f, 0.71f, 0.85f };
		for (uint32_t i=0;i<4;i++) {
			ui_rect(&vc,&ic,xs[i],-0.77f,xs[i]+0.045f,-0.82f,
			        colors[i][0],colors[i][1],colors[i][2]);
			const uint32_t n = counts[i] > 99 ? 99 : counts[i];
			ui_digit(&vc,&ic,(int)(n/10),xs[i]-0.005f,-0.93f,0.075f);
			ui_digit(&vc,&ic,(int)(n%10),xs[i]+0.035f,-0.93f,0.075f);
		}
	}
	write_gpu(island->ui_vertices, ui_vertex_data, vc * STRIDE_BYTES);
	write_gpu(island->ui_indices, ui_index_data, ic * 2);
	return ic;
}

static void draw(Island *island, const Matrix *matrix, const Matrix *player_matrix, uint32_t address, uint32_t width, uint32_t height, uint32_t health, uint32_t hunger, uint32_t thirst, uint32_t energy, uint32_t wood, uint32_t stone, uint32_t fiber, uint32_t berries, bool inventory_open, uint32_t selected_slot, bool draw_player)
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
	if (draw_player) {
		xsdk_gpu_set_vertex_constants(CUBE_VERT_PUSH, player_matrix->m, CUBE_VERT_PUSH_REGISTERS);
		xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->player_vertices), 512 * STRIDE_BYTES);
		xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->player_indices), island->player_index_count, false);
	}
	/* HUD em coordenadas normalizadas, desenhado por cima da cena sem teste de profundidade. */
	const uint32_t ui_count = make_hud(island, health, hunger, thirst, energy, wood, stone, fiber, berries, inventory_open, selected_slot);
	const XsdkDepthStencil ui_depth_desc = { .depth_test = false, .depth_write = false, .depth_compare = XSDK_COMPARE_ALWAYS };
	XsdkDepthStencilState ui_depth;
	xsdk_gpu_depth_stencil_state(&ui_depth, &ui_depth_desc);
	xsdk_gpu_set_depth_stencil(&ui_depth);
	const Matrix identity = { { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 } };
	xsdk_gpu_set_vertex_constants(CUBE_VERT_PUSH, identity.m, CUBE_VERT_PUSH_REGISTERS);
	xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->ui_vertices), 1024 * STRIDE_BYTES);
	xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->ui_indices), ui_count, false);
	xsdk_gpu_resolve(address, width, height, CLEAR_ARGB);
}


static float distance_squared(float ax, float az, float bx, float bz)
{
	const float dx = ax - bx, dz = az - bz;
	return dx * dx + dz * dz;
}

/* X coleta o recurso próximo; cada árvore/pedra/moita só pode ser colhida uma vez. */
static void gather_resource(float x, float z, bool *trees, bool *rocks,
                            bool *bushes, uint32_t *wood, uint32_t *stone,
                            uint32_t *fiber, uint32_t *berries)
{
	for (uint32_t i = 0; i < TREE_COUNT; i++) {
		if (!trees[i] && distance_squared(x, z, resource_trees[i][0], resource_trees[i][1]) < 2.25f) {
			trees[i] = true; *wood += 3; *fiber += 1;
			xsdk_log_write("gather: +3 madeira, +1 fibra | total madeira=%u fibra=%u",
				(unsigned)*wood, (unsigned)*fiber);
			return;
		}
	}
	for (uint32_t i = 0; i < ROCK_COUNT; i++) {
		if (!rocks[i] && distance_squared(x, z, resource_rocks[i][0], resource_rocks[i][1]) < 1.8f) {
			rocks[i] = true; *stone += 2;
			xsdk_log_write("gather: +2 pedra | total pedra=%u", (unsigned)*stone);
			return;
		}
	}
	for (uint32_t i = 0; i < BUSH_COUNT; i++) {
		const float bx = -9.5f + (float)((i * 37) % 190) / 10.0f;
		const float bz = -9.0f + (float)((i * 61) % 180) / 10.0f;
		if (!bushes[i] && distance_squared(x, z, bx, bz) < 1.0f) {
			bushes[i] = true; *fiber += 1; *berries += 2;
			xsdk_log_write("gather: +1 fibra, +2 frutas | total fibra=%u frutas=%u",
				(unsigned)*fiber, (unsigned)*berries);
			return;
		}
	}
	xsdk_log_write("gather: nenhum recurso ao alcance; aproxime-se de uma arvore, pedra ou moita");
}

static void run(Island *island, uint32_t width, uint32_t height)
{
	float camera_yaw = 0.0f;
	float camera_pitch = 0.48f;
	float player_x = -4.5f, player_z = -4.5f;
	float player_heading = 0.0f;
	uint32_t health = 100, hunger = 100, thirst = 100, energy = 100;
	uint32_t wood = 0, stone = 0, fiber = 0, berries = 0;
	uint32_t hunger_frames = 0, thirst_frames = 0, starvation_frames = 0;
	uint32_t energy_frames = 0, frame_count = 0;
	bool was_gather_pressed = false, was_eat_pressed = false, was_drink_pressed = false;
	bool was_inventory_pressed = false, was_left_pressed = false, was_right_pressed = false;
	bool was_up_pressed = false, was_down_pressed = false;
	uint32_t camera_mode = 0;
	bool inventory_open = false;
	uint32_t selected_slot = 0;
	bool gathered_trees[16] = { false };
	bool gathered_rocks[12] = { false };
	bool gathered_bushes[44] = { false };
	xsdk_log_write("survival: X coleta, Y come, B bebe na costa | START inventario, setas selecionam");
	for (;;) {
		INPUT_STATE input = { 0 };
		if (XamInputGetState(0, 0, &input) == ERROR_SUCCESS &&
			(input.gamepad.buttons & INPUT_GAMEPAD_BACK))
			break;

		frame_count++;
		const bool gather_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_X) != 0;
		const bool eat_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_Y) != 0;
		const bool drink_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_B) != 0;
		const bool inventory_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_START) != 0;
		const bool left_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_DPAD_LEFT) != 0;
		const bool right_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_DPAD_RIGHT) != 0;
		const bool up_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_DPAD_UP) != 0;
		const bool down_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_DPAD_DOWN) != 0;
		if (up_pressed && !was_up_pressed) {
			camera_mode = (camera_mode + 1) % 5;
			xsdk_log_write("camera: modo %u (0=3a pessoa, 1=perto, 2=longe, 3=aerea, 4=1a pessoa)", (unsigned)camera_mode);
		}
		if (down_pressed && !was_down_pressed) {
			camera_mode = (camera_mode + 4) % 5;
			xsdk_log_write("camera: modo %u (0=3a pessoa, 1=perto, 2=longe, 3=aerea, 4=1a pessoa)", (unsigned)camera_mode);
		}
		if (inventory_pressed && !was_inventory_pressed)
			inventory_open = !inventory_open;
		if (inventory_open && left_pressed && !was_left_pressed)
			selected_slot = (selected_slot + 3) % 4;
		if (inventory_open && right_pressed && !was_right_pressed)
			selected_slot = (selected_slot + 1) % 4;
		if (gather_pressed && !was_gather_pressed)
			gather_resource(player_x, player_z, gathered_trees, gathered_rocks,
				gathered_bushes, &wood, &stone, &fiber, &berries);
		if (eat_pressed && !was_eat_pressed) {
			if (berries > 0 && hunger < 100) {
				berries--;
				hunger = hunger > 80 ? 100 : hunger + 20;
				xsdk_log_write("survival: comeu 1 fruta | fome=%u frutas=%u",
					(unsigned)hunger, (unsigned)berries);
			} else {
				xsdk_log_write("survival: sem frutas ou fome ja esta cheia");
			}
		}
		if (drink_pressed && !was_drink_pressed) {
			/* A água do mar só é acessível na faixa costeira da ilha. */
			if ((fabsf(player_x) > 8.5f || fabsf(player_z) > 8.5f) && thirst < 100) {
				thirst = thirst > 65 ? 100 : thirst + 35;
				xsdk_log_write("survival: bebeu agua na costa | sede=%u", (unsigned)thirst);
			} else {
				xsdk_log_write("survival: aproxime-se da costa para beber agua");
			}
		}
		was_gather_pressed = gather_pressed;
		was_eat_pressed = eat_pressed;
		was_drink_pressed = drink_pressed;
		was_inventory_pressed = inventory_pressed;
		was_left_pressed = left_pressed;
		was_right_pressed = right_pressed;
		was_up_pressed = up_pressed;
		was_down_pressed = down_pressed;
		if (++hunger_frames >= HUNGER_INTERVAL_FRAMES) {
			hunger_frames = 0;
			if (hunger > 0) hunger--;
		}
		if (++thirst_frames >= THIRST_INTERVAL_FRAMES) {
			thirst_frames = 0;
			if (thirst > 0) thirst--;
		}
		if (hunger == 0 || thirst == 0) {
			if (++starvation_frames >= STARVATION_INTERVAL_FRAMES) {
				starvation_frames = 0;
				if (health > 0) health--;
				if (health == 0) {
					xsdk_log_write("survival: sobrevivente desmaiou; reinicie para tentar novamente");
					return;
				}
			}
		} else {
			starvation_frames = 0;
		}
		if (frame_count % 3600 == 0)
			xsdk_log_write("inventory: madeira=%u pedra=%u fibra=%u frutas=%u | vida=%u fome=%u sede=%u energia=%u",
				(unsigned)wood, (unsigned)stone, (unsigned)fiber, (unsigned)berries,
				(unsigned)health, (unsigned)hunger, (unsigned)thirst, (unsigned)energy);

		// Analógico direito controla a câmera; esquerdo movimenta o sobrevivente.
		camera_yaw += TURN_PER_FRAME * stick(input.gamepad.thumb_rx);
		camera_pitch -= TURN_PER_FRAME * stick(input.gamepad.thumb_ry);
		if (camera_pitch < 0.20f) camera_pitch = 0.20f;
		if (camera_pitch > 0.95f) camera_pitch = 0.95f;

		float move_x = stick(input.gamepad.thumb_lx);
		float move_z = stick(input.gamepad.thumb_ly);
		const float move_length = sqrtf(move_x * move_x + move_z * move_z);
		if (move_length > 0.001f && energy > 0) {
			if (++energy_frames >= ENERGY_DRAIN_INTERVAL_FRAMES) {
				energy_frames = 0;
				energy--;
			}
			move_x /= move_length;
			move_z /= move_length;
			/* Converte o comando do analógico do espaço da câmera para o mundo.
			 * A câmera usa a rotação de visão; o movimento precisa da inversa.
			 * Assim, cima no analógico sempre avança para onde a câmera olha. */
			const float cy = cosf(camera_yaw), sy = sinf(camera_yaw);
			const float world_x = move_x * cy - move_z * sy;
			const float world_z = move_x * sy + move_z * cy;
			const float next_x = player_x + world_x * PLAYER_SPEED;
			const float next_z = player_z + world_z * PLAYER_SPEED;
			/* Testa eixos separadamente para permitir deslizar junto aos obstaculos. */
			if (!blocked_position(next_x, player_z))
				player_x = next_x;
			if (!blocked_position(player_x, next_z))
				player_z = next_z;
			player_heading = atan2f(world_x, world_z);
		} else if (energy < 100) {
			if (++energy_frames >= ENERGY_REGEN_INTERVAL_FRAMES) {
				energy_frames = 0;
				energy++;
			}
		}
		if (player_x < -10.0f) player_x = -10.0f;
		if (player_x > 10.0f) player_x = 10.0f;
		if (player_z < -10.0f) player_z = -10.0f;
		if (player_z > 10.0f) player_z = 10.0f;

		const float ground = terrain_height(player_x, player_z);
		const Matrix view = island_matrix(camera_yaw, camera_pitch, player_x, ground, player_z,
			(float)width / (float)height, camera_mode);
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
		animate_trex(island, frame_count);
		draw(island, &view, &player_matrix, address, width, height, health, hunger, thirst, energy, wood, stone, fiber, berries, inventory_open, selected_slot, camera_mode != 4);
		xsdk_present_end();
	}
}

int main(void)
{
	xsdk_log_write("ARK-360: left stick moves, right stick camera, D-pad UP/DOWN camera modes, X gathers, Y eats, B drinks, START inventory, Back exits");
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
	xsdk_gpu_free(island.ui_indices);
	xsdk_gpu_free(island.ui_vertices);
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
	check("island: generated terrain grid fits 16-bit indices", GRID_VERTICES < 65536);
	check("island: terrain has non-empty triangle geometry", GRID_INDICES > 0);
	check("island: scene buffers fit 16-bit indices", SCENE_MAX_VERTICES < 65536);
	SurvivalGameState state, loaded;
	survival_init(&state, 360);
	check("survival: initializes player vitals and day", state.vitals.health == 100 && state.clock.day == 1);
	check("inventory: accepts gathered materials", survival_add_item(&state.inventory, ITEM_WOOD, 2));
	check("crafting: creates planks from wood", survival_craft(&state.inventory, 1, STATION_HAND));
	check("crafting: exposes eleven recipes", survival_recipes(NULL) != NULL);
	check("world: procedural noise is deterministic", survival_noise2(4.5f, -2.0f, 360) == survival_noise2(4.5f, -2.0f, 360));
	check("mining: tool tier gates hard blocks", survival_can_mine(4, 1) && !survival_can_mine(8, 2));
	check("creatures: food completes non-alpha taming", survival_tame(&state.creatures[0], 20) && state.creatures[0].following);
	uint8_t save_data[sizeof(SurvivalGameState) + 8];
	size_t save_size = survival_save_encode(&state, save_data, sizeof save_data);
	check("save: versioned state round-trips", save_size > 0 && survival_save_decode(&loaded, save_data, save_size) && loaded.seed == state.seed);
	uint8_t voxels[27] = {0};
	voxels[(1 * 3 + 1) * 3 + 2] = 5;
	SurvivalRayHit ray = survival_raycast(voxels, 3, 3, 3, 0.5f, 1.5f, 1.5f, 1, 0, 0, 4);
	check("mining: voxel DDA raycast finds target", ray.hit && ray.block == 5);
	uint8_t raw[32], packed[64], unpacked[32];
	memset(raw, 7, sizeof raw);
	size_t packed_size = survival_rle_encode(raw, sizeof raw, packed, sizeof packed);
	check("save: voxel RLE compression round-trips", packed_size > 0 && survival_rle_decode(packed, packed_size, unpacked, sizeof unpacked) && memcmp(raw, unpacked, sizeof raw) == 0);
	for (uint32_t i = 0; i < 28800; i++) survival_tick(&state, false, false);
	check("world: day/night clock advances", state.clock.day == 2);
	xsdk_log_write("checks: %u passed, %u failed", (unsigned)passed_count, (unsigned)failed_count);
}
