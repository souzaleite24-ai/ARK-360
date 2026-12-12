// ARK-360: ilha 3D procedural inicial para Xbox 360 (Xenos).
// RASCUNHO — Etapa 7 (mapa infinito por streaming de chunks). NÃO é o src/main.c do repositório.
// Base: ark360-etapa5-main.c (2.307 linhas, versão que compilou e foi testada
// no console, com iluminação, save e áudio funcionando). Não compilado nem testado.
// Analógico esquerdo: movimenta o sobrevivente. Analógico direito: gira a câmera.
// Botão A: coletar (perto de árvore, pedra ou vegetação) ou fabricar (menu aberto).
// Botão Y: abrir/fechar o menu de fabricação. D-pad cima/baixo: escolher receita.
// Botão B: fechar o menu. Botão Start: salvar o jogo no HDD. Botão Back: sair.
// T-Rex com máquina de estados (parado, patrulha, perseguição, retorno),
// animação procedural por seno e dano por contato com cooldown (ver mudanças).
// Etapa 5: iluminação (normais no layout + luz direcional no shader),
// save mínimo no pacote do XAM, áudio mínimo (bipes gerados por código) e
// efeito das ferramentas fabricadas (machado +1 madeira, lança +1 fibra).
// Fogueira e tocha continuam sem efeito no mundo — Etapa 6 ou depois.
// Os shaders desta etapa são os mesmos da Etapa 5: ark360-etapa5-cube.vert/.frag.
// Etapa 7: o mapa deixa de ser uma ilha fixa com parede em ±10 e passa a
// ser um mundo por chunks (3x3 ao redor do jogador), com ilhas repetidas
// a cada 48 unidades e o oceano entre elas. Sem clamp no jogador; o save
// aceita qualquer posição finita. O T-Rex fica na ilha-base.

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "ark360_shaders.h"
#include "xsdk/audio.h"
#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/shader.h"
#include "xsdk/splash.h"
#include "xsdk/text.h"
#include "xsdk/texture.h"
#include "xsdk/thread.h"
#include "xsdk/xam.h"

enum {
	SPLASH_MS = 1500,
	BUFFERS = 2,
	SWAP_INTERVAL = 1,
	BEGIN_TIMEOUT_MS = 5000,
	FENCE_TIMEOUT_MS = 1000,
	CLEAR_ARGB = 0xFF87CEEB,
	/* Etapa 7: o mundo é dividido em chunks de 24 unidades (um chunk =
	 * uma ilha de largura) e carregado 3x3 ao redor do chunk do jogador.
	 * Cada chunk tem 12x12 células (célula de 2,0 unidades): 169 vértices
	 * e 864 índices de terreno. A conta do orçamento está em mudanças
	 * §1: pior caso 4.093 vértices / 10.350 índices, dentro do teto de
	 * 12.000. GRID_CELLS/GRID_VERTICES/GRID_INDICES da Etapa 5 (grade
	 * única 32x32) foram substituídos por estes. */
	CHUNK_SIZE = 24,
	CHUNK_CELLS = 12,
	CHUNK_VERTICES = (CHUNK_CELLS + 1) * (CHUNK_CELLS + 1),
	CHUNK_INDICES = CHUNK_CELLS * CHUNK_CELLS * 6,
	CHUNK_RADIUS = 1,
	CHUNK_COUNT = (2 * CHUNK_RADIUS + 1) * (2 * CHUNK_RADIUS + 1),
	/* Nós por chunk com ilha (fora da ilha-base): 3 árvores, 2 pedras,
	 * 9 tufos de vegetação. A ilha-base (chunk 0,0) mantém as tabelas
	 * fixas da Etapa 5: 16 árvores, 12 pedras, 44 tufos. */
	CHUNK_TREES = 3,
	CHUNK_ROCKS = 2,
	CHUNK_VEG = 9,
	/* Ilhas repetidas: centros a cada 48 unidades (2 chunks). O chunk
	 * (cx, cz) tem ilha quando cx e cz são pares; os demais chunks são
	 * só fundo do mar. ISLAND_HALF = 12 é a metade da ilha. */
	ISLAND_SPACING = 48,
	ISLAND_HALF = 12,
	SHORE_BLEND_START = 9,
	/* Pior caso do orçamento (§1): 9 chunks de terreno (1.521 vértices /
	 * 7.776 índices) + nós (base 1.632 + 3 chunks com ilha x 312) +
	 * água (4/6) = 4.093 vértices / 10.350 índices. */
	WORLD_WORST_VERTICES = 4093,
	WORLD_WORST_INDICES = 10350,
	SCENE_MAX_VERTICES = 12000,
	SCENE_MAX_INDICES = 12000,
	/* Etapa 5: o layout de vértices ganhou a normal (3 floats):
	 * posição (0-2), cor (3-5), normal (6-8), UV (9-10): 11 floats,
	 * stride 44 bytes. A normal vai para o shader como TEXCOORD
	 * índice 1 (location 3) — ver o layout abaixo e mudanças §1:
	 * o xsc não tem location para NORMAL, só POSITION, COLOR e
	 * TEXCOORD (0, 1, 2, 3+=TEXCOORD). */
	VERTEX_FLOATS = 11,
	STRIDE_BYTES = VERTEX_FLOATS * 4,
	COLOR_OFFSET_BYTES = 12,
	NORMAL_OFFSET_BYTES = 24,
	UV_OFFSET_BYTES = 36,
	VERTICES_BYTES = SCENE_MAX_VERTICES * STRIDE_BYTES,
	INDICES_BYTES = SCENE_MAX_INDICES * 2,
	TEXTURE_SIZE = 64,
	CHECK_TEXELS = 8,
	MAX_WIDTH = 1280,
	/* Etapa 3: tamanhos de arrays em escopo de arquivo. Precisam ser
	 * constantes de enum, não `static const uint32_t`, porque em C
	 * `static const` não é constante de tempo de compilação e não
	 * pode dimensionar array em escopo de arquivo. */
	HUD_MAX_VERTICES = 128,
	HUD_MAX_INDICES = 128,
	CRAFT_RECIPE_COUNT = 4,
	/* Etapa 4: T-Rex em 6 partes animadas (ver make_trex_mesh). Os
	 * tamanhos de arrays em escopo de arquivo precisam ser constantes
	 * de enum, como HUD_MAX_VERTICES (erro da Etapa 3). */
	TREX_PART_COUNT = 6,
	TREX_PART_MAX_VERTICES = 192,
	TREX_PART_MAX_INDICES = 288,
	TREX_PATROL_POINTS = 3,
};

static const int32_t STICK_DEAD_ZONE = 8000;
/* Etapa 1: velocidades por segundo, não por frame.
 * Valores originais a 60 fps: giro 0.035f/frame = 2.1 rad/s;
 * movimento 0.085f/frame = 5.1 unidades/s. A sensação a 60 fps é a mesma;
 * a 30 fps o jogo deixa de andar na metade da velocidade. */
static const float TURN_PER_SECOND = 2.1f;
static const float CAMERA_DISTANCE = 9.0f;
static const float PLAYER_SPEED_PER_SECOND = 5.1f;
static const float FIELD_OF_VIEW = 1.0f;
static const float NEAR = 0.1f;
static const float FAR = 100.0f;
static const float ISLAND_SIZE = 24.0f;
/* Etapa 7: altura do fundo do mar entre as ilhas. A água está em
 * y = -2,25, então o fundo a -2,60 deixa a travessia com água na
 * canela (0,35 acima do chão): o jogador vadeia entre as ilhas, não
 * nada — não há sistema de natação nesta etapa (ver mudanças §6). */
static const float OCEAN_FLOOR_Y = -2.6f;

/* Etapa 1: posição e colisão do T-Rex (estático por enquanto). */
static const float TREX_X = 0.0f;
static const float TREX_Z = -0.2f;
static const float TREX_COLLISION_RADIUS = 1.2f;
static const float TREE_COLLISION_RADIUS = 0.9f;
static const float ROCK_COLLISION_RADIUS = 0.6f;

/* Etapa 4: T-Rex como ameaça (valores de design, ver mudanças).
 * Detecção 5,0: o jogador nasce a ~6,2 da base do T-Rex, então ele
 * não persegue logo no spawn. Perda 7,0 dá histerese de 2,0.
 * Perseguição 4,2 < jogador 5,1 u/s: dá para fugir. Patrulha 1,2
 * (lenta) e retorno 2,0. Ataque a 1,8 (colisão 1,2 + ~0,6 do
 * jogador), 20 de dano, cooldown 1,5 s. Longe demais da base
 * (> 12) ele desiste e volta. */
static const float TREX_DETECT_RADIUS = 5.0f;
static const float TREX_LOSE_RADIUS = 7.0f;
static const float TREX_MAX_HOME_DIST = 12.0f;
static const float TREX_ATTACK_RADIUS = 1.8f;
static const float TREX_ATTACK_DAMAGE = 20.0f;
static const float TREX_ATTACK_COOLDOWN_SECONDS = 1.5f;
static const float TREX_IDLE_SECONDS = 3.0f;
static const float TREX_PATROL_SPEED_PER_SECOND = 1.2f;
static const float TREX_CHASE_SPEED_PER_SECOND = 4.2f;
static const float TREX_RETURN_SPEED_PER_SECOND = 2.0f;
static const float TREX_TURN_PER_SECOND = 3.0f;
/* Animação procedural: fase do passo avança 2,2 rad por unidade
 * andada; pernas balançam 0,5 rad, cauda 0,30 rad, mandíbula abre
 * 0,55 rad no ataque; o corpo balança 0,06 para cima e para baixo. */
static const float TREX_WALK_CYCLE = 2.2f;
static const float TREX_LEG_SWING = 0.5f;
static const float TREX_TAIL_SWING = 0.30f;
static const float TREX_JAW_OPEN_ANGLE = 0.55f;

/* Etapa 4: as 6 partes animadas do T-Rex, cada uma com buffer GPU
 * próprio. A ordem é a usada por trex_pivots e pelo draw. */
typedef enum {
	TREX_PART_BODY = 0, TREX_PART_HEAD, TREX_PART_JAW,
	TREX_PART_TAIL, TREX_PART_LEG_LEFT, TREX_PART_LEG_RIGHT
} TrexPart;

/* Etapa 2: sobrevivência mínima (valores de design, ver mudanças).
 * Vida, fome e sede começam em 100. Fome e sede caem por segundo com
 * delta time; a 0, a vida cai. Morte = respawn no ponto inicial.
 * Inventário fixo de 10 slots, sem alocação dinâmica. */
static const float SURVIVAL_MAX = 100.0f;
static const float HUNGER_DRAIN_PER_SECOND = 0.15f;   /* 100 em ~11 min */
static const float THIRST_DRAIN_PER_SECOND = 0.20f;   /* 100 em ~8 min */
static const float HEALTH_DRAIN_PER_SECOND = 1.0f;    /* por necessidade zerada */
static const float GATHER_COOLDOWN_SECONDS = 0.5f;
/* Alcance de coleta: um pouco maior que o raio de colisão, para o
 * jogador conseguir coletar parado na borda do círculo de colisão. */
static const float TREE_GATHER_RADIUS = 1.7f;
static const float ROCK_GATHER_RADIUS = 1.4f;
static const float VEGETATION_GATHER_RADIUS = 1.5f;
static const uint32_t INVENTORY_SLOTS = 10;
static const uint32_t WOOD_PER_TREE = 2;
static const uint32_t STONE_PER_ROCK = 2;
static const uint32_t FIBER_PER_VEGETATION = 3;
static const uint32_t VEGETATION_COUNT = 44;

/* Etapa 3: HUD e fabricação (valores de design, ver mudanças).
 * HUD: barras de vida/fome/sede desenhadas como quads coloridos com o
 * pipeline atual (matriz ortográfica própria) e rótulos/números com a
 * API real de texto do XSDK (xsdk/text.h: xsdk_text_open/draw/close,
 * fonte 10x20, guia docs/GUIDE.md, "Text on screen"). O frame é
 * 1280x720 em 720p (xsdk_present_open devolve width/height); o painel
 * do menu é centrado a partir de width/height, as barras ficam no
 * canto superior esquerdo e os contadores no superior direito. */
static const float HUD_BAR_X = 16.0f;
static const float HUD_BAR_WIDTH = 200.0f;
static const float HUD_BAR_HEIGHT = 14.0f;
static const float HUD_BAR_GAP = 28.0f;

/* Etapa 2: ponto inicial do jogador (o mesmo da Etapa 1). */
static const float SPAWN_X = -4.5f;
static const float SPAWN_Z = -4.5f;

/* Etapa 5: luz direcional (sol) em espaço de modelo. Direção PARA o
 * sol: (0.5, 0.8, 0.35) normalizada — vem de cima e de um lado, para
 * as encostas e as caixas terem um lado claro e um lado escuro. Os
 * mesmos números estão no vertex shader (const light_dir); se mudar
 * aqui, mudar lá também. O shader usa ambiente 0.35 + difusa 0.65.
 * Limite conhecido: a luz é fixa em espaço de modelo, então está
 * certa para o mundo estático (terreno, árvores, água) e gira junto
 * com o jogador e o T-Rex quando eles viram — ver mudanças §1. */
static const float LIGHT_DIR_X = 0.497f;
static const float LIGHT_DIR_Y = 0.795f;
static const float LIGHT_DIR_Z = 0.348f;

static const XsdkVertexElement layout[] = {
	{ .usage = XSDK_USAGE_POSITION, .format = XSDK_VERTEX_FLOAT3, .offset_bytes = 0 },
	{ .usage = XSDK_USAGE_COLOR, .format = XSDK_VERTEX_FLOAT3, .offset_bytes = COLOR_OFFSET_BYTES },
	/* Etapa 5: a normal viaja como TEXCOORD índice 1 (location 3 no
	 * shader). O xsc mapeia locations por uso — 0=POSITION, 1=COLOR,
	 * 2=TEXCOORD, 3+=TEXCOORD(idx++) — e não tem location para NORMAL
	 * (docs/xsc.md, "Interface conventions"). O nome a_normal no
	 * shader é só um nome: o que importa é a location 3 e este
	 * elemento TEXCOORD índice 1 com o mesmo offset. */
	{ .usage = XSDK_USAGE_TEXCOORD, .usage_index = 1, .format = XSDK_VERTEX_FLOAT3, .offset_bytes = NORMAL_OFFSET_BYTES },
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
	/* Etapa 4: T-Rex em 6 partes animadas, cada uma com buffers GPU
	 * próprios (mesmo padrão da Etapa 1, que separou o T-Rex da
	 * ilha). Cada parte tem sua matriz de modelo no draw. */
	volatile uint32_t *trex_part_vertices[TREX_PART_COUNT];
	volatile uint32_t *trex_part_indices[TREX_PART_COUNT];
	uint32_t trex_part_index_count[TREX_PART_COUNT];
	volatile uint32_t *player_vertices;
	volatile uint32_t *player_indices;
	uint32_t player_index_count;
	/* Etapa 3: HUD — buffers próprios para os quads das barras e do
	 * painel do menu, estado de profundidade sem teste (o HUD fica por
	 * cima da cena) e se a API de texto abriu (se falhar, só as barras
	 * são desenhadas, sem rótulos/números). */
	volatile uint32_t *hud_vertices;
	volatile uint32_t *hud_indices;
	uint32_t hud_index_count;
	XsdkDepthStencilState hud_depth;
	bool text_available;
} Island;

static void log_checks(void);

static void write_gpu(volatile uint32_t *memory, const void *data, uint32_t size_bytes)
{
	/* Etapa 1: antes, o laço copiava só size_bytes/4 palavras e descartava
	 * os bytes restantes. Para índices (2 bytes cada), um count ímpar
	 * perdia os últimos 2 bytes. Agora os bytes restantes são copiados
	 * numa palavra com zero nos bytes altos; o draw usa só index_count,
	 * então os bytes de preenchimento nunca são lidos. */
	const uint32_t words = size_bytes / 4;
	for (uint32_t i = 0; i < words; i++) {
		uint32_t word;
		memcpy(&word, (const uint8_t *)data + i * 4, 4);
		memory[i] = word;
	}
	const uint32_t remainder = size_bytes % 4;
	if (remainder != 0) {
		uint32_t word = 0;
		memcpy(&word, (const uint8_t *)data + words * 4, remainder);
		memory[words] = word;
	}
	xsdk_gpu_invalidate(xsdk_gpu_address(memory), size_bytes);
}

// Relevo de UMA ilha, em coordenadas locais (lx, lz) com centro em
// (0, 0) e metade ISLAND_SIZE/2 = 12. É a fórmula da Etapa 5, sem
// mudar nada: praia baixa, colinas centrais e pequenas elevações.
// A queda de praia (shore) é em função da distância ao centro DESTA
// ilha, não da origem do mundo — é isso que permite repetir a ilha.
static float island_local_height(float lx, float lz)
{
	const float broad = 1.35f * sinf(lx * 0.34f) * cosf(lz * 0.27f);
	const float ridge = 1.8f * expf(-((lx + 2.8f) * (lx + 2.8f) + (lz - 1.5f) * (lz - 1.5f)) / 30.0f);
	const float hill = 2.4f * expf(-((lx - 4.0f) * (lx - 4.0f) + (lz + 3.0f) * (lz + 3.0f)) / 18.0f);
	const float shore = 0.55f * (fabsf(lx) + fabsf(lz)) / ISLAND_SIZE;
	return broad + ridge + hill - shore;
}

/* Etapa 7: altura infinita. O mundo é uma grade de ilhas repetidas
 * com centros a cada ISLAND_SPACING (48) unidades. Para cada (x, z),
 * acha-se o centro de ilha mais próximo, calculam-se as coordenadas
 * locais (lx, lz) e aplica-se island_local_height. Entre as ilhas
 * fica o fundo do mar (OCEAN_FLOOR_Y). Para não haver um penhasco na
 * borda da ilha, a altura mistura (smoothstep) do relevo da ilha
 * para o fundo do mar entre d = 9 e d = 12, onde d é a distância de
 * Chebyshev (max(|lx|, |lz|)) ao centro da ilha: em d = 12 a altura
 * é exatamente OCEAN_FLOOR_Y, igual ao lado de fora — a função é
 * contínua em todo o plano. Na ilha-base (centro 0,0) e para
 * d <= 9, a altura é idêntica à da Etapa 5: o spawn (-4,5, -4,5)
 * tem d = 4,5, então o terreno testado no console não mudou. */
static float terrain_height(float x, float z)
{
	const float cx = floorf(x / (float)ISLAND_SPACING + 0.5f) * (float)ISLAND_SPACING;
	const float cz = floorf(z / (float)ISLAND_SPACING + 0.5f) * (float)ISLAND_SPACING;
	const float lx = x - cx;
	const float lz = z - cz;
	const float d = fmaxf(fabsf(lx), fabsf(lz));
	if (d >= (float)ISLAND_HALF)
		return OCEAN_FLOOR_Y;
	const float h = island_local_height(lx, lz);
	if (d <= (float)SHORE_BLEND_START)
		return h;
	const float t = (d - (float)SHORE_BLEND_START) / ((float)ISLAND_HALF - (float)SHORE_BLEND_START);
	const float s = t * t * (3.0f - 2.0f * t);
	return h + (OCEAN_FLOOR_Y - h) * s;
}

/* Etapa 5: normal do terreno por diferenças finitas de terrain_height
 * (n = normalize(-dh/dx, 1, -dh/dz)). Etapa 7: continua válida com a
 * nova terrain_height, porque a função é contínua em todo o plano
 * (a mistura praia→mar é suave e, na linha onde a ilha mais próxima
 * troca, os dois lados dão OCEAN_FLOOR_Y). O passo e agora é o tamanho
 * da célula do chunk (24/12 = 2,0), não mais 0,75. A normal tem um
 * vinco (derivada descontínua) nas bordas da mistura (d = 9 e d = 12),
 * que as diferenças finitas resolvem como uma encosta íngreme — é o
 * comportamento certo para uma praia que desce para o mar. */
static void terrain_normal(float x, float z, float *nx, float *ny, float *nz)
{
	const float e = (float)CHUNK_SIZE / (float)CHUNK_CELLS;
	const float hx = (terrain_height(x + e, z) - terrain_height(x - e, z)) / (2.0f * e);
	const float hz = (terrain_height(x, z + e) - terrain_height(x, z - e)) / (2.0f * e);
	const float len = sqrtf(hx * hx + 1.0f + hz * hz);
	*nx = -hx / len;
	*ny = 1.0f / len;
	*nz = -hz / len;
}

static void terrain_colour(float height, float *r, float *g, float *b)
{
	if (height < 0.25f) { *r = 0.76f; *g = 0.68f; *b = 0.42f; }
	else if (height > 2.0f) { *r = 0.42f; *g = 0.39f; *b = 0.28f; }
	else { *r = 0.24f; *g = 0.55f; *b = 0.20f; }
}

static float scene_vertices[SCENE_MAX_VERTICES][VERTEX_FLOATS];
static uint16_t scene_indices[SCENE_MAX_INDICES];

/* Etapa 5: a grade do terreno saiu da pilha de make_mesh() e veio
 * para escopo de arquivo, como scene_vertices. Etapa 7: a grade agora
 * é a de UM chunk (13x13 = 169 vértices, ~7,4 KB), reutilizada como
 * rascunho a cada chunk reconstruído — make_mesh()/build_chunk_scene
 * só são chamadas no carregamento e ao cruzar fronteira de chunk. */
static float chunk_grid[CHUNK_VERTICES][VERTEX_FLOATS];

/* Etapa 7: qual chunk carrega os 9 chunks ao redor do jogador. */
static int32_t loaded_chunk_x = 0;
static int32_t loaded_chunk_z = 0;
static bool chunks_loaded = false;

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

/* Etapa 1: triângulo por índices compartilhados, sem duplicar vértices.
 * Usado só pelo terreno. Água, árvores, pedras e vegetação continuam
 * com add_triangle/add_box/add_pyramid, como antes. */
static bool add_indexed_triangle(uint32_t *index_count,
                                 uint32_t a, uint32_t b, uint32_t c)
{
	if (*index_count + 3 > SCENE_MAX_INDICES)
		return false;
	scene_indices[*index_count] = (uint16_t)a;
	(*index_count)++;
	scene_indices[*index_count] = (uint16_t)b;
	(*index_count)++;
	scene_indices[*index_count] = (uint16_t)c;
	(*index_count)++;
	return true;
}

/* Etapa 5: layout do vértice: posição (0-2), cor (3-5), normal (6-8),
 * UV (9-10). A normal começa zerada: quem cria o vértice preenche
 * com set_normal — água, terreno, caixas, pirâmides e HUD. Um vértice
 * sem normal (0,0,0) fica só com a luz ambiente (0,35) no shader,
 * nunca preto. */
static void make_point(float *v, float x, float y, float z,
                       float r, float g, float b, float u, float t)
{
	v[0] = x; v[1] = y; v[2] = z;
	v[3] = r; v[4] = g; v[5] = b;
	v[6] = 0.0f; v[7] = 0.0f; v[8] = 0.0f;
	v[9] = u; v[10] = t;
}

static void set_normal(float *v, float nx, float ny, float nz)
{
	v[6] = nx; v[7] = ny; v[8] = nz;
}

/* Etapa 5: normal de uma face a partir de 3 pontos, na ordem de
 * enrolamento da face: n = normalize(cross(b-a, c-a)). Para as caixas
 * do jogo o enrolamento já é o das faces externas — verificado na
 * face -z {0,2,3,1}: dá (0,0,-1) — então o resultado aponta para
 * fora. Se os 3 pontos degenerarem (área zero), volta (0,1,0). */
static void face_normal(const float *a, const float *b, const float *c,
                        float *nx, float *ny, float *nz)
{
	const float e1x = b[0] - a[0], e1y = b[1] - a[1], e1z = b[2] - a[2];
	const float e2x = c[0] - a[0], e2y = c[1] - a[1], e2z = c[2] - a[2];
	const float x = e1y * e2z - e1z * e2y;
	const float y = e1z * e2x - e1x * e2z;
	const float z = e1x * e2y - e1y * e2x;
	const float len = sqrtf(x * x + y * y + z * z);
	if (len <= 0.000001f) {
		*nx = 0.0f; *ny = 1.0f; *nz = 0.0f;
		return;
	}
	*nx = x / len; *ny = y / len; *nz = z / len;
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
	/* Etapa 5: cada face tem sua normal. Os 8 cantos são compartilhados
	 * entre faces, mas add_quad copia os vértices (não compartilha
	 * índices), então cada face ganha 4 cópias com a normal dela. */
	for (uint32_t i = 0; i < 6; i++) {
		float f[4][VERTEX_FLOATS];
		for (uint32_t j = 0; j < 4; j++)
			memcpy(f[j], p[faces[i][j]], sizeof f[0]);
		float nx, ny, nz;
		face_normal(f[0], f[1], f[2], &nx, &ny, &nz);
		for (uint32_t j = 0; j < 4; j++)
			set_normal(f[j], nx, ny, nz);
		if (!add_quad(vc, ic, f[0], f[1], f[2], f[3]))
			return false;
	}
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
	/* Etapa 5: cada lado da pirâmide tem sua normal inclinada
	 * (cross dos 3 pontos do triângulo), para as copas das árvores,
	 * as pedras e a vegetação terem sombra de um lado só. */
	for (uint32_t i = 0; i < 4; i++) {
		float t[3][VERTEX_FLOATS];
		memcpy(t[0], base[i], sizeof t[0]);
		memcpy(t[1], base[(i+1)&3], sizeof t[0]);
		memcpy(t[2], tip, sizeof t[0]);
		float nx, ny, nz;
		face_normal(t[0], t[1], t[2], &nx, &ny, &nz);
		for (uint32_t j = 0; j < 3; j++)
			set_normal(t[j], nx, ny, nz);
		if (!add_triangle(vc, ic, t[0], t[1], t[2]))
			return false;
	}
	return true;
}

/* Etapa 1: posições do cenário em escopo de arquivo, para que make_mesh()
 * e a colisão em run() usem as mesmas tabelas, sem duplicação. Valores
 * idênticos aos do original. */
static const float trees[][2] = {
	{-8,-7}, {-6,-2}, {-9,3}, {-5,7}, {-2,-8}, {1,-7},
	{3,-4}, {7,-7}, {9,-2}, {8,4}, {5,8}, {1,7},
	{-7,8}, {-10,0}, {10,7}, {-3,3}
};

static const float rocks[][2] = {
	{-10,-5}, {-8,5}, {-4,-10}, {-1,9}, {4,-9}, {7,1},
	{10,5}, {3,5}, {-6,1}, {0,-3}, {9,-5}, {-10,8}
};

/* Etapa 7: chunks e nós determinísticos por chunk.
 * O chunk (cx, cz) cobre de cx*24-12 a cx*24+12 em x e o mesmo em z,
 * então o chunk (0, 0) é exatamente a ilha-base, de -12 a 12, da Etapa 5
 * e o spawn (-4,5, -4,5) está nele. O centro de ilha mais próximo
 * cai sempre num chunk de coordenadas pares (centros a cada 48 = 2
 * chunks), então só chunks com cx e cz pares têm ilha — e só eles
 * têm árvores, pedras e vegetação. Chunks de mar são só fundo do mar.
 * As posições fora da base vêm de um hash inteiro das coordenadas do
 * chunk (sem rand() com estado global, sem alocação dinâmica): voltar
 * a um chunk encontra as mesmas árvores no mesmo lugar. A ilha-base
 * mantém as tabelas fixas trees[]/rocks[]/vegetation_pos() da Etapa 5,
 * para o cenário testado no console não mudar. */
static int32_t chunk_index_for(float v)
{
	return (int32_t)floorf((v + (float)CHUNK_SIZE / 2.0f) / (float)CHUNK_SIZE);
}

static bool chunk_has_island(int32_t cx, int32_t cz)
{
	return (cx % 2 == 0) && (cz % 2 == 0);
}

static uint32_t chunk_hash(int32_t cx, int32_t cz, uint32_t salt)
{
	uint32_t h = (uint32_t)cx * 374761393u ^ (uint32_t)cz * 668265263u ^ salt * 974634211u;
	h ^= h >> 13;
	h *= 1274126177u;
	h ^= h >> 16;
	return h;
}

static uint32_t chunk_tree_count(int32_t cx, int32_t cz)
{
	if (!chunk_has_island(cx, cz))
		return 0;
	if (cx == 0 && cz == 0)
		return (uint32_t)(sizeof trees / sizeof trees[0]);
	return CHUNK_TREES;
}

static uint32_t chunk_rock_count(int32_t cx, int32_t cz)
{
	if (!chunk_has_island(cx, cz))
		return 0;
	if (cx == 0 && cz == 0)
		return (uint32_t)(sizeof rocks / sizeof rocks[0]);
	return CHUNK_ROCKS;
}

static uint32_t chunk_veg_count(int32_t cx, int32_t cz)
{
	if (!chunk_has_island(cx, cz))
		return 0;
	if (cx == 0 && cz == 0)
		return VEGETATION_COUNT;
	return CHUNK_VEG;
}

/* Posição local dentro do chunk: de -11 a 11 nas duas direções, para
 * os nós não ficarem exatamente na borda do chunk. */
static void chunk_hash_pos(int32_t cx, int32_t cz, uint32_t salt_a, uint32_t salt_b,
                           float *x, float *z)
{
	const float lx = (float)(chunk_hash(cx, cz, salt_a) % 220) / 10.0f - 11.0f;
	const float lz = (float)(chunk_hash(cx, cz, salt_b) % 220) / 10.0f - 11.0f;
	*x = (float)(cx * CHUNK_SIZE) + lx;
	*z = (float)(cz * CHUNK_SIZE) + lz;
}

static void chunk_tree_pos(int32_t cx, int32_t cz, uint32_t i, float *x, float *z)
{
	if (cx == 0 && cz == 0) {
		*x = trees[i][0];
		*z = trees[i][1];
		return;
	}
	chunk_hash_pos(cx, cz, 101u + i, 501u + i, x, z);
}

static void chunk_rock_pos(int32_t cx, int32_t cz, uint32_t i, float *x, float *z)
{
	if (cx == 0 && cz == 0) {
		*x = rocks[i][0];
		*z = rocks[i][1];
		return;
	}
	chunk_hash_pos(cx, cz, 211u + i, 611u + i, x, z);
}

/* Etapa 4: T-Rex em 6 partes animadas, cada uma com buffer GPU
 * próprio e matriz de modelo própria (mesmo padrão da Etapa 1, que
 * separou o T-Rex da ilha). As caixas são as mesmas 16 da Etapa 1,
 * só reagrupadas; os vértices/índices totais não mudam (384/576).
 * Corpo: tronco, pescoço, garganta e braços (5 caixas). Cabeça:
 * cabeça e olhos (3). Mandíbula: 1 caixa, pivô atrás para abrir.
 * Cauda: 3 caixas, pivô na base. Pernas: coxa + pé de cada lado.
 * Custo: 6 partes × 2 buffers = 12 alocações GPU (cada uma pequena:
 * no máximo 192 vértices e 288 índices por parte). Se o XSDK
 * arredondar cada alocação para uma página de 64 KiB, são até
 * 768 KiB — hipótese a confirmar, ainda longe dos 512 MB. */
static bool trex_upload_part(Island *island, uint32_t part, uint32_t vc, uint32_t ic)
{
	if (vc > TREX_PART_MAX_VERTICES || ic > TREX_PART_MAX_INDICES) {
		xsdk_log_write("trex: part %u too big: %u vertices, %u indices",
			(unsigned)part, (unsigned)vc, (unsigned)ic);
		return false;
	}
	island->trex_part_vertices[part] = xsdk_gpu_alloc(TREX_PART_MAX_VERTICES * STRIDE_BYTES);
	island->trex_part_indices[part] = xsdk_gpu_alloc(TREX_PART_MAX_INDICES * 2);
	if (!island->trex_part_vertices[part] || !island->trex_part_indices[part]) {
		xsdk_log_write("trex: GPU allocation failed (part %u)", (unsigned)part);
		return false;
	}
	island->trex_part_index_count[part] = ic;
	write_gpu(island->trex_part_vertices[part], scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->trex_part_indices[part], scene_indices, ic * 2);
	return true;
}

static bool make_trex_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	uint32_t total_vc = 0, total_ic = 0;
	const float skin_r = 0.34f, skin_g = 0.43f, skin_b = 0.22f;
	const float belly_r = 0.66f, belly_g = 0.61f, belly_b = 0.39f;
	/* Corpo: tronco, pescoço, garganta, braços. */
	if (!add_box(&vc, &ic, 0, 1.25f, 0,
	             0.78f, 0.68f, 1.12f, skin_r, skin_g, skin_b) ||
	    !add_box(&vc, &ic, 0, 1.88f, 0.82f,
	             0.43f, 0.66f, 0.42f, skin_r, skin_g, skin_b) ||
	    !add_box(&vc, &ic, 0, 1.48f, 1.05f,
	             0.20f, 0.22f, 0.28f, skin_r, skin_g, skin_b) ||
	    !add_box(&vc, &ic, -0.49f, 1.48f, 0.78f,
	             0.16f, 0.28f, 0.18f, skin_r, skin_g, skin_b) ||
	    !add_box(&vc, &ic, 0.49f, 1.48f, 0.78f,
	             0.16f, 0.28f, 0.18f, skin_r, skin_g, skin_b))
		return false;
	if (!trex_upload_part(island, TREX_PART_BODY, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Cabeça: cabeça e olhos. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, 2.30f, 1.22f,
	             0.58f, 0.43f, 0.66f, skin_r, skin_g, skin_b) ||
	    !add_box(&vc, &ic, -0.36f, 2.42f, 1.72f,
	             0.09f, 0.09f, 0.07f, 0.95f, 0.82f, 0.22f) ||
	    !add_box(&vc, &ic, 0.36f, 2.42f, 1.72f,
	             0.09f, 0.09f, 0.07f, 0.95f, 0.82f, 0.22f))
		return false;
	if (!trex_upload_part(island, TREX_PART_HEAD, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Mandíbula. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, 1.99f, 1.55f,
	             0.49f, 0.13f, 0.58f, belly_r, belly_g, belly_b))
		return false;
	if (!trex_upload_part(island, TREX_PART_JAW, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Cauda: 3 segmentos. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, 1.43f, -1.35f,
	             0.57f, 0.43f, 0.72f, skin_r, skin_g, skin_b) ||
	    !add_box(&vc, &ic, 0, 1.35f, -2.15f,
	             0.36f, 0.29f, 0.60f, skin_r, skin_g, skin_b) ||
	    !add_box(&vc, &ic, 0, 1.29f, -2.77f,
	             0.17f, 0.17f, 0.43f, skin_r, skin_g, skin_b))
		return false;
	if (!trex_upload_part(island, TREX_PART_TAIL, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Perna esquerda: coxa e pé. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, -0.43f, 0.52f, -0.35f,
	             0.28f, 0.58f, 0.34f, skin_r, skin_g, skin_b) ||
	    !add_box(&vc, &ic, -0.43f, 0.12f, 0.02f,
	             0.34f, 0.13f, 0.48f, skin_r, skin_g, skin_b))
		return false;
	if (!trex_upload_part(island, TREX_PART_LEG_LEFT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Perna direita: coxa e pé. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0.43f, 0.52f, -0.35f,
	             0.28f, 0.58f, 0.34f, skin_r, skin_g, skin_b) ||
	    !add_box(&vc, &ic, 0.43f, 0.12f, 0.02f,
	             0.34f, 0.13f, 0.48f, skin_r, skin_g, skin_b))
		return false;
	if (!trex_upload_part(island, TREX_PART_LEG_RIGHT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	xsdk_log_write("trex: low-poly body, head, jaw, arms, legs and tail generated");
	xsdk_log_write("trex: mesh generated: %u vertices, %u indices in %u parts",
		(unsigned)total_vc, (unsigned)total_ic, (unsigned)TREX_PART_COUNT);
	return true;
}

/* Etapa 7: posição da vegetação de um chunk (definição depois de
 * vegetation_pos(), que só existe mais abaixo no arquivo). */
static void chunk_veg_pos(int32_t cx, int32_t cz, uint32_t i, float *x, float *z);

/* Etapa 7: constrói a cena dos 9 chunks ao redor do chunk central
 * (center_cx, center_cz) em scene_vertices/scene_indices, sem tocar
 * nos buffers da GPU. A água é um plano de 72x72 centrado no chunk
 * central, cobrindo os 9 chunks. Cada chunk contribui com sua grade
 * de terreno (13x13 vértices compartilhados por índice, como a Etapa 1
 * fazia para a ilha única) e, se tiver ilha, com seus nós. As bordas
 * entre chunks duplicam vértices (mesma posição e altura, porque
 * terrain_height é determinística): 152 vértices a mais no pior caso,
 * aceito para não complicar os índices. Se qualquer add_* falhar
 * (teto de 12.000 estourado), devolve false e a cena antiga continua
 * na GPU — rebuild_chunks não escreve nada nesse caso. */
static bool build_chunk_scene(uint32_t *vc, uint32_t *ic, int32_t center_cx, int32_t center_cz)
{
	// Água: plano azul abaixo da costa, cobrindo os 9 chunks carregados.
	const float water_half = (float)(2 * CHUNK_RADIUS + 1) * (float)CHUNK_SIZE / 2.0f;
	const float water_cx = (float)(center_cx * CHUNK_SIZE);
	const float water_cz = (float)(center_cz * CHUNK_SIZE);
	float water[4][VERTEX_FLOATS];
	make_point(water[0], water_cx - water_half, -2.25f, water_cz - water_half, 0.10f, 0.42f, 0.68f, 0, 0);
	make_point(water[1], water_cx + water_half, -2.25f, water_cz - water_half, 0.10f, 0.42f, 0.68f, 8, 0);
	make_point(water[2], water_cx + water_half, -2.25f, water_cz + water_half, 0.08f, 0.34f, 0.60f, 8, 8);
	make_point(water[3], water_cx - water_half, -2.25f, water_cz + water_half, 0.08f, 0.34f, 0.60f, 0, 8);
	/* Etapa 5: a água é um plano para cima: normal (0,1,0), luz cheia. */
	for (uint32_t i = 0; i < 4; i++)
		set_normal(water[i], 0.0f, 1.0f, 0.0f);
	if (!add_quad(vc, ic, water[0], water[1], water[2], water[3]))
		return false;

	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = center_cx + dcx;
			const int32_t cz = center_cz + dcz;
			/* Terreno do chunk: grade 12x12 com areia, grama e
			 * encostas rochosas, vértices compartilhados por índice
			 * (Etapa 1). A origem do chunk é o canto (-12, -12). */
			const float ox = (float)(cx * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f;
			const float oz = (float)(cz * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f;
			const float step = (float)CHUNK_SIZE / (float)CHUNK_CELLS;
			for (uint32_t gz = 0; gz <= (uint32_t)CHUNK_CELLS; gz++) {
				for (uint32_t gx = 0; gx <= (uint32_t)CHUNK_CELLS; gx++) {
					const uint32_t i = gz * ((uint32_t)CHUNK_CELLS + 1) + gx;
					const float wx = ox + (float)gx * step;
					const float wz = oz + (float)gz * step;
					const float h = terrain_height(wx, wz);
					float r, g, b;
					terrain_colour(h, &r, &g, &b);
					make_point(chunk_grid[i], wx, h, wz, r, g, b, (float)gx / 4.0f, (float)gz / 4.0f);
					float nx, ny, nz;
					terrain_normal(wx, wz, &nx, &ny, &nz);
					set_normal(chunk_grid[i], nx, ny, nz);
				}
			}
			if (*vc + (uint32_t)CHUNK_VERTICES > SCENE_MAX_VERTICES)
				return false;
			const uint32_t terrain_base = *vc;
			for (uint32_t i = 0; i < (uint32_t)CHUNK_VERTICES; i++)
				memcpy(scene_vertices[terrain_base + i], chunk_grid[i], sizeof scene_vertices[0]);
			*vc += (uint32_t)CHUNK_VERTICES;
			for (uint32_t gz = 0; gz < (uint32_t)CHUNK_CELLS; gz++) {
				for (uint32_t gx = 0; gx < (uint32_t)CHUNK_CELLS; gx++) {
					const uint32_t a = gz * ((uint32_t)CHUNK_CELLS + 1) + gx;
					const uint32_t b = a + 1;
					const uint32_t c = a + (uint32_t)CHUNK_CELLS + 1;
					const uint32_t d = c + 1;
					/* Mesma ordem de enrolamento do original: (a, c, b) e (b, c, d). */
					if (!add_indexed_triangle(ic, terrain_base + a, terrain_base + c, terrain_base + b) ||
					    !add_indexed_triangle(ic, terrain_base + b, terrain_base + c, terrain_base + d))
						return false;
				}
			}

			/* Árvores low-poly: tronco cúbico e duas copas em camadas. */
			for (uint32_t i = 0; i < chunk_tree_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_tree_pos(cx, cz, i, &x, &z);
				const float y = terrain_height(x, z);
				if (!add_box(vc, ic, x, y + 0.65f, z, 0.18f, 0.65f, 0.18f,
				             0.34f, 0.19f, 0.08f) ||
				    !add_pyramid(vc, ic, x, y + 1.0f, z, 0.95f, 1.8f,
				                 0.08f, 0.34f, 0.12f) ||
				    !add_pyramid(vc, ic, x, y + 2.0f, z, 0.68f, 1.45f,
				                 0.10f, 0.43f, 0.14f))
					return false;
			}

			/* Pedras facetadas espalhadas pela praia e pelas encostas. */
			for (uint32_t i = 0; i < chunk_rock_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_rock_pos(cx, cz, i, &x, &z);
				const float y = terrain_height(x, z) + 0.12f;
				if (!add_pyramid(vc, ic, x, y, z, 0.42f + (i % 3) * 0.12f,
				                 0.45f + (i % 2) * 0.22f, 0.39f, 0.40f, 0.36f))
					return false;
			}

			/* Vegetação baixa: pequenos tufos verdes em posições
			 * determinísticas do chunk. */
			for (uint32_t i = 0; i < chunk_veg_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_veg_pos(cx, cz, i, &x, &z);
				const float y = terrain_height(x, z) + 0.04f;
				if (!add_pyramid(vc, ic, x, y, z, 0.16f + (i % 3) * 0.04f,
				                 0.22f + (i % 4) * 0.05f, 0.16f, 0.48f, 0.12f))
					return false;
			}
		}
	}
	return true;
}

/* Etapa 7: reconstrói a cena ao redor de um novo chunk central e
 * escreve nos buffers da GPU (alocados uma vez em make_mesh, com o
 * tamanho máximo de 12.000 vértices/índices). Só é chamada quando o
 * jogador cruza a fronteira de um chunk (ver run()). Se a construção
 * falhar, a cena antiga continua valendo — o jogo não trava. */
static bool rebuild_chunks(Island *island, int32_t cx, int32_t cz)
{
	uint32_t vc = 0, ic = 0;
	if (!build_chunk_scene(&vc, &ic, cx, cz)) {
		xsdk_log_write("chunks: rebuild around (%d, %d) failed, keeping old chunks",
			(int)cx, (int)cz);
		return false;
	}
	island->index_count = ic;
	write_gpu(island->vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->indices, scene_indices, ic * 2);
	loaded_chunk_x = cx;
	loaded_chunk_z = cz;
	chunks_loaded = true;
	xsdk_log_write("chunks: rebuilt around (%d, %d): %u vertices, %u indices",
		(int)cx, (int)cz, (unsigned)vc, (unsigned)ic);
	return true;
}

static bool make_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	/* Etapa 7: a cena inicial é os 9 chunks ao redor do chunk do
	 * spawn (0, 0) — a ilha-base, igual à da Etapa 5. */
	if (!build_chunk_scene(&vc, &ic, 0, 0))
		return false;
	island->vertices = xsdk_gpu_alloc(VERTICES_BYTES);
	island->indices = xsdk_gpu_alloc(INDICES_BYTES);
	if (!island->vertices || !island->indices) {
		xsdk_log_write("island: GPU scene allocation failed");
		return false;
	}
	island->index_count = ic;
	write_gpu(island->vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->indices, scene_indices, ic * 2);
	/* Etapa 1: log corrigido. No original, este log era emitido depois
	 * da malha do jogador e não representava a cena. Aqui vc/ic são
	 * os da cena (9 chunks ao redor do spawn). */
	xsdk_log_write("island: scene generated: %u vertices, %u indices",
		(unsigned)vc, (unsigned)ic);
	loaded_chunk_x = 0;
	loaded_chunk_z = 0;
	chunks_loaded = true;

	/* Etapa 1: T-Rex fora da malha combinada, em buffer próprio. */
	if (!make_trex_mesh(island))
		return false;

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

/* Etapa 3: buffers do HUD e estado de profundidade sem teste. */
static bool make_hud(Island *island)
{
	island->hud_vertices = xsdk_gpu_alloc(HUD_MAX_VERTICES * STRIDE_BYTES);
	island->hud_indices = xsdk_gpu_alloc(HUD_MAX_INDICES * 2);
	if (!island->hud_vertices || !island->hud_indices) {
		xsdk_log_write("hud: GPU allocation failed");
		return false;
	}
	const XsdkDepthStencil hud_depth = {
		.depth_test = false, .depth_write = false,
		.depth_compare = XSDK_COMPARE_LESS_EQUAL,
	};
	xsdk_gpu_depth_stencil_state(&island->hud_depth, &hud_depth);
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
	return make_mesh(island) && make_texture(island) && make_hud(island);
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

/* Etapa 4: rotação em torno de X, coluna-maior como rotation_y:
 * y' = c*y - s*z, z' = s*y + c*z. Ângulo positivo abaixa a frente
 * da mandíbula (que fica em +z do pivô) e balança as pernas. */
static Matrix rotation_x(float angle)
{
	const float c = cosf(angle), s = sinf(angle);
	const Matrix r = { { 1,0,0,0, 0,c,s,0, 0,-s,c,0, 0,0,0,1 } };
	return r;
}

static Matrix island_matrix(float yaw, float pitch, float player_x, float player_y, float player_z, float aspect)
{
	const float f = 1.0f / tanf(FIELD_OF_VIEW / 2.0f);
	const float fz = FAR / (NEAR - FAR);
	const Matrix perspective = { { f / aspect, 0, 0, 0, 0, f, 0, 0, 0, 0, fz, -1, 0, 0, NEAR * fz, 0 } };
	/* Câmera atrás e ACIMA do jogador: em espaço de visão a translação vertical é negativa. */
	const Matrix away = { { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, -1.15f, -CAMERA_DISTANCE, 1 } };
	const float cp = cosf(pitch), sp = sinf(pitch);
	const Matrix turn_x = { { 1, 0, 0, 0, 0, cp, sp, 0, 0, -sp, cp, 0, 0, 0, 0, 1 } };
	const float cy = cosf(yaw), sy = sinf(yaw);
	const Matrix turn_y = { { cy, 0, -sy, 0, 0, 1, 0, 0, sy, 0, cy, 0, 0, 0, 0, 1 } };
	const Matrix turned = multiply(&turn_x, &turn_y);
	const Matrix camera_offset = translation(-player_x, -player_y, -player_z);
	const Matrix camera_rotation = multiply(&turned, &camera_offset);
	const Matrix placed = multiply(&away, &camera_rotation);
	return multiply(&perspective, &placed);
}

static float stick(int16_t value)
{
	return value > STICK_DEAD_ZONE || value < -STICK_DEAD_ZONE ? value / 32768.0f : 0.0f;
}

/* Etapa 1: analógico como vetor, com magnitude preservada.
 * Antes, run() normalizava o vetor, então qualquer inclinação acima da
 * dead zone virava velocidade máxima. Agora, a direção é o vetor
 * normalizado e a magnitude é o comprimento original (limitado a 1.0),
 * então inclinar pouco anda devagar e inclinar muito anda rápido.
 * A dead zone continua por eixo, via stick(), como no original. */
static void stick_2d(int16_t raw_x, int16_t raw_y,
                     float *dir_x, float *dir_z, float *magnitude)
{
	const float x = stick(raw_x);
	const float z = stick(raw_y);
	const float length = sqrtf(x * x + z * z);
	if (length <= 0.001f) {
		*dir_x = 0.0f;
		*dir_z = 0.0f;
		*magnitude = 0.0f;
		return;
	}
	*magnitude = length > 1.0f ? 1.0f : length;
	*dir_x = x / length;
	*dir_z = z / length;
}

/* Etapa 1: colisão mínima por círculo, no plano XZ.
 * Empurra o jogador para fora do círculo, na direção radial. Se o
 * jogador estiver exatamente no centro, empurra para +X, de forma
 * determinística. Vegetação não colide. */
static void push_out_of_circle(float *px, float *pz,
                               float cx, float cz, float radius)
{
	const float dx = *px - cx;
	const float dz = *pz - cz;
	const float dist_sq = dx * dx + dz * dz;
	if (dist_sq >= radius * radius)
		return;
	if (dist_sq <= 0.000001f) {
		*px = cx + radius;
		return;
	}
	const float dist = sqrtf(dist_sq);
	const float push = radius - dist;
	*px += dx / dist * push;
	*pz += dz / dist * push;
}

/* Etapa 7: a colisão do jogador usa os nós dos 9 chunks carregados
 * ao redor do jogador, não mais as tabelas fixas globais. A vegetação
 * não colide, como antes. O T-Rex continua colidindo na posição
 * atual dele (ver trex_update). */
static void resolve_collisions(float *px, float *pz, float trex_x, float trex_z)
{
	const int32_t pcx = chunk_index_for(*px);
	const int32_t pcz = chunk_index_for(*pz);
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_tree_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_tree_pos(cx, cz, i, &x, &z);
				push_out_of_circle(px, pz, x, z, TREE_COLLISION_RADIUS);
			}
			for (uint32_t i = 0; i < chunk_rock_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_rock_pos(cx, cz, i, &x, &z);
				push_out_of_circle(px, pz, x, z, ROCK_COLLISION_RADIUS);
			}
		}
	}
	push_out_of_circle(px, pz, trex_x, trex_z, TREX_COLLISION_RADIUS);
}

/* Etapa 4: o T-Rex usa a mesma colisão por círculo com árvores e
 * pedras (não atravessa o cenário sem motivo). A vegetação não
 * colide, como para o jogador. Etapa 7: os nós são os dos chunks ao
 * redor do T-Rex — na prática, só a ilha-base, porque ele não sai
 * de perto dela (ver mudanças §4). */
static void trex_resolve_obstacles(float *tx, float *tz)
{
	const int32_t pcx = chunk_index_for(*tx);
	const int32_t pcz = chunk_index_for(*tz);
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_tree_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_tree_pos(cx, cz, i, &x, &z);
				push_out_of_circle(tx, tz, x, z, TREE_COLLISION_RADIUS);
			}
			for (uint32_t i = 0; i < chunk_rock_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_rock_pos(cx, cz, i, &x, &z);
				push_out_of_circle(tx, tz, x, z, ROCK_COLLISION_RADIUS);
			}
		}
	}
}

/* Etapa 7: clamp_player() foi REMOVIDO — era a parede em ±10 que
 * travava o jogador na ilha fixa. Sem ele, o jogador anda sem limite
 * (ver mudanças §5 sobre a precisão de float longe da origem). O
 * T-Rex também não usa mais o clamp: ele é confinado pela própria
 * máquina de estados (volta quando passa de 12 da base). */

/* Etapa 2: sobrevivência mínima e coleta. Sem HUD (Etapa 3): o retorno
 * ao jogador é só pelo log (xsdk_log_write), que o XSDK grava em
 * game:\xsdk_test.log (ver xsdk/log.h, xsdk_log_path). */

/* Tipos de item. ITEM_NONE marca slot vazio; os demais são os três
 * materiais coletáveis desta etapa. */
/* Etapa 3: itens fabricados. ITEM_AXE/SPEAR/CAMPFIRE/TORCH são os
 * resultados das receitas; nesta etapa eles só existem no inventário
 * (sem efeito no mundo ainda — ver mudanças). */
typedef enum { ITEM_NONE = 0, ITEM_WOOD = 1, ITEM_STONE = 2, ITEM_FIBER = 3,
               ITEM_AXE = 4, ITEM_SPEAR = 5, ITEM_CAMPFIRE = 6, ITEM_TORCH = 7 } ItemType;

typedef struct {
	ItemType type;
	uint32_t count;
} InventorySlot;

typedef struct {
	float health;
	float hunger;
	float thirst;
} Survival;

static const char *item_name(ItemType type)
{
	switch (type) {
	case ITEM_WOOD: return "wood";
	case ITEM_STONE: return "stone";
	case ITEM_FIBER: return "fiber";
	case ITEM_AXE: return "axe";
	case ITEM_SPEAR: return "spear";
	case ITEM_CAMPFIRE: return "campfire";
	case ITEM_TORCH: return "torch";
	default: return "none";
	}
}

static void survival_init(Survival *s)
{
	s->health = SURVIVAL_MAX;
	s->hunger = SURVIVAL_MAX;
	s->thirst = SURVIVAL_MAX;
}

static void inventory_init(InventorySlot *slots)
{
	for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
		slots[i].type = ITEM_NONE;
		slots[i].count = 0;
	}
}

static uint32_t inventory_total(const InventorySlot *slots)
{
	uint32_t total = 0;
	for (uint32_t i = 0; i < INVENTORY_SLOTS; i++)
		total += slots[i].count;
	return total;
}

static uint32_t inventory_count_of(const InventorySlot *slots, ItemType type)
{
	uint32_t total = 0;
	for (uint32_t i = 0; i < INVENTORY_SLOTS; i++)
		if (slots[i].type == type)
			total += slots[i].count;
	return total;
}

/* Empilha no slot do mesmo tipo, ou usa o primeiro slot vazio.
 * Sem limite por pilha nesta etapa. Devolve false se o inventário
 * estiver cheio (nada é consumido nesse caso). */
static bool inventory_add(InventorySlot *slots, ItemType type, uint32_t amount)
{
	for (uint32_t i = 0; i < INVENTORY_SLOTS; i++)
		if (slots[i].type == type) {
			slots[i].count += amount;
			return true;
		}
	for (uint32_t i = 0; i < INVENTORY_SLOTS; i++)
		if (slots[i].type == ITEM_NONE) {
			slots[i].type = type;
			slots[i].count = amount;
			return true;
		}
	return false;
}

/* Etapa 3: fabricação. 4 receitas com materiais já coletáveis. Os
 * custos são de design, para revisão: machado e lança são ferramentas
 * básicas, fogueira é a mais cara (3 materiais) e tocha é a barata.
 * Fabricar consome os materiais do inventário e adiciona 1 item
 * fabricado; sem material suficiente, nada é consumido. */
typedef struct {
	ItemType result;
	const char *name;
	uint32_t wood;
	uint32_t stone;
	uint32_t fiber;
} Recipe;

static const Recipe recipes[CRAFT_RECIPE_COUNT] = {
	{ ITEM_AXE, "Machado", 3, 2, 0 },
	{ ITEM_SPEAR, "Lanca", 2, 0, 3 },
	{ ITEM_CAMPFIRE, "Fogueira", 4, 2, 2 },
	{ ITEM_TORCH, "Tocha", 1, 0, 2 },
};

static bool inventory_can_craft(const InventorySlot *slots, const Recipe *recipe)
{
	return inventory_count_of(slots, ITEM_WOOD) >= recipe->wood &&
	       inventory_count_of(slots, ITEM_STONE) >= recipe->stone &&
	       inventory_count_of(slots, ITEM_FIBER) >= recipe->fiber;
}

/* Remove amount de um tipo, espalhado pelos slots se preciso.
 * Devolve false (sem remover nada) se não houver o bastante. */
static bool inventory_remove(InventorySlot *slots, ItemType type, uint32_t amount)
{
	if (inventory_count_of(slots, type) < amount)
		return false;
	uint32_t left = amount;
	for (uint32_t i = 0; i < INVENTORY_SLOTS && left > 0; i++) {
		if (slots[i].type != type)
			continue;
		const uint32_t take = slots[i].count < left ? slots[i].count : left;
		slots[i].count -= take;
		left -= take;
		if (slots[i].count == 0)
			slots[i].type = ITEM_NONE;
	}
	return left == 0;
}

static bool craft_item(InventorySlot *slots, const Recipe *recipe)
{
	if (!inventory_can_craft(slots, recipe))
		return false;
	if (!inventory_remove(slots, ITEM_WOOD, recipe->wood) ||
	    !inventory_remove(slots, ITEM_STONE, recipe->stone) ||
	    !inventory_remove(slots, ITEM_FIBER, recipe->fiber))
		return false;
	return inventory_add(slots, recipe->result, 1);
}

/* "3 madeira + 2 pedra" — só os custos maiores que zero, na ordem
 * madeira, pedra, fibra. */
static void append_cost(char *buf, uint32_t size, uint32_t *used, uint32_t amount, const char *name)
{
	if (amount == 0)
		return;
	if (*used > 0)
		strncat(buf, " + ", size - strlen(buf) - 1);
	char part[32];
	snprintf(part, sizeof part, "%u %s", (unsigned)amount, name);
	strncat(buf, part, size - strlen(buf) - 1);
	(*used)++;
}

static void craft_cost_text(const Recipe *recipe, char *buf, uint32_t size)
{
	uint32_t used = 0;
	buf[0] = '\0';
	append_cost(buf, size, &used, recipe->wood, "madeira");
	append_cost(buf, size, &used, recipe->stone, "pedra");
	append_cost(buf, size, &used, recipe->fiber, "fibra");
}

/* Queda de fome/sede por segundo (delta time). Com uma necessidade em
 * 0, a vida cai HEALTH_DRAIN_PER_SECOND por segundo; com as duas em 0,
 * cai o dobro. Devolve true quando a vida chega a 0 (morte). */
static bool survival_update(Survival *s, float dt)
{
	s->hunger -= HUNGER_DRAIN_PER_SECOND * dt;
	if (s->hunger < 0.0f) s->hunger = 0.0f;
	s->thirst -= THIRST_DRAIN_PER_SECOND * dt;
	if (s->thirst < 0.0f) s->thirst = 0.0f;
	uint32_t empty = 0;
	if (s->hunger <= 0.0f) empty++;
	if (s->thirst <= 0.0f) empty++;
	if (empty > 0) {
		s->health -= HEALTH_DRAIN_PER_SECOND * (float)empty * dt;
		if (s->health <= 0.0f) {
			s->health = 0.0f;
			return true;
		}
	}
	return false;
}

/* Etapa 5: save mínimo no HDD, pelo pacote de save do XAM
 * (xsdk/xam.h; docs/GUIDE.md, "Saves, the user and XAM's dialogs";
 * exemplo verificado em ~/xsdk/tests/save_check.c). O pacote é
 * montado como o drive save: e os dados vão para save:/ark360.sav
 * com stdio normal (fopen/fread/fwrite). O pacote pertence ao
 * usuário logado, ou a ninguém (XSDK_XAM_USER_NONE) sem perfil
 * logado; o TITLE_ID 0x41524B36 (CMakeLists.txt) separa o save
 * deste jogo dos outros. A montagem é assíncrona: save_poll olha
 * uma vez por frame (timeout 0, nunca bloqueia o loop) e o save só
 * carrega quando a montagem termina. O nome do pacote é "ark360"
 * (até 41 caracteres) e o nome de exibição é "ARK-360" (UTF-16).
 * Formato do arquivo (108 bytes): magic "ARK5", versão 1, posição
 * do jogador, vida/fome/sede e os 10 slots (tipo + quantidade).
 * Sem o pacote montado, Start só registra no log — o jogo nunca
 * trava por causa do save. Na saída, o pacote é desmontado (flush).
 * O que NÃO é salvo: posição do T-Rex (volta para a base), câmera
 * (volta ao padrão) e o estado do menu. Respawm não sobrescreve
 * o save: só Start salva. */
typedef enum { SAVE_MOUNTING = 0, SAVE_READY, SAVE_FAILED } SaveState;

static XsdkSave save_game;
static SaveState save_state = SAVE_MOUNTING;
static bool save_mounted_ok = false;
/* Resultado da montagem quando ela termina na hora (síncrona):
 * save_poll trata na primeira olhada, no mesmo caminho da
 * montagem assíncrona. ERROR_IO_INCOMPLETE = ainda sem resultado. */
static uint32_t save_mount_result = ERROR_IO_INCOMPLETE;

static const char SAVE_MAGIC[4] = { 'A', 'R', 'K', '5' };
enum { SAVE_VERSION = 1 };

typedef struct {
	char magic[4];
	uint32_t version;
	float player_x, player_z;
	float health, hunger, thirst;
	/* 10 = INVENTORY_SLOTS. Não pode usar INVENTORY_SLOTS aqui:
	 * é `static const uint32_t`, que em C não é constante de tempo
	 * de compilação e não dimensiona array em escopo de arquivo
	 * (erro da Etapa 3). O check em log_checks() garante que os
	 * dois continuam iguais. */
	uint32_t types[10];
	uint32_t counts[10];
} SaveData;

static bool save_valid(const SaveData *d)
{
	if (memcmp(d->magic, SAVE_MAGIC, sizeof SAVE_MAGIC) != 0)
		return false;
	if (d->version != SAVE_VERSION)
		return false;
	if (d->health < 0.0f || d->health > SURVIVAL_MAX ||
	    d->hunger < 0.0f || d->hunger > SURVIVAL_MAX ||
	    d->thirst < 0.0f || d->thirst > SURVIVAL_MAX)
		return false;
	/* Etapa 7: sem parede em ±10 — qualquer posição finita vale, para
	 * o save carregar onde o jogador parou, mesmo longe da base. Só
	 * NaN/infinito e valores absurdos (|x| ou |z| >= 1.000.000) são
	 * rejeitados. Saves da Etapa 5 (posição dentro de ±10) continuam
	 * carregando: o formato não mudou (108 bytes, "ARK5", versão 1). */
	if (!isfinite(d->player_x) || !isfinite(d->player_z) ||
	    fabsf(d->player_x) >= 1000000.0f || fabsf(d->player_z) >= 1000000.0f)
		return false;
	for (uint32_t i = 0; i < 10; i++) {
		if (d->types[i] > (uint32_t)ITEM_TORCH)
			return false;
		if (d->counts[i] > 9999)
			return false;
		if (d->types[i] == (uint32_t)ITEM_NONE && d->counts[i] != 0)
			return false;
	}
	return true;
}

static bool save_write(float player_x, float player_z,
                       const Survival *survival, const InventorySlot *inventory)
{
	SaveData data;
	memcpy(data.magic, SAVE_MAGIC, sizeof SAVE_MAGIC);
	data.version = SAVE_VERSION;
	data.player_x = player_x;
	data.player_z = player_z;
	data.health = survival->health;
	data.hunger = survival->hunger;
	data.thirst = survival->thirst;
	for (uint32_t i = 0; i < 10; i++) {
		data.types[i] = (uint32_t)inventory[i].type;
		data.counts[i] = inventory[i].count;
	}
	FILE *file = fopen("save:/ark360.sav", "wb");
	if (!file) {
		xsdk_log_write("save: could not open save:/ark360.sav for writing");
		return false;
	}
	const bool wrote = fwrite(&data, sizeof data, 1, file) == 1;
	const bool closed = fclose(file) == 0;
	if (!wrote || !closed) {
		xsdk_log_write("save: write failed");
		return false;
	}
	xsdk_log_write("save: saved (player %.1f, %.1f; health %.0f, hunger %.0f, thirst %.0f; %u items)",
		player_x, player_z, survival->health, survival->hunger, survival->thirst,
		(unsigned)inventory_total(inventory));
	return true;
}

static bool save_read(float *player_x, float *player_z,
                      Survival *survival, InventorySlot *inventory)
{
	FILE *file = fopen("save:/ark360.sav", "rb");
	if (!file) {
		xsdk_log_write("save: no save file yet (fresh start)");
		return false;
	}
	SaveData data;
	const size_t read = fread(&data, 1, sizeof data, file);
	const bool closed = fclose(file) == 0;
	if (read != sizeof data || !closed || !save_valid(&data)) {
		xsdk_log_write("save: save file invalid, starting fresh");
		return false;
	}
	*player_x = data.player_x;
	*player_z = data.player_z;
	survival->health = data.health;
	survival->hunger = data.hunger;
	survival->thirst = data.thirst;
	for (uint32_t i = 0; i < 10; i++) {
		inventory[i].type = (ItemType)data.types[i];
		inventory[i].count = data.counts[i];
	}
	xsdk_log_write("save: loaded (player %.1f, %.1f; health %.0f, hunger %.0f, thirst %.0f; %u items)",
		*player_x, *player_z, survival->health, survival->hunger, survival->thirst,
		(unsigned)inventory_total(inventory));
	return true;
}

/* Termino da montagem, no mesmo caminho para o caso síncrono e o
 * assíncrono. Com o pacote criado agora (CREATED) não há save para
 * ler; com ele aberto (OPENED), tenta ler save:/ark360.sav — sem
 * save ou inválido, começa do zero sem travar. */
static void save_finish_mount(uint32_t result, float *player_x, float *player_z,
                              Survival *survival, InventorySlot *inventory)
{
	if (result != ERROR_SUCCESS) {
		save_state = SAVE_FAILED;
		xsdk_log_write("save: mount failed 0x%08X, playing without save", (unsigned)result);
		return;
	}
	save_state = SAVE_READY;
	save_mounted_ok = true;
	xsdk_log_write("save: mounted (%s)",
		save_game.disposition == XSDK_SAVE_CREATED ? "created" : "opened");
	if (save_game.disposition == XSDK_SAVE_OPENED)
		(void)save_read(player_x, player_z, survival, inventory);
}

/* Uma olhada por frame na montagem (timeout 0, nunca bloqueia).
 * Chamada no começo do loop de run(), antes de qualquer uso do save. */
static void save_poll(float *player_x, float *player_z,
                      Survival *survival, InventorySlot *inventory)
{
	if (save_state != SAVE_MOUNTING)
		return;
	if (save_mount_result != ERROR_IO_INCOMPLETE) {
		const uint32_t result = save_mount_result;
		save_mount_result = ERROR_IO_INCOMPLETE;
		save_finish_mount(result, player_x, player_z, survival, inventory);
		return;
	}
	const uint32_t result = xsdk_save_wait(&save_game, 0);
	if (result == ERROR_IO_INCOMPLETE)
		return;
	save_finish_mount(result, player_x, player_z, survival, inventory);
}

/* Começa a montagem do pacote (chamada em main(), depois do present
 * abrir, como no save_check). Se terminar na hora, o resultado fica
 * guardado para o primeiro save_poll em run(). */
static void save_start_mount(void)
{
	uint32_t user = XSDK_XAM_USER_NONE;
	char gamertag[XSDK_XAM_GAMERTAG_BYTES];
	const uint32_t user_result = xsdk_xam_signed_in_user(&user, gamertag);
	if (user_result == ERROR_NO_SUCH_USER) {
		user = XSDK_XAM_USER_NONE;
		xsdk_log_write("save: nobody signed in, save belongs to no profile");
	} else if (user_result == ERROR_SUCCESS) {
		xsdk_log_write("save: signed in as '%s'", gamertag);
	} else {
		xsdk_log_write("save: could not read signed-in user 0x%08X, using no profile",
			(unsigned)user_result);
		user = XSDK_XAM_USER_NONE;
	}
	const uint32_t mounted = xsdk_save_mount(&save_game, user, "save", "ark360", u"ARK-360");
	if (mounted == ERROR_IO_PENDING) {
		save_state = SAVE_MOUNTING;
	} else {
		save_mount_result = mounted;
	}
}

/* Desmonta o pacote na saída (flush). Só chamado se a montagem
 * terminou com sucesso. Espelha o save_check: se a desmontagem
 * pender, espera no máximo 5 s; se terminar na hora, registra o
 * resultado e o flush direto. */
static void save_stop(void)
{
	if (!save_mounted_ok) {
		xsdk_log_write("save: never mounted, nothing to unmount");
		return;
	}
	const uint32_t unmounted = xsdk_save_unmount(&save_game);
	if (unmounted != ERROR_IO_PENDING) {
		xsdk_log_write("save: unmounted 0x%08X, flush 0x%08X",
			(unsigned)unmounted, (unsigned)save_game.flush_result);
		return;
	}
	for (uint32_t i = 0; i < 50; i++) {
		const uint32_t result = xsdk_save_wait(&save_game, 100);
		if (result != ERROR_IO_INCOMPLETE) {
			xsdk_log_write("save: unmounted 0x%08X, flush 0x%08X",
				(unsigned)result, (unsigned)save_game.flush_result);
			return;
		}
	}
	xsdk_log_write("save: unmount timed out after 5 s");
}

/* Etapa 5: áudio mínimo — bipes curtos gerados por código, sem
 * arquivo externo de áudio. A API é xsdk/audio.h (docs/GUIDE.md,
 * "Audio"; exemplo verificado em ~/xsdk/samples/sound/main.c): o
 * título abre um cliente do driver de áudio e alimenta com uma
 * thread própria (feeder), que espera um slot livre com
 * xsdk_audio_next_frame, preenche o frame e enfileira com
 * xsdk_audio_queue_frame. Um frame são 256 amostras de cada um dos
 * 6 canais a 48 kHz, floats big-endian por canal (no PowerPC, a
 * ordem nativa já é big-endian, então escrita direta). O pedido de
 * som vai da thread principal para o feeder por um bitmask com
 * __atomic_* (mesmo padrão do phase_step do exemplo sound): um bit
 * por som; o feeder toca um bipe por vez e descarta os que chegam
 * enquanto toca. Se xsdk_audio_open falhar, o jogo continua mudo
 * (audio_available fica false) — nunca trava por causa do áudio. */
typedef struct {
	float freq_start;
	float freq_end;
	float seconds;
} AudioBeep;

static const AudioBeep audio_beeps[] = {
	{ 880.0f, 880.0f, 0.10f },  /* coletar: bipe agudo e curto */
	{ 660.0f, 660.0f, 0.15f },  /* fabricar: bipe médio */
	{ 220.0f, 220.0f, 0.20f },  /* dano do T-Rex: bipe grave */
	{ 220.0f, 110.0f, 0.60f },  /* morte: descida grave e longa */
};
enum {
	AUDIO_BEEP_GATHER = 0,
	AUDIO_BEEP_CRAFT,
	AUDIO_BEEP_HURT,
	AUDIO_BEEP_DEATH,
	AUDIO_BEEP_COUNT,
	AUDIO_FEED_WAIT_MS = 100,
	AUDIO_FEEDER_STACK_BYTES = 64 * 1024,
	/* Tabela de seno do feeder (1024 entradas, como no exemplo). */
	AUDIO_WAVE_SAMPLES = 1024,
	AUDIO_WAVE_SHIFT = 22,
};
/* 5 s em unidades de 100 ns (negativo = relativo), como no exemplo. */
static const int64_t AUDIO_JOIN_TIMEOUT = -50000000;
static const float AUDIO_AMPLITUDE = 0.25f;

static float audio_wave[AUDIO_WAVE_SAMPLES];
/* Escrito pela thread principal, lido pelo feeder, só com __atomic_*
 * (mesmo padrão do phase_step do exemplo sound: sem volatile, a
 * atomicidade e a ordem vêm dos builtins). */
static uint32_t audio_pending;
static bool audio_available = false;
/* Só o feeder mexe: bipe tocando (-1 = nenhum), amostra atual e fase. */
static int32_t audio_active = -1;
static uint32_t audio_sample;
static uint32_t audio_phase;

static void audio_request_beep(uint32_t beep)
{
	if (!audio_available || beep >= (uint32_t)AUDIO_BEEP_COUNT)
		return;
	__atomic_fetch_or(&audio_pending, 1u << beep, __ATOMIC_RELAXED);
}

/* Preenche um frame: o bipe ativo (seno com decaimento linear) nos
 * canais da frente e no centro, mais baixo atrás, silêncio no LFE;
 * sem bipe ativo, silêncio em tudo. Todos os 6 canais são escritos
 * sempre, porque os slots são reutilizados (guia, "Audio"). */
static void audio_fill(float *frame)
{
	volatile float *const out = frame;
	uint32_t queued = __atomic_exchange_n(&audio_pending, 0, __ATOMIC_RELAXED);
	if (audio_active < 0 && queued != 0) {
		for (uint32_t i = 0; i < (uint32_t)AUDIO_BEEP_COUNT; i++) {
			if (queued & (1u << i)) {
				audio_active = (int32_t)i;
				audio_sample = 0;
				audio_phase = 0;
				break;
			}
		}
	}
	for (uint32_t sample = 0; sample < XSDK_AUDIO_FRAME_SAMPLES; sample++) {
		float value = 0.0f;
		if (audio_active >= 0) {
			const AudioBeep *beep = &audio_beeps[audio_active];
			const uint32_t total = (uint32_t)(beep->seconds * (float)XSDK_AUDIO_RATE_HZ);
			const float t = (float)audio_sample / (float)total;
			const float freq = beep->freq_start + (beep->freq_end - beep->freq_start) * t;
			audio_phase += (uint32_t)(freq / (float)XSDK_AUDIO_RATE_HZ * 4294967296.0f);
			value = AUDIO_AMPLITUDE * (1.0f - t) * audio_wave[audio_phase >> AUDIO_WAVE_SHIFT];
			audio_sample++;
			if (audio_sample >= total)
				audio_active = -1;
		}
		out[XSDK_AUDIO_FRONT_LEFT * XSDK_AUDIO_FRAME_SAMPLES + sample] = value;
		out[XSDK_AUDIO_FRONT_RIGHT * XSDK_AUDIO_FRAME_SAMPLES + sample] = value;
		out[XSDK_AUDIO_CENTER * XSDK_AUDIO_FRAME_SAMPLES + sample] = value * 0.5f;
		out[XSDK_AUDIO_LOW_FREQUENCY * XSDK_AUDIO_FRAME_SAMPLES + sample] = 0.0f;
		out[XSDK_AUDIO_BACK_LEFT * XSDK_AUDIO_FRAME_SAMPLES + sample] = value * 0.25f;
		out[XSDK_AUDIO_BACK_RIGHT * XSDK_AUDIO_FRAME_SAMPLES + sample] = value * 0.25f;
	}
}

/* A thread do título alimenta o driver, como no exemplo sound: cada
 * espera termina quando o kernel pega um frame; fecha quando
 * xsdk_audio_close faz next_frame devolver STATUS_INVALID_HANDLE. */
static uint32_t audio_feed(void *context)
{
	(void)context;
	for (;;) {
		float *frame;
		const NTSTATUS status = xsdk_audio_next_frame(AUDIO_FEED_WAIT_MS, &frame);
		if (status == STATUS_IO_TIMEOUT)
			continue;
		if (status != STATUS_SUCCESS)
			return 0;
		audio_fill(frame);
		xsdk_audio_queue_frame();
	}
}

static HANDLE audio_start(void)
{
	for (uint32_t i = 0; i < AUDIO_WAVE_SAMPLES; i++)
		audio_wave[i] = AUDIO_AMPLITUDE * sinf(2.0f * 3.14159265f * (float)i / (float)AUDIO_WAVE_SAMPLES);
	NTSTATUS status = xsdk_audio_open(0);
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("audio: xsdk_audio_open failed: 0x%08X", (unsigned)status);
		return 0;
	}
	HANDLE feeder = 0;
	status = xsdk_thread_create(&feeder, AUDIO_FEEDER_STACK_BYTES, audio_feed, NULL);
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("audio: xsdk_thread_create failed: 0x%08X", (unsigned)status);
		(void)xsdk_audio_close();
		return 0;
	}
	audio_available = true;
	return feeder;
}

static void audio_stop(HANDLE feeder)
{
	if (feeder == 0)
		return;
	XsdkAudioStats stats;
	xsdk_audio_stats(&stats);
	xsdk_log_write("audio: played %u frames, %u silent (underruns)", (unsigned)stats.played, (unsigned)stats.silent);
	const NTSTATUS status = xsdk_audio_close();
	if (!NT_SUCCESS(status))
		xsdk_log_write("audio: xsdk_audio_close failed: 0x%08X", (unsigned)status);
	const NTSTATUS joined = NtWaitForSingleObjectEx(feeder, USER_MODE, 0, &AUDIO_JOIN_TIMEOUT);
	if (joined != STATUS_SUCCESS)
		xsdk_log_write("audio: the feeder didn't end: 0x%08X", (unsigned)joined);
	(void)NtClose(feeder);
	audio_available = false;
}

/* Posição de um tufo de vegetação. Mesma fórmula determinística de
 * make_mesh(): 44 tufos, i de 0 a 43. */
static void vegetation_pos(uint32_t i, float *x, float *z)
{
	*x = -9.5f + (float)((i * 37) % 190) / 10.0f;
	*z = -9.0f + (float)((i * 61) % 180) / 10.0f;
}

/* Etapa 7: posição da vegetação de um chunk. Na ilha-base, a fórmula
 * fixa da Etapa 5 (vegetation_pos, 44 tufos); nos outros chunks com
 * ilha, o hash do chunk (9 tufos). */
static void chunk_veg_pos(int32_t cx, int32_t cz, uint32_t i, float *x, float *z)
{
	if (cx == 0 && cz == 0) {
		vegetation_pos(i, x, z);
		return;
	}
	chunk_hash_pos(cx, cz, 307u + i, 701u + i, x, z);
}

static float dist_sq(float x1, float z1, float x2, float z2)
{
	const float dx = x1 - x2;
	const float dz = z1 - z2;
	return dx * dx + dz * dz;
}

/* Encontra o nó coletável mais próximo dentro do alcance. Devolve o
 * tipo e a quantidade, ou ITEM_NONE se não houver nada ao alcance.
 * Ordem de desempate (só se dois nós estiverem à mesma distância):
 * árvores, pedras, vegetação. Etapa 7: os nós são os dos 9 chunks
 * carregados ao redor do jogador, não mais uma lista fixa global —
 * andar para outra ilha e coletar lá usa as árvores dessa ilha. Os
 * nós não se esgotam nesta etapa: a mesma árvore/pedra/tufo pode ser
 * coletada de novo após o cooldown. */
static ItemType nearest_gatherable(float px, float pz, uint32_t *amount)
{
	const int32_t pcx = chunk_index_for(px);
	const int32_t pcz = chunk_index_for(pz);
	ItemType best_type = ITEM_NONE;
	float best_dist_sq = 0.0f;
	uint32_t best_amount = 0;
	/* Três passadas (árvores, pedras, vegetação) para manter a ordem
	 * de desempate da Etapa 2 em todos os chunks. */
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_tree_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_tree_pos(cx, cz, i, &x, &z);
				const float d = dist_sq(px, pz, x, z);
				if (d <= TREE_GATHER_RADIUS * TREE_GATHER_RADIUS &&
				    (best_type == ITEM_NONE || d < best_dist_sq)) {
					best_type = ITEM_WOOD;
					best_dist_sq = d;
					best_amount = WOOD_PER_TREE;
				}
			}
		}
	}
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_rock_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_rock_pos(cx, cz, i, &x, &z);
				const float d = dist_sq(px, pz, x, z);
				if (d <= ROCK_GATHER_RADIUS * ROCK_GATHER_RADIUS &&
				    (best_type == ITEM_NONE || d < best_dist_sq)) {
					best_type = ITEM_STONE;
					best_dist_sq = d;
					best_amount = STONE_PER_ROCK;
				}
			}
		}
	}
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_veg_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_veg_pos(cx, cz, i, &x, &z);
				const float d = dist_sq(px, pz, x, z);
				if (d <= VEGETATION_GATHER_RADIUS * VEGETATION_GATHER_RADIUS &&
				    (best_type == ITEM_NONE || d < best_dist_sq)) {
					best_type = ITEM_FIBER;
					best_dist_sq = d;
					best_amount = FIBER_PER_VEGETATION;
				}
			}
		}
	}
	*amount = best_amount;
	return best_type;
}

/* Etapa 4: T-Rex como ameaça — máquina de estados, com delta time.
 * IDLE (parado) → PATROL (anda entre 3 pontos perto da base) → CHASE
 * (jogador dentro do raio de detecção) → RETURN (jogador longe demais
 * ou T-Rex longe demais da base). Os pontos de patrulha formam um
 * triângulo ao redor da base, longe de árvores e pedras (ver mudanças).
 * A animação é procedural por seno: pernas e cauda balançam andando,
 * a cabeça acompanha de leve, a mandíbula abre no ataque e o corpo
 * balança para cima e para baixo a cada passo. */

typedef enum { TREX_IDLE = 0, TREX_PATROL, TREX_CHASE, TREX_RETURN } TrexState;

typedef struct {
	float x, z;
	float facing;
	TrexState state;
	float state_time;
	uint32_t patrol_target;
	float walk_phase;
	float anim_time;
	float swing_amp;
	float jaw_open;
	float attack_cooldown;
} Trex;

/* Pontos de patrulha (x, z), ao redor da base (0, -0.2). Distâncias a
 * árvores e pedras: A (2.5, 2.0) está a 3,0 da pedra (3, 5); B (-2.5, 1.5)
 * está a 3,5 da pedra (-6, 1); C (-2.5, -3.0) está a 2,5 da pedra (0, -3)
 * — todas acima de 1,8 (raio do T-Rex 1,2 + pedra 0,6). */
static const float trex_patrol_targets[TREX_PATROL_POINTS][2] = {
	{ 2.5f, 2.0f }, { -2.5f, 1.5f }, { -2.5f, -3.0f }
};

/* Pivôs das partes, em coordenadas locais do T-Rex (origem no chão,
 * embaixo do centro do corpo). Corpo não gira (pivô na origem);
 * cabeça gira no pescoço, mandíbula atrás e em cima, cauda na base,
 * pernas no quadril. */
static const float trex_pivots[TREX_PART_COUNT][3] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 1.95f, 0.95f },
	{ 0.0f, 2.02f, 1.02f },
	{ 0.0f, 1.43f, -0.60f },
	{ -0.43f, 1.00f, -0.35f },
	{ 0.43f, 1.00f, -0.35f },
};

static void trex_init(Trex *t)
{
	t->x = TREX_X;
	t->z = TREX_Z;
	t->facing = 0.0f;
	t->state = TREX_IDLE;
	t->state_time = 0.0f;
	t->patrol_target = 0;
	t->walk_phase = 0.0f;
	t->anim_time = 0.0f;
	t->swing_amp = 0.0f;
	t->jaw_open = 0.0f;
	t->attack_cooldown = 0.0f;
}

/* Quando o jogador morre, o T-Rex volta para a base e para a patrulha. */
static void trex_reset(Trex *t)
{
	trex_init(t);
	xsdk_log_write("trex: reset to base (player died)");
}

/* Vira o facing em direção ao alvo, no máximo max_step radianos por
 * chamada, pelo caminho mais curto (volta de -pi/pi). */
static float turn_toward(float current, float target, float max_step)
{
	float diff = target - current;
	while (diff > 3.14159265f)
		diff -= 6.28318531f;
	while (diff < -3.14159265f)
		diff += 6.28318531f;
	if (diff > max_step)
		return current + max_step;
	if (diff < -max_step)
		return current - max_step;
	return target;
}

/* Anda em linha reta até (tx, tz), no máximo speed*dt. Devolve true
 * quando chegou (a menos de 0,05). */
static bool trex_step(Trex *t, float tx, float tz, float speed, float dt)
{
	const float dx = tx - t->x;
	const float dz = tz - t->z;
	const float d = sqrtf(dx * dx + dz * dz);
	if (d <= 0.05f)
		return true;
	const float step = speed * dt;
	if (step >= d) {
		t->x = tx;
		t->z = tz;
		return true;
	}
	t->x += dx / d * step;
	t->z += dz / d * step;
	return false;
}

/* Um frame da máquina de estados. Devolve true se o ataque matou o
 * jogador (a morte e o respawn continuam no run(), como na Etapa 2). */
static bool trex_update(Trex *t, float player_x, float player_z, Survival *survival, float dt)
{
	t->anim_time += dt;
	if (t->attack_cooldown > 0.0f) {
		t->attack_cooldown -= dt;
		if (t->attack_cooldown < 0.0f)
			t->attack_cooldown = 0.0f;
	}
	/* A mandíbula fecha em ~0,5 s depois do ataque. */
	if (t->jaw_open > 0.0f) {
		t->jaw_open -= dt / 0.5f;
		if (t->jaw_open < 0.0f)
			t->jaw_open = 0.0f;
	}
	const float dxp = player_x - t->x;
	const float dzp = player_z - t->z;
	const float player_dist = sqrtf(dxp * dxp + dzp * dzp);
	const float dxh = t->x - TREX_X;
	const float dzh = t->z - TREX_Z;
	const float home_dist = sqrtf(dxh * dxh + dzh * dzh);
	bool moving = false;
	float speed = 0.0f;
	bool killed = false;
	switch (t->state) {
	case TREX_IDLE:
		t->state_time += dt;
		if (player_dist <= TREX_DETECT_RADIUS) {
			t->state = TREX_CHASE;
			t->state_time = 0.0f;
			xsdk_log_write("trex: idle -> chase (player %.1f away)", player_dist);
		} else if (t->state_time >= TREX_IDLE_SECONDS) {
			t->state = TREX_PATROL;
			t->state_time = 0.0f;
			xsdk_log_write("trex: idle -> patrol (target %u)", (unsigned)t->patrol_target);
		}
		break;
	case TREX_PATROL: {
		const float tx = trex_patrol_targets[t->patrol_target][0];
		const float tz = trex_patrol_targets[t->patrol_target][1];
		if (player_dist <= TREX_DETECT_RADIUS) {
			t->state = TREX_CHASE;
			t->state_time = 0.0f;
			xsdk_log_write("trex: patrol -> chase (player %.1f away)", player_dist);
			break;
		}
		t->facing = turn_toward(t->facing, atan2f(tx - t->x, tz - t->z),
		                         TREX_TURN_PER_SECOND * dt);
		speed = TREX_PATROL_SPEED_PER_SECOND;
		moving = true;
		if (trex_step(t, tx, tz, speed, dt)) {
			t->state = TREX_IDLE;
			t->state_time = 0.0f;
			t->patrol_target = (t->patrol_target + 1) % TREX_PATROL_POINTS;
			xsdk_log_write("trex: patrol -> idle (reached target, next %u)",
				(unsigned)t->patrol_target);
		}
		break;
	}
	case TREX_CHASE:
		if (player_dist > TREX_LOSE_RADIUS || home_dist > TREX_MAX_HOME_DIST) {
			t->state = TREX_RETURN;
			t->state_time = 0.0f;
			xsdk_log_write("trex: chase -> return (player %.1f away, home %.1f)",
				player_dist, home_dist);
			break;
		}
		t->facing = turn_toward(t->facing, atan2f(dxp, dzp),
		                         TREX_TURN_PER_SECOND * dt);
		speed = TREX_CHASE_SPEED_PER_SECOND;
		moving = true;
		trex_step(t, player_x, player_z, speed, dt);
		if (player_dist <= TREX_ATTACK_RADIUS && t->attack_cooldown <= 0.0f) {
			survival->health -= TREX_ATTACK_DAMAGE;
			if (survival->health < 0.0f)
				survival->health = 0.0f;
			t->attack_cooldown = TREX_ATTACK_COOLDOWN_SECONDS;
			t->jaw_open = 1.0f;
			/* Etapa 5: bipe grave no ataque. */
			audio_request_beep(AUDIO_BEEP_HURT);
			xsdk_log_write("trex: attack! -%.0f health (%.0f left)",
				TREX_ATTACK_DAMAGE, survival->health);
			killed = survival->health <= 0.0f;
		}
		break;
	case TREX_RETURN:
		if (home_dist <= 0.3f) {
			t->x = TREX_X;
			t->z = TREX_Z;
			t->state = TREX_IDLE;
			t->state_time = 0.0f;
			xsdk_log_write("trex: return -> idle (back at base)");
			break;
		}
		if (player_dist <= TREX_DETECT_RADIUS && home_dist <= TREX_MAX_HOME_DIST) {
			t->state = TREX_CHASE;
			t->state_time = 0.0f;
			xsdk_log_write("trex: return -> chase (player %.1f away)", player_dist);
			break;
		}
		t->facing = turn_toward(t->facing, atan2f(-dxh, -dzh),
		                         TREX_TURN_PER_SECOND * dt);
		speed = TREX_RETURN_SPEED_PER_SECOND;
		moving = true;
		trex_step(t, TREX_X, TREX_Z, speed, dt);
		break;
	}
	/* O T-Rex não atravessa árvores nem pedras: mesma colisão por
	 * círculo da Etapa 1, nos chunks ao redor dele. Etapa 7: sem
	 * clamp em ±10 — ele é confinado pela máquina de estados. */
	trex_resolve_obstacles(&t->x, &t->z);
	/* Animação: a amplitude vai a 1 andando e a 0 parado (suave);
	 * a fase do passo só avança andando. */
	const float target_amp = moving ? 1.0f : 0.0f;
	t->swing_amp += (target_amp - t->swing_amp) * dt * 4.0f;
	if (t->swing_amp < 0.0f)
		t->swing_amp = 0.0f;
	if (t->swing_amp > 1.0f)
		t->swing_amp = 1.0f;
	if (moving)
		t->walk_phase += dt * speed * TREX_WALK_CYCLE;
	return killed;
}

/* Matriz de uma parte do T-Rex: vista vezes mundo (posição + facing)
 * vezes a rotação da parte em torno do seu pivô. As translações ficam
 * em variáveis locais: nunca `&translation(...)` sobre valor retornado
 * (erro da Etapa 1). */
static Matrix trex_part_matrix(const Matrix *view, const Matrix *world,
                               const float *pivot, const Matrix *anim)
{
	const Matrix to_pivot = translation(pivot[0], pivot[1], pivot[2]);
	const Matrix from_pivot = translation(-pivot[0], -pivot[1], -pivot[2]);
	const Matrix rotated = multiply(anim, &from_pivot);
	const Matrix local = multiply(&to_pivot, &rotated);
	const Matrix model = multiply(world, &local);
	return multiply(view, &model);
}

/* Etapa 3: HUD desenhado com o que já existe no jogo.
 * Barras e painel são quads de cor sólida no pipeline atual
 * (mesmo shader/literals/textura da cena, com matriz ortográfica
 * própria: x de 0..width vira -1..1, y de 0..height vira 1..-1, para
 * o canto superior esquerdo da tela ser (0, 0) como no texto).
 * Rótulos e números usam xsdk_text_draw (fonte 10x20, célula
 * 10x20 * escala 1). O texto é desenhado por cima dos quads, entre
 * o set_target e o resolve, como no exemplo do guia do XSDK
 * (docs/GUIDE.md, "Text on screen"). xsdk_text_draw deixa os
 * shaders de texto ativos, mas draw() reconfigura os da cena no
 * próximo frame, então não há estado vazando entre frames. */
static float hud_vertices[HUD_MAX_VERTICES][VERTEX_FLOATS];
static uint16_t hud_indices[HUD_MAX_INDICES];

static bool hud_add_triangle(uint32_t *vertex_count, uint32_t *index_count,
                             const float *a, const float *b, const float *c)
{
	if (*vertex_count + 3 > HUD_MAX_VERTICES || *index_count + 3 > HUD_MAX_INDICES)
		return false;
	const float *points[3] = { a, b, c };
	for (uint32_t p = 0; p < 3; p++) {
		memcpy(hud_vertices[*vertex_count], points[p], sizeof hud_vertices[0]);
		hud_indices[*index_count] = (uint16_t)*vertex_count;
		(*vertex_count)++;
		(*index_count)++;
	}
	return true;
}

static bool hud_add_quad(uint32_t *vc, uint32_t *ic,
                         const float *a, const float *b, const float *c, const float *d)
{
	return hud_add_triangle(vc, ic, a, b, c) && hud_add_triangle(vc, ic, a, c, d);
}

/* Retângulo de cor sólida em coordenadas de tela (pixels, origem no
 * canto superior esquerdo). z = 0 e profundidade desligada no draw. */
static bool hud_rect(uint32_t *vc, uint32_t *ic, float x, float y, float w, float h,
                     float r, float g, float b)
{
	float p[4][VERTEX_FLOATS];
	make_point(p[0], x, y, 0, r, g, b, 0, 0);
	make_point(p[1], x + w, y, 0, r, g, b, 0, 0);
	make_point(p[2], x + w, y + h, 0, r, g, b, 0, 0);
	make_point(p[3], x, y + h, 0, r, g, b, 0, 0);
	/* Etapa 5: o HUD usa o mesmo shader da cena, então os quads
	 * também precisam de normal. A normal é a direção da luz: o
	 * produto escalar dá 1 e o HUD fica com brilho cheio, sem
	 * escurecer com a luz direcional. */
	for (uint32_t i = 0; i < 4; i++)
		set_normal(p[i], LIGHT_DIR_X, LIGHT_DIR_Y, LIGHT_DIR_Z);
	return hud_add_quad(vc, ic, p[0], p[1], p[2], p[3]);
}

static Matrix ortho_matrix(float width, float height)
{
	const float sx = 2.0f / width;
	const float sy = -2.0f / height;
	/* Coluna-maior, como as outras matrizes: NDCx = sx*x - 1,
	 * NDCy = sy*y + 1, NDCz = z. */
	const Matrix m = { { sx, 0, 0, 0, 0, sy, 0, 0, 0, 0, 1, 0, -1, 1, 0, 1 } };
	return m;
}

static void draw_hud(const Island *island, const Survival *survival,
                     const InventorySlot *inventory, bool craft_menu_open,
                     uint32_t selected_recipe, const char *craft_status,
                     bool craft_last_ok, uint32_t width, uint32_t height)
{
	uint32_t vc = 0, ic = 0;
	/* Barras: fundo escuro + preenchimento proporcional ao valor. */
	const float values[3] = { survival->health, survival->hunger, survival->thirst };
	const float colors[3][3] = {
		{ 0.85f, 0.16f, 0.16f },  /* vida: vermelho */
		{ 0.92f, 0.55f, 0.10f },  /* fome: laranja */
		{ 0.15f, 0.45f, 0.90f },  /* sede: azul */
	};
	for (uint32_t i = 0; i < 3; i++) {
		const float hud_x = fmaxf(HUD_BAR_X, (float)width * 0.05f);
		const float hud_y = fmaxf(HUD_BAR_X, (float)height * 0.05f);
		const float y = hud_y + HUD_BAR_GAP * (float)i + 3.0f;
		if (!hud_rect(&vc, &ic, hud_x, y, HUD_BAR_WIDTH, HUD_BAR_HEIGHT,
		              0.10f, 0.10f, 0.10f))
			break;
		const float fill = values[i] / SURVIVAL_MAX * HUD_BAR_WIDTH;
		if (fill > 0.5f &&
		    !hud_rect(&vc, &ic, hud_x, y, fill, HUD_BAR_HEIGHT,
		              colors[i][0], colors[i][1], colors[i][2]))
			break;
	}
	/* Menu de fabricação: painel central + destaque na receita escolhida. */
	float panel_x = 0.0f, panel_y = 0.0f;
	if (craft_menu_open) {
		panel_x = ((float)width - 500.0f) / 2.0f;
		panel_y = ((float)height - 380.0f) / 2.0f;
		hud_rect(&vc, &ic, panel_x, panel_y, 500.0f, 380.0f, 0.08f, 0.08f, 0.10f);
		hud_rect(&vc, &ic, panel_x + 20.0f, panel_y + 52.0f + 56.0f * (float)selected_recipe,
		         460.0f, 48.0f, 0.25f, 0.35f, 0.55f);
	}
	if (vc > 0) {
		write_gpu(island->hud_vertices, hud_vertices, vc * STRIDE_BYTES);
		write_gpu(island->hud_indices, hud_indices, ic * 2);
		xsdk_gpu_set_shaders(&island->vertex, &island->pixel);
		xsdk_built_shader_set_literals(&cube_vert);
		xsdk_built_shader_set_literals(&cube_frag);
		xsdk_gpu_set_texture(CUBE_FRAG_SAMPLER_0_0, &island->texture, &island->sampler);
		const Matrix ortho = ortho_matrix((float)width, (float)height);
		xsdk_gpu_set_vertex_constants(CUBE_VERT_PUSH, ortho.m, CUBE_VERT_PUSH_REGISTERS);
		xsdk_gpu_set_depth_stencil(&island->hud_depth);
		xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->hud_vertices),
		                      HUD_MAX_VERTICES * STRIDE_BYTES);
		xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST,
		                      xsdk_gpu_address(island->hud_indices), ic, false);
	}
	if (!island->text_available)
		return;
	/* Rótulos e números (texto real do XSDK, escala 1, célula 10x20).
	 * Sem acentos nos rótulos, para não depender de glifo fora do ASCII. */
	char line[128];
	const char *labels[3] = { "VIDA", "FOME", "SEDE" };
	for (uint32_t i = 0; i < 3; i++) {
		const int32_t hud_x = (int32_t)fmaxf(HUD_BAR_X, (float)width * 0.05f);
		const int32_t y = (int32_t)(fmaxf(HUD_BAR_X, (float)height * 0.05f) + HUD_BAR_GAP * (float)i);
		xsdk_text_draw(hud_x, y, 1, 0xFFFFFFFF, labels[i]);
		snprintf(line, sizeof line, "%.0f", values[i]);
		xsdk_text_draw(hud_x + 220, y, 1, 0xFFFFFFFF, line);
	}
	snprintf(line, sizeof line, "Madeira %u  Pedra %u  Fibra %u",
		(unsigned)inventory_count_of(inventory, ITEM_WOOD),
		(unsigned)inventory_count_of(inventory, ITEM_STONE),
		(unsigned)inventory_count_of(inventory, ITEM_FIBER));
	uint32_t text_w = 0, text_h = 0;
	xsdk_text_measure(line, 1, &text_w, &text_h);
	xsdk_text_draw((int32_t)width - (int32_t)fmaxf(32.0f, (float)width * 0.05f) - (int32_t)text_w,
		(int32_t)fmaxf(24.0f, (float)height * 0.05f), 1, 0xFFFFFFFF, line);
	snprintf(line, sizeof line, "Machado %u  Lanca %u  Fogueira %u  Tocha %u",
		(unsigned)inventory_count_of(inventory, ITEM_AXE),
		(unsigned)inventory_count_of(inventory, ITEM_SPEAR),
		(unsigned)inventory_count_of(inventory, ITEM_CAMPFIRE),
		(unsigned)inventory_count_of(inventory, ITEM_TORCH));
	xsdk_text_measure(line, 1, &text_w, &text_h);
	xsdk_text_draw((int32_t)width - (int32_t)fmaxf(32.0f, (float)width * 0.05f) - (int32_t)text_w,
		(int32_t)fmaxf(24.0f, (float)height * 0.05f) + 24, 1, 0xFFFFFFFF, line);
	if (craft_menu_open) {
		const int32_t px = (int32_t)panel_x, py = (int32_t)panel_y;
		xsdk_text_draw(px + 20, py + 20, 1, 0xFFFFFFFF, "FABRICACAO");
		for (uint32_t i = 0; i < CRAFT_RECIPE_COUNT; i++) {
			char cost[64];
			craft_cost_text(&recipes[i], cost, sizeof cost);
			snprintf(line, sizeof line, "%s %s: %s",
				i == selected_recipe ? ">" : " ", recipes[i].name, cost);
			xsdk_text_draw(px + 20, py + 60 + (int32_t)(56 * i), 1,
				i == selected_recipe ? 0xFFFFFF00 : 0xFFFFFFFF, line);
		}
		xsdk_text_draw(px + 20, py + 300, 1, 0xFFFFFFFF,
			"Y fechar  Cima/Baixo escolher  A fabricar  B fechar");
		if (craft_status[0] != '\0')
			xsdk_text_draw(px + 20, py + 330, 1,
				craft_last_ok ? 0xFF7FFF7F : 0xFFFF8080, craft_status);
	}
}

static void draw(const Island *island, const Matrix *matrix, const Matrix *trex_matrices, const Matrix *player_matrix, uint32_t address, uint32_t width, uint32_t height,
               const Survival *survival, const InventorySlot *inventory, bool craft_menu_open,
               uint32_t selected_recipe, const char *craft_status, bool craft_last_ok)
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
	/* Etapa 4: um draw por parte do T-Rex, cada uma com sua matriz
	 * de modelo e seus buffers próprios. */
	for (uint32_t p = 0; p < TREX_PART_COUNT; p++) {
		xsdk_gpu_set_vertex_constants(CUBE_VERT_PUSH, trex_matrices[p].m, CUBE_VERT_PUSH_REGISTERS);
		xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->trex_part_vertices[p]), TREX_PART_MAX_VERTICES * STRIDE_BYTES);
		xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->trex_part_indices[p]), island->trex_part_index_count[p], false);
	}
	xsdk_gpu_set_vertex_constants(CUBE_VERT_PUSH, player_matrix->m, CUBE_VERT_PUSH_REGISTERS);
	xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->player_vertices), 512 * STRIDE_BYTES);
	xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->player_indices), island->player_index_count, false);
	/* Etapa 3: HUD por cima da cena, antes do resolve. */
	draw_hud(island, survival, inventory, craft_menu_open, selected_recipe,
	         craft_status, craft_last_ok, width, height);
	xsdk_gpu_resolve(address, width, height, CLEAR_ARGB);
}

static void run(Island *island, uint32_t width, uint32_t height)
{
	float camera_yaw = 0.0f;
	float camera_pitch = 0.48f;
	float player_x = SPAWN_X, player_z = SPAWN_Z;
	float player_heading = 0.0f;
	/* Etapa 4: estado do T-Rex (posição, estado, animação). A altura
	 * do chão agora é amostrada por frame na posição atual dele. */
	Trex trex;
	trex_init(&trex);
	/* Etapa 2: estado de sobrevivência e inventário, sem alocação
	 * dinâmica. O retorno ao jogador é só pelo log (sem HUD, Etapa 3). */
	Survival survival;
	InventorySlot inventory[INVENTORY_SLOTS];
	survival_init(&survival);
	inventory_init(inventory);
	bool prev_a_pressed = false;
	float gather_cooldown = 0.0f;
	/* Etapa 3: menu de fabricação. Y abre/fecha, B fecha, D-pad
	 * cima/baixo escolhe a receita, A fabrica com o menu aberto.
	 * Símbolos verificados em ~/xsdk/include/xsdk/kernel.h: Y = 0x8000
	 * (L118), B = 0x2000 (L116), DPAD_UP = 0x0001 e DPAD_DOWN = 0x0002
	 * (L104-105), no mesmo enum do INPUT_GAMEPAD_A. */
	bool craft_menu_open = false;
	uint32_t selected_recipe = 0;
	bool prev_y_pressed = false, prev_b_pressed = false;
	bool prev_up_pressed = false, prev_down_pressed = false;
	/* Etapa 5: Start salva o jogo (por borda, como os outros botões). */
	bool prev_start_pressed = false;
	/* Etapa 7: aviso único quando o jogador passa de 4096 unidades da
	 * origem — a partir daí a precisão do float de 32 bits começa a
	 * degradar (ver mudanças §5). Não é uma parede: só um log. */
	bool far_warned = false;
	char craft_status[64] = "";
	bool craft_last_ok = false;
	xsdk_log_write("survival: health %.0f, hunger %.0f, thirst %.0f; inventory %u slots",
		survival.health, survival.hunger, survival.thirst,
		(unsigned)INVENTORY_SLOTS);
	/* Etapa 1: delta time com clock_gettime(CLOCK_MONOTONIC), API POSIX
	 * documentada no guia do XSDK (docs/GUIDE.md, exemplo de tempo de
	 * frame em "Text", e lista POSIX com clock_gettime/clock_getres).
	 * Não é uma função inventada do XSDK. Se clock_gettime falhar, o
	 * fallback explícito é 1/60 s, e o próximo frame tenta de novo. */
	uint64_t last_us = 0;
	bool first_frame = true;
	for (;;) {
		/* Etapa 5: uma olhada por frame na montagem do save; quando
		 * termina com sucesso, carrega o save se ele existir. */
		save_poll(&player_x, &player_z, &survival, inventory);
		float dt = 1.0f / 60.0f;
		struct timespec now_ts;
		if (clock_gettime(CLOCK_MONOTONIC, &now_ts) == 0) {
			const uint64_t now_us = (uint64_t)now_ts.tv_sec * 1000000ULL +
				(uint64_t)(now_ts.tv_nsec / 1000);
			if (!first_frame) {
				dt = (float)(now_us - last_us) / 1000000.0f;
				if (dt < 0.0f) dt = 0.0f;
				if (dt > 0.1f) dt = 0.1f;
			}
			last_us = now_us;
			first_frame = false;
		}

		INPUT_STATE input = { 0 };
		if (XamInputGetState(0, 0, &input) == ERROR_SUCCESS &&
			(input.gamepad.buttons & INPUT_GAMEPAD_BACK))
			break;

		/* Etapa 3: botões do menu de fabricação, todos por borda
		 * (apertar, não segurar). Y alterna o menu, B fecha. */
		const bool y_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_Y) != 0;
		const bool y_just_pressed = y_pressed && !prev_y_pressed;
		prev_y_pressed = y_pressed;
		const bool b_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_B) != 0;
		const bool b_just_pressed = b_pressed && !prev_b_pressed;
		prev_b_pressed = b_pressed;
		const bool up_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_DPAD_UP) != 0;
		const bool up_just_pressed = up_pressed && !prev_up_pressed;
		prev_up_pressed = up_pressed;
		const bool down_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_DPAD_DOWN) != 0;
		const bool down_just_pressed = down_pressed && !prev_down_pressed;
		prev_down_pressed = down_pressed;
		if (y_just_pressed) {
			craft_menu_open = !craft_menu_open;
			if (craft_menu_open) {
				craft_status[0] = '\0';
				xsdk_log_write("craft: menu opened");
			} else {
				xsdk_log_write("craft: menu closed");
			}
		}
		if (b_just_pressed && craft_menu_open) {
			craft_menu_open = false;
			xsdk_log_write("craft: menu closed");
		}
		/* Etapa 5: Start salva o jogo no pacote do XAM (só com o
		 * save pronto; antes disso, só registra no log). Funciona
		 * com o menu aberto ou fechado. INPUT_GAMEPAD_START = 0x0010,
		 * verificado em ~/xsdk/include/xsdk/kernel.h:108. */
		const bool start_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_START) != 0;
		const bool start_just_pressed = start_pressed && !prev_start_pressed;
		prev_start_pressed = start_pressed;
		if (start_just_pressed) {
			if (save_state == SAVE_READY) {
				(void)save_write(player_x, player_z, &survival, inventory);
			} else {
				xsdk_log_write("save: Start pressed but save is not ready yet");
			}
		}
		if (craft_menu_open) {
			if (up_just_pressed)
				selected_recipe = (selected_recipe + CRAFT_RECIPE_COUNT - 1) % CRAFT_RECIPE_COUNT;
			if (down_just_pressed)
				selected_recipe = (selected_recipe + 1) % CRAFT_RECIPE_COUNT;
		}

		/* Etapa 3: com o menu aberto o jogador fica parado (sem
		 * movimento, sem câmera e sem coleta) — o menu é modal —,
		 * mas a sobrevivência continua caindo. Decisão de design,
		 * para revisão. */
		if (!craft_menu_open) {
		// Analógico direito controla a câmera; esquerdo movimenta o sobrevivente.
		camera_yaw += TURN_PER_SECOND * stick(input.gamepad.thumb_rx) * dt;
		camera_pitch -= TURN_PER_SECOND * stick(input.gamepad.thumb_ry) * dt;
		if (camera_pitch < 0.20f) camera_pitch = 0.20f;
		if (camera_pitch > 0.95f) camera_pitch = 0.95f;

		float dir_x = 0.0f, dir_z = 0.0f, magnitude = 0.0f;
		stick_2d(input.gamepad.thumb_lx, input.gamepad.thumb_ly,
			&dir_x, &dir_z, &magnitude);
		if (magnitude > 0.001f) {
			const float world_x = dir_x * cosf(camera_yaw) + dir_z * sinf(camera_yaw);
			const float world_z = -dir_x * sinf(camera_yaw) + dir_z * cosf(camera_yaw);
			player_x += world_x * magnitude * PLAYER_SPEED_PER_SECOND * dt;
			player_z += world_z * magnitude * PLAYER_SPEED_PER_SECOND * dt;
			player_heading = atan2f(world_x, world_z);
		}
		/* Etapa 7: sem clamp — o jogador anda sem parede. */
		resolve_collisions(&player_x, &player_z, trex.x, trex.z);
		} /* fim do !craft_menu_open */

		/* Etapa 4: o T-Rex anda/persegue/ataca com delta time. Com o
		 * menu aberto ele fica parado (como o jogador), para o jogador
		 * não morrer sem poder fugir enquanto fabrica. Decisão de
		 * design, para revisão. */
		bool trex_killed = false;
		if (!craft_menu_open) {
			trex_killed = trex_update(&trex, player_x, player_z, &survival, dt);
			/* A posição do T-Rex mudou: resolve de novo a colisão
			 * do jogador com ele, na posição atual. */
			resolve_collisions(&player_x, &player_z, trex.x, trex.z);
		}

		/* Etapa 2: fome/sede caem por segundo (delta time); com uma
		 * zerada, a vida cai. Morte = respawn no ponto inicial, com
		 * vida/fome/sede restauradas e o INVENTÁRIO MANTIDO (regra
		 * simples desta etapa, para revisão do ChatGPT). */
		if (trex_killed || survival_update(&survival, dt)) {
			/* Etapa 5: som grave e longo na morte. O save NÃO é
			 * sobrescrito aqui: só Start salva. */
			audio_request_beep(AUDIO_BEEP_DEATH);
			xsdk_log_write("survival: died (health 0, hunger %.0f, thirst %.0f)",
				survival.hunger, survival.thirst);
			survival_init(&survival);
			player_x = SPAWN_X;
			player_z = SPAWN_Z;
			player_heading = 0.0f;
			camera_yaw = 0.0f;
			camera_pitch = 0.48f;
			gather_cooldown = 0.0f;
			xsdk_log_write("survival: respawn at (%.1f, %.1f); inventory kept (%u items)",
				player_x, player_z, (unsigned)inventory_total(inventory));
			/* Etapa 4: na morte (por fome, sede ou T-Rex), o T-Rex
			 * volta para a base e para a patrulha. */
			trex_reset(&trex);
		}

		/* Etapa 2: coleta com botão A. Só a borda do botão coleta
		 * (apertar, não segurar), e o cooldown impede coletar tudo
		 * num frame só. INPUT_GAMEPAD_A = 0x1000, verificado em
		 * ~/xsdk/include/xsdk/kernel.h:115. */
		const bool a_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_A) != 0;
		const bool a_just_pressed = a_pressed && !prev_a_pressed;
		prev_a_pressed = a_pressed;
		if (gather_cooldown > 0.0f) {
			gather_cooldown -= dt;
			if (gather_cooldown < 0.0f) gather_cooldown = 0.0f;
		}
		/* Etapa 3: com o menu aberto, A fabrica a receita escolhida;
		 * com o menu fechado, A coleta (Etapa 2). */
		if (a_just_pressed && craft_menu_open) {
			const Recipe *recipe = &recipes[selected_recipe];
			if (craft_item(inventory, recipe)) {
				snprintf(craft_status, sizeof craft_status, "Fabricado: %s", recipe->name);
				craft_last_ok = true;
				/* Etapa 5: bipe médio ao fabricar. */
				audio_request_beep(AUDIO_BEEP_CRAFT);
				xsdk_log_write("craft: made %s", item_name(recipe->result));
			} else {
				snprintf(craft_status, sizeof craft_status, "Falta material: %s", recipe->name);
				craft_last_ok = false;
				xsdk_log_write("craft: not enough material for %s", recipe->name);
			}
		}
		if (a_just_pressed && !craft_menu_open && gather_cooldown <= 0.0f) {
			uint32_t amount = 0;
			const ItemType gathered = nearest_gatherable(player_x, player_z, &amount);
			if (gathered != ITEM_NONE) {
				/* Etapa 5: efeito das ferramentas fabricadas.
				 * Machado: +1 madeira por árvore. Lança: +1 fibra
				 * por vegetação. As ferramentas ficam no inventário
				 * (não são consumidas ao usar). Fogueira e tocha
				 * não têm efeito no mundo nesta etapa. */
				uint32_t bonus = 0;
				if (gathered == ITEM_WOOD && inventory_count_of(inventory, ITEM_AXE) > 0)
					bonus = 1;
				if (gathered == ITEM_FIBER && inventory_count_of(inventory, ITEM_SPEAR) > 0)
					bonus = 1;
				const uint32_t total_amount = amount + bonus;
				if (inventory_add(inventory, gathered, total_amount)) {
					/* Etapa 5: bipe agudo e curto ao coletar. */
					audio_request_beep(AUDIO_BEEP_GATHER);
					xsdk_log_write("gather: +%u %s (total %u)%s",
						(unsigned)total_amount, item_name(gathered),
						(unsigned)inventory_count_of(inventory, gathered),
						bonus > 0 ? " [tool +1]" : "");
					gather_cooldown = GATHER_COOLDOWN_SECONDS;
				} else {
					xsdk_log_write("gather: inventory full, could not take %u %s",
						(unsigned)total_amount, item_name(gathered));
				}
			}
		}

		/* Etapa 7: streaming de chunks — quando o jogador cruza a
		 * fronteira de um chunk, reconstrói os 9 chunks ao redor do
		 * novo chunk central. Só acontece na travessia (a 5,1 u/s, no
		 * máximo uma vez a cada ~4,7 s em linha reta); nos outros
		 * frames o custo é só o cálculo do chunk atual. Se o rebuild
		 * falhar, a cena antiga continua valendo (ver rebuild_chunks).
		 * O T-Rex não é afetado: ele fica na ilha-base. */
		{
			const int32_t pcx = chunk_index_for(player_x);
			const int32_t pcz = chunk_index_for(player_z);
			if (!chunks_loaded || pcx != loaded_chunk_x || pcz != loaded_chunk_z) {
				if (!rebuild_chunks(island, pcx, pcz))
					xsdk_log_write("chunks: rebuild failed, keeping old chunks");
			}
		}
		if (!far_warned &&
		    (player_x > 4096.0f || player_x < -4096.0f ||
		     player_z > 4096.0f || player_z < -4096.0f)) {
			far_warned = true;
			xsdk_log_write("world: far from origin (|x| or |z| > 4096), float precision degrades");
		}

		const float ground = terrain_height(player_x, player_z);
		const Matrix view = island_matrix(camera_yaw, camera_pitch, player_x, ground, player_z,
			(float)width / (float)height);
		/* Etapa 4: matrizes das 6 partes do T-Rex. O mundo do T-Rex
		 * é translação (posição atual + balanço do corpo) vezes a
		 * rotação do facing; cada parte gira em torno do seu pivô. */
		const float trex_ground = terrain_height(trex.x, trex.z);
		const float trex_bob = trex.swing_amp * fabsf(sinf(trex.walk_phase)) * 0.06f;
		const Matrix trex_translation = translation(trex.x, trex_ground + trex_bob, trex.z);
		const Matrix trex_facing = rotation_y(trex.facing);
		const Matrix trex_world = multiply(&trex_translation, &trex_facing);
		const float tail_sway = trex.swing_amp > 0.01f
			? sinf(trex.walk_phase) * TREX_TAIL_SWING
			: sinf(trex.anim_time * 1.2f) * 0.06f;
		const float leg_swing = sinf(trex.walk_phase) * TREX_LEG_SWING * trex.swing_amp;
		const float head_yaw = sinf(trex.walk_phase * 0.5f) * 0.08f * trex.swing_amp;
		const float jaw_angle = trex.jaw_open * TREX_JAW_OPEN_ANGLE;
		const Matrix trex_rot_body = rotation_y(0.0f);
		const Matrix trex_rot_head = rotation_y(head_yaw);
		const Matrix trex_rot_jaw = rotation_x(jaw_angle);
		const Matrix trex_rot_tail = rotation_y(tail_sway);
		const Matrix trex_rot_leg_left = rotation_x(leg_swing);
		const Matrix trex_rot_leg_right = rotation_x(-leg_swing);
		const Matrix trex_rots[TREX_PART_COUNT] = {
			trex_rot_body, trex_rot_head, trex_rot_jaw,
			trex_rot_tail, trex_rot_leg_left, trex_rot_leg_right,
		};
		Matrix trex_matrices[TREX_PART_COUNT];
		for (uint32_t p = 0; p < TREX_PART_COUNT; p++)
			trex_matrices[p] = trex_part_matrix(&view, &trex_world, trex_pivots[p], &trex_rots[p]);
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
		draw(island, &view, trex_matrices, &player_matrix, address, width, height,
		     &survival, inventory, craft_menu_open, selected_recipe,
		     craft_status, craft_last_ok);
		xsdk_present_end();
	}
}

int main(void)
{
	xsdk_log_write("ARK-360: third-person survival prototype; infinite map (chunks), left stick moves, right stick camera, A gathers, Y craft menu, Start saves, T-Rex hunts, Back exits");
	const NTSTATUS splash = xsdk_splash_show(SPLASH_MS);
	if (!NT_SUCCESS(splash))
		xsdk_log_write("island: splash failed: 0x%08X", (unsigned)splash);
	NTSTATUS status = xsdk_gpu_open();
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("island: GPU open failed: 0x%08X", (unsigned)status);
		return 1;
	}
	static Island island;
	/* Etapa 3: API de texto do XSDK (xsdk/text.h). Abre depois do
	 * GPU e fecha antes do GPU fechar (text.h). Se falhar, o jogo
	 * continua só com as barras do HUD, sem rótulos/números. */
	island.text_available = false;
	if (NT_SUCCESS(xsdk_text_open())) {
		island.text_available = true;
	} else {
		xsdk_log_write("hud: xsdk_text_open failed, bars only");
	}
	if (!make_island(&island))
		return 1;
	uint32_t width = 0, height = 0;
	status = xsdk_present_open(XSDK_DISPLAY_720P, BUFFERS, SWAP_INTERVAL, &width, &height);
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("island: present open failed: 0x%08X", (unsigned)status);
		return 1;
	}
	/* Etapa 5: áudio mínimo (feeder próprio; se falhar, o jogo
	 * continua mudo) e montagem do pacote de save (assíncrona; o
	 * load acontece no primeiro save_poll em run()). */
	HANDLE audio_feeder = audio_start();
	save_start_mount();
	run(&island, width, height);
	/* Etapa 5: parar o áudio (espera o feeder terminar) e desmontar
	 * o save (flush) antes de fechar o GPU. */
	audio_stop(audio_feeder);
	save_stop();
	xsdk_present_close();
	xsdk_texture_free(&island.texture);
	if (island.text_available)
		xsdk_text_close();
	xsdk_gpu_free(island.hud_indices);
	xsdk_gpu_free(island.hud_vertices);
	/* Etapa 4: um par de buffers por parte do T-Rex. */
	for (uint32_t p = 0; p < TREX_PART_COUNT; p++) {
		xsdk_gpu_free(island.trex_part_indices[p]);
		xsdk_gpu_free(island.trex_part_vertices[p]);
	}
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
	check("island: chunk terrain grid fits 16-bit indices", CHUNK_VERTICES < 65536);
	check("island: chunk terrain has non-empty triangle geometry", CHUNK_INDICES > 0);
	check("island: scene buffers fit 16-bit indices", SCENE_MAX_VERTICES < 65536);
	check("trex: trex part buffers fit 16-bit indices", TREX_PART_MAX_VERTICES < 65536);
	/* Etapa 4: 6 partes animadas, perseguição mais lenta que o
	 * jogador (dá para fugir) e perda maior que detecção. */
	check("trex: 6 animated parts", TREX_PART_COUNT == 6);
	check("trex: chase is slower than the player", TREX_CHASE_SPEED_PER_SECOND < PLAYER_SPEED_PER_SECOND);
	check("trex: lose radius is larger than detect radius", TREX_LOSE_RADIUS > TREX_DETECT_RADIUS);
	/* Etapa 3: 4 receitas e buffers do HUD dentro do teto de 16 bits. */
	check("hud: 4 craft recipes", CRAFT_RECIPE_COUNT == 4);
	check("hud: hud buffers fit 16-bit indices", HUD_MAX_VERTICES < 65536);
	/* Etapa 2: inventário fixo de 10 slots, sem alocação dinâmica. */
	check("survival: inventory has 10 fixed slots", INVENTORY_SLOTS == 10);
	check("survival: gather cooldown is positive", GATHER_COOLDOWN_SECONDS > 0.0f);
	/* Etapa 5: layout com normal (11 floats), offsets coerentes,
	 * save com os mesmos 10 slots do inventário e 4 bipes de áudio. */
	check("lighting: vertex has 11 floats (pos+color+normal+uv)", VERTEX_FLOATS == 11);
	check("lighting: normal offset is 24 bytes", NORMAL_OFFSET_BYTES == 24);
	check("lighting: uv offset is 36 bytes", UV_OFFSET_BYTES == 36);
	check("save: save data is 108 bytes", sizeof(SaveData) == 108);
	check("save: save slots match inventory slots", 10 == INVENTORY_SLOTS);
	/* Etapa 7: mapa infinito por chunks — 3x3 chunks, pior caso dentro
	 * do teto de 12.000, espaçamento das ilhas múltiplo do chunk, e o
	 * save aceitando posição longe da base (o teste monta um SaveData
	 * com o jogador a 1.000 unidades da origem e exige que seja válido;
	 * um save da Etapa 5, dentro de ±10, continua válido pelo mesmo
	 * caminho). */
	check("chunks: 9 chunks around the player", CHUNK_COUNT == 9);
	check("chunks: worst-case vertices fit the scene budget", WORLD_WORST_VERTICES <= SCENE_MAX_VERTICES);
	check("chunks: worst-case indices fit the scene budget", WORLD_WORST_INDICES <= SCENE_MAX_INDICES);
	check("chunks: island spacing is a multiple of chunk size", ISLAND_SPACING % CHUNK_SIZE == 0);
	check("chunks: island half is half the chunk size", ISLAND_HALF * 2 == CHUNK_SIZE);
	{
		SaveData far;
		memcpy(far.magic, SAVE_MAGIC, sizeof SAVE_MAGIC);
		far.version = SAVE_VERSION;
		far.player_x = 1000.0f;
		far.player_z = -1000.0f;
		far.health = 100.0f;
		far.hunger = 100.0f;
		far.thirst = 100.0f;
		for (uint32_t i = 0; i < 10; i++) {
			far.types[i] = (uint32_t)ITEM_NONE;
			far.counts[i] = 0;
		}
		check("save: far position loads (no +-10 wall)", save_valid(&far));
	}
	xsdk_log_write("checks: %u passed, %u failed", (unsigned)passed_count, (unsigned)failed_count);
}
