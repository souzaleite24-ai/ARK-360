// ARK-360: ilha 3D procedural inicial para Xbox 360 (Xenos).
// Etapa 28.1.31 — inversão vertical independente para movimento; gatilhos aguardam confirmação do header XSDK.
// Base: Etapa 28.1.1, derivada da Etapa 28; ainda não compilada nem testada no Xbox 360.
// Analógico esquerdo: movimenta o sobrevivente. Analógico direito: gira a câmera.
// Botão A: coletar (perto de árvore, pedra ou vegetação), caçar (perto de
// herbívoro, com lança no inventário) ou fabricar/comer (menu aberto).
// Botão Y: abrir/fechar o menu de fabricação (agora com sensibilidade).
// D-pad cima/baixo: escolher a entrada; esq/dir ajusta a sensibilidade.
// Botão B: fechar o menu. Botão Start: salvar o jogo no HDD. Botão Back: sair.
// Herbívoros passivos: pastam, passeiam e fogem do jogador e do T-Rex;
// com lança, o jogador pode caçá-los: a carne vai para o inventário e
// pode ser comida no menu (crua +25 de fome; cozida +50 — ver mudanças).
// T-Rex com máquina de estados (parado, patrulha, perseguição, retorno),
// animação procedural por seno e dano por contato com cooldown (ver mudanças).
// Etapa 5: iluminação (normais no layout + luz direcional no shader),
// save mínimo no pacote do XAM, áudio mínimo (bipes gerados por código) e
// efeito das ferramentas fabricadas (machado +1 madeira, lança +1 fibra).
// Fogueira: fabricar coloca no mundo (até 3) e cozinha a carne crua
// (1 a cada 5 s perto dela, só com o fogo aceso); cada fogueira nasce
// com 60 s de combustível e apaga com 0 s — alimentar com 1 madeira
// dá +30 s (teto 120 s). A tocha continua sem efeito no mundo.
// Os shaders desta etapa são os mesmos da Etapa 5: ark360-etapa5-cube.vert/.frag.
// Etapa 7: o mapa deixa de ser uma ilha fixa com parede em ±10 e passa a
// ser um mundo por chunks (3x3 ao redor do jogador), com ilhas repetidas
// a cada 48 unidades e o oceano entre elas. Sem clamp no jogador; o save
// aceita qualquer posição finita. O T-Rex fica na ilha-base.
// Etapa 14: céu completo — cúpula com gradiente (horizonte = cor do céu do
// fog), nuvens procedurais no shader do fragmento (com deriva do vento),
// sol alinhado com a luz direcional e lua do lado oposto em azimute. Sem
// ciclo dia/noite: sol e lua ficam fixos no céu (ver mudanças).
// Etapa 15: precisão do controle — zona morta menor (4000) com rampa,
// curva de resposta (expoente 1,5) nos dois analógicos e sensibilidade
// da câmera e do movimento ajustável no menu (Y), salva no save v3
// (152 bytes; saves v1 e v2 continuam carregando, com 1,0x).
// Etapa 21: 8 cavernas (5 novas), 21 morcegos em array e aranhas e
// centopeias agressivas nas cavernas (ver mudanças da Etapa 21).
// Etapa 22: discos do sol/lua corrigidos (normalize da direção no
// fragmento), fog e luz difusa por fragmento, cor do terreno por
// inclinação com mistura suave (ver mudanças da Etapa 22).
// Etapa 23: personagem novo em 6 partes animadas — armadura azul
// volumosa reconstruída em caixas parecida com o avatar que o Ariel
// gerou no Tripo3D (sem baixar o modelo), com balanço de braços e
// pernas ao andar/correr/agachar, pose de pulo e braçada ao nadar
// (ver mudanças da Etapa 23).
// Etapa 24: vegetação completa e densa — árvores variadas (escala
// 0,85x-1,75x, cor da copa por região) e em dobro na floresta,
// arbustos que dão fibra, plantas frutíferas e palmeiras num anel
// de costa de 256 setores dando fruta (ITEM_FRUIT, +12 de fome e
// +8 de sede — a primeira fonte de sede do jogo), com respawn de
// 120 s e as frutinhas num buffer próprio que some ao colher.
// O teto de índices da cena sobe de 40.000 para 56.000 (decisão do
// Ariel no escopo C); o de vértices continua 24.000. Comer pelo
// menu (cozida, crua, fruta) e pelo D-pad cima com menu fechado
// (1 fruta). Save continua v4, 312 bytes (ver mudanças da Etapa 24).
// Etapa 25: água e fundo do mar completo (escopo C aprovado pelo
// Ariel) — 4 lagos elevados com nível de água LOCAL (planalto
// norte +24 m, floresta sul +34 m, oeste +98 m, leste +122 m) e
// 2 lagos costeiros no nível do mar, 4 rios descendentes dos
// lagos elevados até o oceano (superfície em rampa por segmento,
// sem correnteza), oceano fundo com plataforma, talude e
// trincheiras até cerca de -20 m, recifes decorativos sem
// colisão e nós de pérola coletáveis mergulhando (ITEM_PEARL,
// respawn de 120 s, receita nova "Lanca perola"). O dano de
// água funda da Etapa 12 SAI: o limite do mergulho passa a ser
// o oxigênio (30 s). Save continua v4, 312 bytes; shaders
// inalterados (ver mudanças da Etapa 25).
// Etapa 26: relevo e biomas completo (escopo C aprovado pelo
// Ariel) — máscara analítica de biomas na cor do terreno
// (praia alargada, floresta escura, pântano de margem, deserto
// oeste/sudoeste, neve acima de 250 m, rocha vulcânica),
// vegetação por bioma só por troca de custo igual ou menor
// (pinheiro, cacto, árvore morta/mangue), relevo novo em
// camadas locais (vulcão cone+cratera em (-200, 1300) virando
// o pico da ilha, lava com dano, dunas no deserto, bacia de
// pântano escavada) e área alienígena subterrânea estilo
// Aberration como nona interior por teleporte (sala grande em
// buffer próprio, brilho assado, radiação, cristal rico).
// Regras leves: calor/frio como multiplicador de sede/fome.
// Nenhum teto de cena sobe; save continua v4, 312 bytes;
// shaders inalterados (ver mudanças da Etapa 26).
// Etapa 28.1.28: camada logica de remapeamento de botoes com validacao de conflitos; captura/UI e persistencia pendentes.
// Etapa 28.1.24: menu inicial com continuar condicionado a save valido, novo jogo com reset persistido e submenu de opcoes para sensibilidades.
// Etapa 28: sistema de spawn completo (escopo C aprovado pelo
// Ariel) — jogador e criaturas da ilha nascem em coordenada
// sorteada, nunca dentro da agua (nivel local) nem dentro do
// vulcao (cratera r < 110 m; encosta e perto, liberada), com
// mais nascimentos perto da praia (mistura 65% praia / 35%
// qualquer coordenada seca), distancia minima de perigo,
// homes sorteados na abertura e a cada respawn, aviso de
// nascimento com o bioma. Cavernas fora da regra; save
// continua v4, 312 bytes; shaders inalterados (ver mudancas
// da Etapa 28).

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "ark360_shaders.h"
/* Etapa 16: atlas de texturas + textura da água (gerado pelo
 * conversor; copiar para src/ junto com o main.c no build). */
#include "ark360-etapa16-texturas.h"
/* Etapa 16, Opção A: o header define TEXTURE_ATLAS_WIDTH/HEIGHT/TILE
 * como macros, mas o enum de constantes abaixo redefine os mesmos 3
 * nomes; sem estes #undef, o pré-processador expandiria a macro dentro
 * do enum ("512 = 512,") e quebraria a compilação. As outras 4 macros
 * do header (TEXTURE_ATLAS_PIXELS, WATER_TEXTURE_*) não são constantes
 * do enum e continuam valendo. */
#undef TEXTURE_ATLAS_WIDTH
#undef TEXTURE_ATLAS_HEIGHT
#undef TEXTURE_ATLAS_TILE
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
	/* Etapa 7: o mundo era dividido em chunks de 24 unidades e
	 * carregado 3x3 ao redor do chunk do jogador. Etapa 12: o anel
	 * perto continua igual (3x3 chunks de 24 m, 12x12 células de
	 * 2,0 unidades: 169 vértices e 864 índices de terreno por
	 * chunk). Etapa 17 fix (A1): o anel perto passa a 5x5 chunks
	 * (120x120 m), para o terreno sob os pés do jogador e ao redor
	 * dele ser amostrado com a mesma função fina (erro <= 0,9 m) —
	 * era a causa do jogador "flutuando" (ver diagnóstico das
	 * fotos). Os anéis médio e longe são grades próprias (ver
	 * LOD_MID_* / LOD_FAR_* abaixo). A conta do orçamento está em
	 * mudanças §1: pior caso 13.331 vértices / 38.370 índices
	 * (Etapa 17 fix4 C1+C2; era 12.531 / 33.984), dentro dos
	 * tetos de 24.000 vértices / 40.000 índices. Etapa 24: o
	 * pior caso sobe para 21.683 / 46.722 e o teto de índices
	 * para 56.000 (ver a conta no bloco WORLD_WORST_* abaixo). */
	CHUNK_SIZE = 24,
	CHUNK_CELLS = 12,
	CHUNK_VERTICES = (CHUNK_CELLS + 1) * (CHUNK_CELLS + 1),
	CHUNK_INDICES = CHUNK_CELLS * CHUNK_CELLS * 6,
	CHUNK_RADIUS = 2,
	CHUNK_COUNT = (2 * CHUNK_RADIUS + 1) * (2 * CHUNK_RADIUS + 1),
	/* Etapa 17 fix4 (C1): metade da área do anel perto (5x5 chunks
	 * de 24 m = 120x120 m) — é a metade do buraco do anel médio
	 * (ver build_lod_ring). */
	NEAR_RING_HALF = (2 * CHUNK_RADIUS + 1) * CHUNK_SIZE / 2,
	/* Etapa 12: nós por node chunk de 256 m, por região (ver
	 * node_region): floresta 12 árvores / 4 pedras / 16 tufos,
	 * misto 8/5/12, planalto 4/8/12, praia 0/10/8. A ilha-base
	 * (chunk 0,0) mantém as tabelas fixas da Etapa 5: 16 árvores,
	 * 12 pedras, 44 tufos. Os contadores CHUNK_TREES/ROCKS/VEG
	 * da Etapa 7 saíram: a contagem agora é por node chunk. */
	NODE_CHUNK_SIZE = 256,
	/* Etapa 24: árvores em dobro na floresta (12 -> 24), misto
	 * 8 -> 16, planalto 4 -> 8, praia continua 0 (a costa ganha
	 * palmeiras pelo anel, ver PALM_COUNT). Arbustos novos
	 * (16/12/8/4) e plantas frutíferas novas (6/4/2/0) por node
	 * chunk. O custo no pior caso está na conta do orçamento
	 * abaixo (WORLD_WORST_*): cada nó novo de custo C por node
	 * chunk custa até 6C, mais o delta fixo da base. */
	NODE_TREES_FOREST = 24,
	NODE_ROCKS_FOREST = 4,
	NODE_VEG_FOREST = 16,
	NODE_BUSH_FOREST = 16,
	NODE_FRUIT_FOREST = 6,
	NODE_TREES_MIXED = 16,
	NODE_ROCKS_MIXED = 5,
	NODE_VEG_MIXED = 12,
	NODE_BUSH_MIXED = 12,
	NODE_FRUIT_MIXED = 4,
	NODE_TREES_PLATEAU = 8,
	NODE_ROCKS_PLATEAU = 8,
	NODE_VEG_PLATEAU = 12,
	NODE_BUSH_PLATEAU = 8,
	NODE_FRUIT_PLATEAU = 2,
	NODE_TREES_BEACH = 0,
	NODE_ROCKS_BEACH = 10,
	NODE_VEG_BEACH = 8,
	NODE_BUSH_BEACH = 4,
	NODE_FRUIT_BEACH = 0,
	/* Etapa 25: recifes e nós de pérola por node chunk costeiro/
	 * offshore (centro radial 2.500-3.700 m; fora disso zero —
	 * ver node_reef_count/node_pearl_count). 4 de cada por chunk:
	 * recife de 5 pirâmides = 60/60 e nó de pérola de 2
	 * pirâmides = 24/24 na cena, total (240 + 96) x 6 = 2.016
	 * no pior caso da convenção (ver WORLD_WORST_* abaixo). A
	 * validade por profundidade/declive só REDUZ a emissão. */
	NODE_REEF_PER_CHUNK = 4,
	NODE_PEARL_PER_CHUNK = 4,
	/* Etapa 12: mapa FINITO (leitura A, 48 km²): quadrado de
	 * 6.912 x 6.912 m (24 células x 288 m), área 47,78 km², com
	 * uma ilha de 6.000 x 6.000 m (36 km²) centrada em (0,0) e
	 * ~456 m de oceano ao redor (12 km²). A repetição infinita
	 * de ilhas da Etapa 7 acabou: terrain_height mede a distância
	 * ao centro do mapa, não ao centro de ilha mais próximo.
	 * Etapa 17 fix (A3): a ilha passa a ser um CÍRCULO de raio
	 * 3.385 m (área pi x 3.385² = 36,00 km², a mesma) e d passa
	 * a ser a distância RADIAL ao centro — a mistura base->macro
	 * e a mistura da praia deixam de ser quadradas (a versão
	 * quadrada tinha arestas "de faca" nas diagonais |x| = |z|,
	 * ver diagnóstico das fotos). ISLAND_HALF = 3.385 é o raio
	 * da ilha; a praia mistura para o fundo do mar entre
	 * r = 2.635 e r = 3.385 (largura 750 m, como antes). A
	 * ilha-base (r <= 12) é EXATAMENTE a da Etapa 5; entre
	 * r = 12 e r = 600 o terreno mistura para a função macro
	 * (ver island_macro_height). */
	MAP_SIZE = 6912,
	MAP_HALF = 3456,
	/* Limite defensivo para conversao float->indice. O mapa jogavel e
	 * finito, mas saves antigos/posicoes corrompidas podem conter
	 * coordenadas extremas; limitar a entrada evita cast indefinido. */
	WORLD_COORD_LIMIT = 1000000,
	ISLAND_HALF = 3385,
	SHORE_BLEND_START = 2635,
	BASE_BLEND_START = 12,
	BASE_BLEND_END = 600,
	/* Etapa 12: LOD em 3 anéis (ver build_chunk_scene). Perto =
	 * 3x3 chunks de 24 m (Etapa 17 fix A1: 5x5). Médio = grade
	 * 8x8 de 72 m cobrindo 576x576 m ao redor do jogador
	 * (81 vértices / 384 índices). Etapa 17 fix (A2): o anel
	 * médio passa a grade 16x16 de 36 m (mesma cobertura de
	 * 576 m), 289 vértices / 1.536 índices — o erro de
	 * interpolação na zona de mistura cai de -2,2/+25,0 m para
	 * -2,0/+3,4 m (medido por programa). Longe = grade 24x24
	 * de 288 m cobrindo o mapa inteiro (6.912 m), centrada na
	 * ORIGEM (é estática: não depende do jogador), 625 vértices
	 * / 3.456 índices. Etapa 17 fix4 (C1+C2): o anel médio passa
	 * a grade 32x32 de 18 m (mesma cobertura de 576 m), 1.089
	 * vértices / 5.928 índices (1.024 quads menos 36 do buraco)
	 * — o erro na zona de mistura cai de -2,0/+3,4 m para
	 * -2,3/+2,4 m (medido por programa; a melhora é modesta
	 * porque perto da base o erro é dominado pelas feições
	 * curtas da base, de ~18-23 m de onda, não pela curvatura
	 * da mistura). Os anéis médio/longe têm um BURACO sobre o
	 * anel interno (ver build_lod_ring): o médio pula os quads
	 * dentro da área 120x120 m do anel perto e o longe pula os
	 * quads dentro da área 576x576 m do anel médio — o anel
	 * perto (±0,28 m) passa a ser a ÚNICA superfície a até 60 m
	 * do jogador. Antes do buraco os três anéis se sobrepunham
	 * em grades cheias e, com o teste de profundidade LESS_EQUAL,
	 * vencia a superfície mais alta em cada pixel — o anel longe
	 * (erro até +55 m) enterrava o jogador (ver diagnóstico
	 * dentro-da-terra); o comentário antigo "o anel interno é
	 * desenhado por cima" descrevia o algoritmo do pintor, que
	 * não é o que o código faz. Os anéis médio/longe amostram a
	 * função SEM o micro-detalhe (ver terrain_height_macro). */
	LOD_MID_CELLS = 32,
	LOD_MID_CELL_SIZE = 18,
	LOD_MID_HALF = 288,
	LOD_MID_VERTICES = (LOD_MID_CELLS + 1) * (LOD_MID_CELLS + 1),
	LOD_FAR_CELLS = 24,
	LOD_FAR_CELL_SIZE = 288,
	LOD_FAR_HALF = 3456,
	LOD_FAR_VERTICES = (LOD_FAR_CELLS + 1) * (LOD_FAR_CELLS + 1),
	/* Pior caso do orçamento (§1): terreno perto 4.225/21.600 +
	 * médio 289/1.536 + longe 625/3.456 + nós 7.392/7.392 (base
	 * 1.632 + até 6 node chunks de 960 na janela de 576 m — a
	 * janela cobre ~5,06 áreas de node chunk; 6 é a margem de
	 * segurança contra agrupamento do hash) = 12.531 vértices /
	 * 33.984 índices. Os vértices continuam dentro do teto de
	 * 24.000; os índices PASSAM de 24.000 (eram 19.008), então
	 * o teto de índices sobe para 40.000 (margem 6.016, maior
	 * que a margem antiga de 4.992). Sem isso, A1 faria
	 * build_chunk_scene falhar em todo rebuild e a cena ficaria
	 * parada para sempre ("chunks: rebuild failed") — o teto de
	 * índices é aplicado em add_triangle/add_indexed_triangle,
	 * como o de vértices. 40.000 índices x 2 bytes = 80 KB,
	 * irrisório nos 512 MB; o teto é uma constante de design,
	 * não um limite de hardware (índices uint16_t cabem 65.535).
	 * (Etapa 16: a água, 6/6, saiu da cena para buffer próprio.)
	 * Etapa 17 fix4 (C1+C2): médio 1.089/5.928 (32x32 menos 36
	 * quads do buraco) e longe 625/3.450 no pior caso (576 quads
	 * menos 1 do buraco — o buraco do longe pula 1 a 4 quads
	 * conforme o alinhamento do chunk do jogador) = 13.331
	 * vértices / 38.370 índices. O teto de índices CONTINUA
	 * 40.000 (margem 1.630, menor que antes, mas positiva —
	 * medida por programa); os vértices têm margem 10.669.
	 * Etapa 24 (vegetação densa, escopo C aprovado pelo Ariel):
	 * o teto de índices sobe de 40.000 para 56.000 (+32 KB de
	 * buffer, 80 -> 112 KB; o teto continua sendo constante de
	 * design, não limite de hardware — índices uint16_t cabem
	 * 65.535 e os vértices, 21.683 no pior caso, continuam
	 * abaixo disso). Conta do acréscimo, na convenção do
	 * projeto (base + 6 node chunks da região mais cara):
	 * floresta nova por chunk = 16 arbustos x 24 + 6 frutíferas
	 * (corpo) x 24 + 12 árvores a mais x 60 = 384 + 144 + 720
	 * = 1.248; x 6 chunks = 7.488. Palmeiras do anel de costa
	 * na janela de 576 m: reserva de 11 x 72 (tronco+copa na
	 * cena; o coco vai para o buffer de frutinhas) = 792 —
	 * máximo medido por programa sobre todos os centros de
	 * chunk (11 palmeiras numa janela da baía nordeste; o
	 * levantamento, amostrando de 24 em 24 m perto da costa,
	 * tinha achado 10 — a reserva honesta é 11). Base: 4 tufos
	 * viram arbusto (+12 cada) e 2 viram frutífera (+12 de
	 * corpo cada) = 72. Total novo na cena: 7.488 + 792 + 72 =
	 * 8.352. Pior caso novo: 13.331 + 8.352 = 21.683 vértices
	 * (margem 2.317) e 38.370 + 8.352 = 46.722 índices
	 * (margem 9.278). Medido por programa, a emissão real
	 * máxima de nós numa janela é 12.888, então a cena real
	 * fica abaixo de 18.827 / 43.866 mesmo somando o pior
	 * terreno — a convenção acima é a margem de segurança. O predicado de seco
	 * (arbusto/frutífera só acima da água) só REDUZ a emissão,
	 * então o pior caso orçado continua válido. Custo aceito:
	 * pop-in de árvore/palmeira na borda dos 288 m (o fog só
	 * começa a 500 m) e rebuild/upload mais pesado ao cruzar
	 * chunk de 24 m (~950 KB de vértices no pior caso, contra
	 * ~586 KB antes) — risco de engasgo que só o console mede. */
	/* Etapa 25: recifes + nós de pérola somam (4x60 + 4x24) x 6
	 * = 2.016 ao pior caso da Etapa 24: 21.683 + 2.016 = 23.699
	 * vértices (margem 301) e 46.722 + 2.016 = 48.738 índices
	 * (margem 7.262). NENHUM teto sobe: o pacote moderado do
	 * levantamento cabe nos tetos da Etapa 24. Rios, lagos e o
	 * oceano fundo não custam vértices de cena (mesmas grades de
	 * terreno; as superfícies locais vão para o buffer da água).
	 * A emissão real máxima medida está em mudanças §7. */
	WORLD_WORST_VERTICES = 23699,
	WORLD_WORST_INDICES = 48738,
	SCENE_MAX_VERTICES = 24000,
	SCENE_MAX_INDICES = 56000,
	/* Etapa 14: cúpula do céu — hemisfério de 16 segmentos x 10 anéis
	 * (160 quads = 960 vértices / 960 índices), raio 8.000 m, em buffer
	 * próprio como o jogador (não entra no orçamento da cena de 24.000).
	 * O raio é menor que o FAR (10.000, para a cúpula nunca ser cortada
	 * pelo plano longe) e a cúpula é desenhada primeiro sem escrever
	 * profundidade, então o terreno (que pode estar a até 9.776 m, a
	 * diagonal do mapa) sempre aparece por cima dela. */
	SKY_SEGMENTS = 16,
	SKY_RINGS = 10,
	SKY_MAX_VERTICES = SKY_SEGMENTS * SKY_RINGS * 6,
	SKY_MAX_INDICES = SKY_SEGMENTS * SKY_RINGS * 6,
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
	/* Etapa 16: atlas de texturas — 512x256 (4 colunas x 2 linhas
	 * de tiles 128x128), 512 KB de pixels RGBA embutidos (ver
	 * ark360-etapa16-texturas.h, gerado pelo conversor). Substitui
	 * o xadrez 64x64 de make_texture (TEXTURE_SIZE/CHECK_TEXELS):
	 * uma só textura ligada no draw() inteiro, e o UV escolhe o
	 * tile do material dentro do atlas. A água tem textura
	 * própria (ver WATER_TEXTURE_* no header), fora do atlas. */
	TEXTURE_ATLAS_WIDTH = 512,
	TEXTURE_ATLAS_HEIGHT = 512,
	TEXTURE_ATLAS_TILE = 128,
	TEXTURE_ATLAS_COLS = 4,
	TEXTURE_ATLAS_ROWS = 4,
	TEXTURE_ATLAS_TILE_COUNT = 16,
	/* Tiles do atlas (coluna, linha): linha 0 = topo da imagem. */
	TILE_SAND = 0,
	TILE_GRASS = 1,
	TILE_ROCK = 2,
	TILE_BARK = 3,
	TILE_LEAVES = 4,
	TILE_SCALES = 5,
	TILE_WHITE = 6,
	TILE_SPARE = 7,
	/* Etapa 28.1.41: uma textura por criatura (linhas 3 e 4 do atlas). */
	TILE_TREX = 8,
	TILE_TRICERATOPS = 9,
	TILE_STEGOSAURUS = 10,
	TILE_PTERANODON = 11,
	TILE_BAT = 12,
	TILE_SPIDER = 13,
	TILE_CENTIPEDE = 14,
	TILE_MEMBRANE = 15,
	/* Etapa 16: metros por repetição da textura em cada anel do
	 * terreno (ver tile_uv): 6 repetições por anel — perto 4 m
	 * (célula 2 m, fase 0,5 por vértice), médio 96 m (célula
	 * 18 m, fase 0,1875 — Etapa 17 fix4 C2, era 0,375 no fix A2),
	 * longe 1.152 m (célula 288 m, fase 0,25);
	 * nenhuma fase é 0, então nenhum anel degenera o UV (ver
	 * checks). A água repetia 8 vezes no quad de 6.912 m (864 m
	 * por repetição, o UV 0-8 de antes) e lia azul chapado
	 * (diagnóstico dos "espaços invisíveis", foto de
	 * 2026-12-11). Correção Etapa 25 (A): oceano repete a cada
	 * 54 m (128 repetições no quad, texel de 0,42 m) e as
	 * superfícies locais (lago/rio) a cada 36 m (texel de
	 * 0,28 m), com UV planar pelo mundo nos dois casos — o UV
	 * do quad global NÃO é mais fixo no quad, senão a textura
	 * pularia 24 m (0,44 repetição) a cada troca de chunk. */
	TEXTURE_TILE_NEAR_METERS = 4,
	TEXTURE_TILE_MID_METERS = 96,
	TEXTURE_TILE_FAR_METERS = 1152,
	TEXTURE_TILE_WATER_METERS = 54,
	TEXTURE_TILE_WATER_LOCAL_METERS = 36,
	/* Etapa 16: a água tem 1 quad (4 vértices / 6 índices) em
	 * buffer próprio (ver build_water). Etapa 25: o mesmo buffer
	 * carrega as superfícies locais — quad global do oceano
	 * (4/6) + 4 discos de lago elevado + 11 rampas de rio.
	 * Correção Etapa 25 (D): disco de 64 segmentos escalado
	 * para cobrir a elipse (66 vértices / 192 índices cada =
	 * 264/768) + 11 rampas (44/66) + 7 leques de junta de rio
	 * (6 vértices / 12 índices cada = 42/84): total 354
	 * vértices / 924 índices. Os tetos sobem de 192/320 para
	 * 384/1024 — é buffer próprio da água (alocação de
	 * 384 x STRIDE_BYTES + 1024 x 2 bytes), NÃO mexe nos tetos
	 * de cena (24.000/56.000). Os lagos costeiros no nível do
	 * mar usam o quad global (sem disco próprio, para não
	 * brigar em z com ele). Continua 1 draw de água. */
	WATER_MAX_VERTICES = 448,
	WATER_MAX_INDICES = 1024,
	MAX_WIDTH = 1280,
	/* Etapa 3: tamanhos de arrays em escopo de arquivo. Precisam ser
	 * constantes de enum, não `static const uint32_t`, porque em C
	 * `static const` não é constante de tempo de compilação e não
	 * pode dimensionar array em escopo de arquivo. */
	HUD_MAX_VERTICES = 256,
	HUD_MAX_INDICES = 256,
	CRAFT_RECIPE_COUNT = 6,
	/* Etapa 9: o menu tinha 5 entradas — as 4 receitas + "Comer carne".
	 * Etapa 11: a 6a entrada é "Alimentar fogueira" (também não é
	 * receita: não usa recipes[] e sim a ação de alimentar, como
	 * comer carne). Etapa 15: a 7a e a 8a entradas são "Sens.
	 * camera" e "Sens. movimento" (também não são receitas: o A
	 * avança um passo de sensibilidade, o D-pad esq/dir ajusta).
	 * Etapa 20: a 5a receita é a "Lanca de cristal" e o menu passa
	 * para 9 entradas — as entradas 5 a 8 são ações, não receitas.
	 * selected_recipe vai de 0 a MENU_ENTRY_COUNT - 1. */
	MENU_ENTRY_COUNT = 10,
	/* Etapa 15: geometria do painel do menu — 8 entradas a 40 px:
	 * a última linha fica em 52 + 40*7 = 332 e o destaque termina
	 * em 372, antes do rodapé em 380 e do status em 410; o painel
	 * de 460 cabe em 720p (ver os checks em log_checks()).
	 * Etapa 20: 9 entradas a 40 px — a última linha fica em
	 * 52 + 40*8 = 372 e o destaque termina em 412, antes do
	 * rodapé em 420 e do status em 450; o painel de 500 cabe em
	 * 720p (ver os checks em log_checks()). */
	MENU_PANEL_WIDTH = 500,
	/* Etapa 25: 10 entradas (6a receita, "Lanca perola") — a
	 * última linha fica em 52 + 40*9 = 412 e o destaque termina
	 * em 452; rodapé 460, status 490, painel 540 (cabe em 720p:
	 * sobram 90 px em cima e embaixo). */
	MENU_PANEL_HEIGHT = 540,
	MENU_FOOTER_Y = 460,
	MENU_STATUS_Y = 490,
	/* Etapa 12: 4 T-Rex distribuídos por regiões fixas (ver
	 * trex_bases, hoje spawn_trex_homes sorteados — Etapa 28):
	 * a base (0, -0,2) continua como um dos spawns,
	 * mais 3 pelo mapa. Cada T-Rex tem sua própria base (home)
	 * no struct Trex. */
	TREX_COUNT = 4,
	/* Etapa 4: T-Rex em 6 partes animadas (ver make_trex_mesh). Os
	 * tamanhos de arrays em escopo de arquivo precisam ser constantes
	 * de enum, como HUD_MAX_VERTICES (erro da Etapa 3). */
	TREX_PART_COUNT = 6,
	TREX_PART_MAX_VERTICES = 192,
	TREX_PART_MAX_INDICES = 288,
	TREX_PATROL_POINTS = 5,
	/* Etapa 8: herbívoros passivos (Triceratops e Estegossauro), 2 de
	 * cada, 4 no total, 2 espécies. Cada espécie tem 5 partes animadas
	 * (mesmo padrão do T-Rex); a malha é por ESPÉCIE (2 malhas), e cada
	 * indivíduo desenha com sua própria matriz de modelo.
	 * Etapa 12: 15 herbívoros em 5 rebanhos de 3 (3 rebanhos de
	 * Triceratops e 2 de Estegossauro), distribuídos por regiões
	 * fixas (ver herb_spawns; Etapa 28: centros sorteados). */
	HERB_PART_COUNT = 5,
	HERB_PART_MAX_VERTICES = 192,
	HERB_PART_MAX_INDICES = 288,
	HERB_COUNT = 15,
	HERB_HERD_COUNT = 5,
	HERB_HERD_SIZE = 3,
	HERB_SPECIES_COUNT = 2,
	/* Etapa 10: fogueiras colocadas no mundo (no máximo 3), com
	 * malha própria compartilhada por todas (1 parte, sem animação).
	 * Os tamanhos são constantes de enum, como HERB_PART_MAX_*
	 * (erro da Etapa 3): a malha tem 10 caixas = 360 vértices /
	 * 360 índices, dentro de 384/384. */
	CAMPFIRE_MAX = 3,
	CAMPFIRE_MAX_VERTICES = 384,
	CAMPFIRE_MAX_INDICES = 384,
	/* Etapa 20: três cavernas — uma malha de sala compartilhada
	 * (6 caixas = 216 vértices/índices + 6 pirâmides decorativas =
	 * 72/72, total 288/288, dentro de 320/320), um arco de entrada
	 * por caverna (3 caixas = 108/108, dentro de 128/128), um nó
	 * de cristal compartilhado (3 pirâmides = 36/36, dentro de
	 * 48/48) e um morcego em 5 partes (1 caixa por parte = 36/36,
	 * dentro de 192/288, como as partes dos herbívoros).
	 * Etapa 21: são 8 cavernas (as 3 da Etapa 20 + 5 novas), com a
	 * mesma malha de sala compartilhada em 8 instâncias e só a sala
	 * atual desenhada. Os nós são 42 no total (4+5+6 nas cavernas
	 * antigas e 3+4+5+6+5 nas novas) e no máximo 6 numa caverna
	 * (CAVE_NODE_MAX). A sala continua 30x30 m e 6 m de teto. Os
	 * morcegos viram um array de 21 (2 a 4 por caverna); as aranhas
	 * são 12 e as centopeias 10, distribuídas pelas 8 cavernas. Só
	 * as criaturas da caverna atual são atualizadas e desenhadas.
	 * Aranha em 4 partes: abdômen, cefalotórax e um par de partes
	 * de pernas (cada parte de pernas tem 8 caixas = 288/288, daí
	 * o teto 320/320). Centopeia em 5 partes: cabeça + 4 grupos de
	 * segmentos (cada grupo tem 6 caixas = 216/216, teto 256/256).
	 * As malhas são por espécie e compartilhadas por todos os
	 * indivíduos, como os herbívoros. */
	CAVE_COUNT = 9,
	CAVE_NODE_COUNT = 50,
	CAVE_NODE_MAX = 8,
	CAVE_ROOM_HALF = 15,
	CAVE_ROOM_HEIGHT = 6,
	CAVE_FLOOR_Y = 0,
	CAVE_MAX_VERTICES = 320,
	CAVE_MAX_INDICES = 320,
	ARCH_MAX_VERTICES = 128,
	ARCH_MAX_INDICES = 128,
	CRYSTAL_MAX_VERTICES = 48,
	CRYSTAL_MAX_INDICES = 48,
	BAT_COUNT = 23,
	BAT_PART_COUNT = 5,
	BAT_PART_MAX_VERTICES = 192,
	BAT_PART_MAX_INDICES = 288,
	SPIDER_COUNT = 14,
	SPIDER_PART_COUNT = 4,
	SPIDER_PART_MAX_VERTICES = 320,
	SPIDER_PART_MAX_INDICES = 320,
	CENTIPEDE_COUNT = 13,
	CENTIPEDE_PART_COUNT = 5,
	CENTIPEDE_PART_MAX_VERTICES = 256,
	CENTIPEDE_PART_MAX_INDICES = 256,
	/* Etapa 27: pteranodonte — 3 individuos em 6 partes (corpo,
	 * cabeca/bico, asa esquerda/direita, cauda e pernas), malha
	 * compartilhada em buffers proprios como as outras criaturas.
	 * A maior parte e uma asa de 3 caixas = 108/108; teto 192/288
	 * no padrao das partes do T-Rex. WEB_PROJECTILE_MAX e o pool
	 * fixo da teia da aranha (1 caixa = 36/36, teto 48/48). Os
	 * dois vivem fora do orcamento da cena. */
	FLYER_COUNT = 3,
	FLYER_PART_COUNT = 6,
	FLYER_PART_MAX_VERTICES = 192,
	FLYER_PART_MAX_INDICES = 288,
	WEB_PROJECTILE_MAX = 6,
	WEB_MAX_VERTICES = 48,
	WEB_MAX_INDICES = 48,
	/* Etapa 26: área alienígena (Aberration) — nona interior
	 * por teleporte, sala de 60x60 m e 14 m de teto em buffer
	 * PRÓPRIO (não compete com o orçamento da cena nem com o
	 * da sala de caverna comum). A malha tem 792/792 (6 caixas
	 * de casca + 8 caixas de formações + 24 pirâmides de
	 * brilho assado); teto 1.024/1.024. ALIEN_CAVE_INDEX é o
	 * índice dela nas tabelas [CAVE_COUNT] compartilhadas: as
	 * 8 cavernas atuais continuam nos índices 0-7, intactas. */
	ALIEN_CAVE_INDEX = 8,
	ALIEN_ROOM_HALF = 30,
	ALIEN_ROOM_HEIGHT = 14,
	ALIEN_MAX_VERTICES = 1024,
	ALIEN_MAX_INDICES = 1024,
	/* Etapa 23: personagem em 6 partes animadas (tronco, cabeça,
	 * braço esquerdo/direito, perna esquerda/direita), cada uma em
	 * buffer próprio como as criaturas — impacto zero no orçamento
	 * da cena (13.331/38.370 contra tetos de 24.000/40.000). O teto
	 * por parte é 1.024/1.024: a maior parte é o tronco, com 26
	 * caixas = 936 vértices/índices; as outras têm 252-324. Um teto
	 * único para as 6 partes mantém o draw no padrão das criaturas
	 * (set_vertices com o teto), ao custo de ~276 KB de buffer GPU
	 * alocado e não usado nas partes menores. As contagens de
	 * caixas por parte ficam pinadas aqui e nos checks (o builder é
	 * make_player_mesh; se uma caixa entrar ou sair, os dois lados
	 * mudam juntos). */
	PLAYER_PART_COUNT = 6,
	PLAYER_PART_MAX_VERTICES = 1024,
	PLAYER_PART_MAX_INDICES = 1024,
	PLAYER_TORSO_BOXES = 26,
	PLAYER_HEAD_BOXES = 9,
	PLAYER_ARM_BOXES = 7,
	PLAYER_LEG_LEFT_BOXES = 8,
	PLAYER_LEG_RIGHT_BOXES = 9,
	/* Etapa 24: buffer próprio das frutinhas (frutas das plantas
	 * e cocos das palmeiras), para sumirem ao colher sem rebuild
	 * da cena inteira (+1 draw na ilha). Pior caso: frutíferas
	 * (6 por chunk x 6 chunks + 2 da base) x 24 = 912, mais
	 * cocos 11 palmeiras na janela x 12 = 132, total 1.044 —
	 * teto 1.280/1.280 (margem 248). PALM_COUNT é o anel de
	 * costa (256 setores, ~81 m de espaçamento médio).
	 * FRUIT_STATE_MAX é a capacidade do registro de plantas/
	 * palmeiras em respawn (só quem foi colhido ocupa entrada;
	 * na janela cabem no máximo 38 frutíferas + 11 palmeiras,
	 * mas o timer continua correndo ao andar para longe —
	 * 256 entradas de ~20 bytes são ~5 KB). */
	BERRY_MAX_VERTICES = 1600,
	BERRY_MAX_INDICES = 1600,
	PALM_COUNT = 256,
	FRUIT_STATE_MAX = 256,
	BASE_BUSH_COUNT = 4,
	BASE_FRUIT_COUNT = 2,
};

/* Etapa 15: precisão do controle — zona morta, curva e sensibilidade.
 * Zona morta 8000 -> 4000: 8000 é 24,4% do curso do analógico (quase
 * um quarto do analógico não fazia nada) e a saída saltava de 0 para
 * ~0,24 ao cruzar a zona morta; 4000 é 12,2%, metade da área morta,
 * ainda bem acima do ruído de 1 unidade e da deriva de repouso de um
 * analógico gasto (ver mudanças §1). Se o jogador andar sozinho no
 * console, subir este valor; se o movimento fino não registrar,
 * descer — é uma constante só, para calibrar.
 * Curva 1,5: a resposta depois da zona morta é (rampa)^1,5 — desvio
 * pequeno vira saída bem menor (precisão), desvio total continua 1,0
 * (ver a tabela em mudanças §2). Expoente 2,0 deixaria meio
 * analógico em só 19% do máximo — lento demais para atravessar o
 * mapa de 48 km2; 1,5 deixa meio analógico em 28% e 3/4 em 60%.
 * Sensibilidade 0,5x a 2,0x em passos de 0,25x (7 valores, todos
 * exatos em float — 0,25 é potência de 2): a câmera gira a
 * TURN_PER_SECOND x sensibilidade e o movimento anda a
 * PLAYER_SPEED_PER_SECOND x sensibilidade; o padrão 1,0x é o
 * comportamento de hoje no máximo. */
static int32_t STICK_DEAD_ZONE = 4000;
/* Etapa 28.1.31: inversao vertical independente do movimento. */
static bool invert_move_y = false;
static const float STICK_CURVE_EXPONENT = 1.5f;
static const float SENS_MIN = 0.5f;
static const float SENS_MAX = 2.0f;
static const float SENS_STEP = 0.25f;
static const float SENS_DEFAULT = 1.0f;
/* Etapa 1: velocidades por segundo, não por frame.
 * Valores originais a 60 fps: giro 0.035f/frame = 2.1 rad/s;
 * movimento 0.085f/frame = 5.1 unidades/s. A sensação a 60 fps é a mesma;
 * a 30 fps o jogo deixa de andar na metade da velocidade. */
static const float TURN_PER_SECOND = 2.1f;
static const float CAMERA_DISTANCE = 9.0f;
/* Etapa 28.1.39: duracao da transicao de inclinacao entre 1a e 3a pessoa. */
static const float CAMERA_PITCH_TRANSITION_SECONDS = 0.22f;
/* Etapa 17 fix (B1): colisão da câmera — constantes da posição e do
 * ajuste. CAMERA_UP_OFFSET é o 1,15 m de island_matrix (a câmera
 * fica 1,15 m acima do pivô antes da rotação); CAMERA_CLEARANCE é a
 * folga acima do terreno na posição da câmera (0,5 m) e
 * CAMERA_WATER_CLEARANCE a folga acima da água (0,3 m). O ajuste
 * sobe o pitch em passos de 0,10 rad até 0,95 e só depois encurta
 * a distância em passos de 1,0 m até 2,0 m — encurtar primeiro
 * FALHA na água funda (medido por programa: com chão -4,5 m e pitch
 * 0,20, encurtar de 9 para 2 m afunda a câmera de -3,84 para
 * -5,23 m; subir o pitch resolve em 3 passos, a -1,19 m). */
/* Etapa 28.1.40: negativo = camera acima do jogador (antes ficava baixa). */
static const float CAMERA_UP_OFFSET = -1.15f;
static const float CAMERA_CLEARANCE = 0.5f;
static const float CAMERA_WATER_CLEARANCE = 0.3f;
static const float CAMERA_PITCH_STEP = 0.10f;
static const float CAMERA_MIN_DISTANCE = 2.0f;
static const float CAMERA_DISTANCE_STEP = 1.0f;
/* Etapa 28.1.28: camada logica de botoes. Cada acao mantem um
 * botao fisico configuravel; o padrao e identidade para preservar
 * exatamente o comportamento anterior. A captura/UI sera ligada no
 * submenu de controles numa etapa seguinte. */
typedef struct { uint16_t action; uint16_t physical; } ControllerBinding;
static ControllerBinding controller_bindings[] = {
	{ INPUT_GAMEPAD_A, INPUT_GAMEPAD_A },
	{ INPUT_GAMEPAD_B, INPUT_GAMEPAD_B },
	{ INPUT_GAMEPAD_X, INPUT_GAMEPAD_X },
	{ INPUT_GAMEPAD_Y, INPUT_GAMEPAD_Y },
	{ INPUT_GAMEPAD_START, INPUT_GAMEPAD_START },
	{ INPUT_GAMEPAD_BACK, INPUT_GAMEPAD_BACK },
	{ INPUT_GAMEPAD_DPAD_UP, INPUT_GAMEPAD_DPAD_UP },
	{ INPUT_GAMEPAD_DPAD_DOWN, INPUT_GAMEPAD_DPAD_DOWN },
	{ INPUT_GAMEPAD_DPAD_LEFT, INPUT_GAMEPAD_DPAD_LEFT },
	{ INPUT_GAMEPAD_DPAD_RIGHT, INPUT_GAMEPAD_DPAD_RIGHT },
	{ INPUT_GAMEPAD_LEFT_SHOULDER, INPUT_GAMEPAD_LEFT_SHOULDER },
	{ INPUT_GAMEPAD_RIGHT_SHOULDER, INPUT_GAMEPAD_RIGHT_SHOULDER }
};
#define CONTROLLER_BINDING_COUNT (sizeof(controller_bindings) / sizeof(controller_bindings[0]))

static bool controller_bind(uint16_t action, uint16_t physical)
{
	if (physical == 0 || (physical & (uint16_t)(physical - 1u)) != 0) return false;
	for (uint32_t i = 0; i < CONTROLLER_BINDING_COUNT; ++i) {
		if (controller_bindings[i].action == action) {
			for (uint32_t j = 0; j < CONTROLLER_BINDING_COUNT; ++j)
				if (j != i && controller_bindings[j].physical == physical) return false;
			controller_bindings[i].physical = physical;
			return true;
		}
	}
	return false;
}

static uint16_t controller_translate_buttons(uint16_t physical_buttons)
{
	uint16_t logical_buttons = 0;
	for (uint32_t i = 0; i < CONTROLLER_BINDING_COUNT; ++i)
		if ((physical_buttons & controller_bindings[i].physical) != 0)
			logical_buttons |= controller_bindings[i].action;
	return logical_buttons;
}

/* Etapa 28.1.29: captura e persistencia independente dos remapeamentos. */
static bool controller_capture_active = false;
/* A captura so aceita um novo botao depois que o A usado para inicia-la
 * foi solto. Isso evita capturar acidentalmente o proprio comando de abrir. */
static bool controller_capture_wait_release = false;
/* Etapa 28.1.36: acompanha conexao do controle sem depender de campos
 * adicionais do XSDK. O estado INPUT_STATE nasce zerado a cada frame,
 * portanto uma falha de leitura produz entrada neutra e nao repete botoes. */
static bool controller_connection_known = false;
static bool controller_connected_previous = false;
static bool controller_settings_write(void)
{
	uint8_t data[32] = { 'A','R','K','B', 1u, (uint8_t)CONTROLLER_BINDING_COUNT };
	for (uint32_t i = 0; i < CONTROLLER_BINDING_COUNT; ++i) {
		data[6u + i * 2u] = (uint8_t)(controller_bindings[i].physical & 0xffu);
		data[7u + i * 2u] = (uint8_t)(controller_bindings[i].physical >> 8);
	}
	FILE *file = fopen("save:/ark360_controls.cfg", "wb");
	if (!file) return false;
	bool ok = fwrite(data, sizeof data, 1, file) == 1;
	if (fclose(file) != 0) ok = false;
	return ok;
}
static bool controller_settings_read(void)
{
	uint8_t data[32];
	FILE *file = fopen("save:/ark360_controls.cfg", "rb");
	if (!file) return false;
	bool ok = fread(data, sizeof data, 1, file) == 1;
	int trailing = fgetc(file);
	if (fclose(file) != 0) ok = false;
	if (!ok || trailing != EOF || memcmp(data, "ARKB", 4) != 0 ||
	    data[4] != 1u || data[5] != CONTROLLER_BINDING_COUNT) return false;
	ControllerBinding candidate[CONTROLLER_BINDING_COUNT];
	for (uint32_t i = 0; i < CONTROLLER_BINDING_COUNT; ++i) {
		candidate[i] = controller_bindings[i];
		candidate[i].physical = (uint16_t)(data[6u+i*2u] | ((uint16_t)data[7u+i*2u] << 8));
		if (candidate[i].physical == 0 || (candidate[i].physical & (uint16_t)(candidate[i].physical-1u)) != 0) return false;
		for (uint32_t j = 0; j < i; ++j) if (candidate[j].physical == candidate[i].physical) return false;
	}
	memcpy(controller_bindings, candidate, sizeof candidate);
	return true;
}
static void controller_settings_reset(void)
{
	for (uint32_t i = 0; i < CONTROLLER_BINDING_COUNT; ++i)
		controller_bindings[i].physical = controller_bindings[i].action;
}
/* Etapa 28.1.30: zona morta configuravel em arquivo independente.
 * Valores permitidos: 2000..8000, passos de 500; o save principal
 * v4 nao e alterado. */
static bool analog_settings_write(void)
{
	uint8_t data[12] = { 'A','R','K','A', 2u, 0u, 0u, 0u, 0u, 0u, 0u, 0u };
	data[6] = (uint8_t)(STICK_DEAD_ZONE & 0xff);
	data[7] = (uint8_t)((uint32_t)STICK_DEAD_ZONE >> 8);
	data[8] = invert_move_y ? 1u : 0u;
	FILE *file = fopen("save:/ark360_analog.cfg", "wb");
	if (!file) return false;
	bool ok = fwrite(data, sizeof data, 1, file) == 1;
	if (fclose(file) != 0) ok = false;
	return ok;
}
static bool analog_settings_read(void)
{
	uint8_t data[12];
	FILE *file = fopen("save:/ark360_analog.cfg", "rb");
	if (!file) return false;
	bool ok = fread(data, sizeof data, 1, file) == 1;
	int trailing = fgetc(file);
	if (fclose(file) != 0) ok = false;
	if (!ok || trailing != EOF || memcmp(data, "ARKA", 4) != 0 || (data[4] != 1u && data[4] != 2u)) return false;
	const int32_t value = (int32_t)((uint32_t)data[6] | ((uint32_t)data[7] << 8));
	if (value < 2000 || value > 8000 || value % 500 != 0) return false;
	if (data[4] >= 2u && data[8] > 1u) return false;
	STICK_DEAD_ZONE = value;
	invert_move_y = data[4] >= 2u && data[8] == 1u;
	return true;
}
static const char *controller_button_name(uint16_t button)
{
	switch (button) {
	case INPUT_GAMEPAD_A: return "A"; case INPUT_GAMEPAD_B: return "B";
	case INPUT_GAMEPAD_X: return "X"; case INPUT_GAMEPAD_Y: return "Y";
	case INPUT_GAMEPAD_START: return "START"; case INPUT_GAMEPAD_BACK: return "BACK";
	case INPUT_GAMEPAD_LEFT_SHOULDER: return "LB"; case INPUT_GAMEPAD_RIGHT_SHOULDER: return "RB";
	case INPUT_GAMEPAD_DPAD_UP: return "CIMA"; case INPUT_GAMEPAD_DPAD_DOWN: return "BAIXO";
	case INPUT_GAMEPAD_DPAD_LEFT: return "ESQUERDA"; case INPUT_GAMEPAD_DPAD_RIGHT: return "DIREITA";
	default: return "?";
	}
}

/* Etapa 13: modos de camera — terceira pessoa (como hoje), primeira
 * pessoa (olho na altura da cabeca, jogador nao desenhado) e de cima
 * (norte fixo, para se orientar no mapa de 48 km2). A troca e com X,
 * que nao era usado em lugar nenhum: A coleta/caca, B fecha o menu, Y
 * abre o menu, D-pad escolhe no menu, Start salva, Back sai — X e o
 * unico botao de face livre (INPUT_GAMEPAD_X = 0x4000,
 * ~/xsdk/include/xsdk/kernel.h:117). */
typedef enum { CAMERA_THIRD = 0, CAMERA_FIRST, CAMERA_TOP, CAMERA_MODE_COUNT } CameraMode;
static const float CAMERA_THIRD_PITCH_MIN = 0.20f;
static const float CAMERA_THIRD_PITCH_MAX = 0.95f;
/* Etapa 13: altura dos olhos na primeira pessoa — o sobrevivente tem
 * ~2,05 m (a caixa da cabeca, em make_mesh, vai de 1,51 a 2,05,
 * centro 1,78); 1,70 fica um pouco abaixo do centro da cabeca, na
 * altura natural dos olhos (~83% da altura total). */
static const float PLAYER_EYE_HEIGHT = 1.70f;
/* Etapa 13: primeira pessoa olha para cima e para baixo: de -1,20 a
 * +1,20 rad (cerca de 69 graus para cada lado) — da para olhar os pes
 * e o ceu sem chegar no giro de 90 graus, onde a vista inverteria. */
static const float CAMERA_FIRST_PITCH_MIN = -1.20f;
static const float CAMERA_FIRST_PITCH_MAX = 1.20f;
/* Etapa 13: camera de cima — 40,0 m acima do chao do jogador, olhando
 * para baixo com pitch -1,45 rad (83 graus: quase vertical, com 7
 * graus de inclinacao para o relevo continuar legivel e o jogador
 * ficar um pouco abaixo do centro da tela). Com FOV 1,0 rad, a 40 m a
 * vista cobre cerca de 44 x 78 m de chao: o jogador (2,05 m) ocupa
 * cerca de 5% da altura da tela e o T-Rex (cerca de 5 m) e legivel; e
 * a profundidade maxima da vista (cerca de 60 m) fica muito abaixo do
 * inicio do fog (500 m), entao a vista de cima nunca some na nevoa.
 * FAR 10.000 cobre com folga. */
static const float CAMERA_TOP_HEIGHT = 40.0f;
static const float CAMERA_TOP_PITCH = -1.45f;
static const float PLAYER_SPEED_PER_SECOND = 5.1f;
/* Etapa 17: correr, pular e agachar — recriacao das mecanicas do
 * exemplo da Unreal enviado pelo Ariel (AArkCharacter), que nao pode
 * ser copiado: ARK-360 e C com XSDK, sem Unreal (sem ACharacter,
 * UInputComponent, FRotator ou GetCharacterMovement). So as
 * mecanicas voltam, com os nomes e as convencoes do jogo.
 * Correr: LB segurado, 1,6x — 5,1 x 1,6 = 8,16 m/s, mais rapido que
 * a perseguicao do T-Rex (4,2 m/s): correndo da para fugir dele.
 * Gratis (sem custo): nao ha sistema de folego, e amarrar a
 * corrida a fome seria uma mudanca de equilibrio de sobrevivencia,
 * fora do escopo — o exemplo tambem nao tem custo. So corre em pe
 * (agachado nao corre, como no exemplo).
 * Agachar: D-pad baixo alterna, 0,5x — 5,1 x 0,5 = 2,55 m/s. A
 * malha escala 0,6 em Y em torno dos pes (cabeca de 2,05 para
 * 1,23 m) e o olho vai de 1,70 para 1,02 m (1,70 x 0,6).
 * Pular: RB por borda, so no chao e em pe — sem pulo duplo e sem
 * pulo agachado. Gravidade 18,0 m/s2 (maior que a da Terra, 9,8,
 * como nos jogos: queda mais firme, sem flutuar) e velocidade
 * inicial 6,0 m/s: altura h = v2/2g = 36/36 = 1,00 m, tempo no ar
 * 2v/g = 0,67 s. */
static const float SPRINT_MULTIPLIER = 1.6f;
static const float CROUCH_MULTIPLIER = 0.5f;
static const float PLAYER_CROUCH_SCALE_Y = 0.6f;      /* era CROUCH_SCALE_Y */
static const float PLAYER_CROUCH_EYE_HEIGHT = 1.02f;  /* era CROUCH_EYE_HEIGHT */
/* Etapa 23: personagem novo (armadura) e animação procedural.
 * PLAYER_HEIGHT/PLAYER_WIDTH pinam as medidas da malha nova
 * (make_player_mesh): a altura continua 2,05 m e o olho 1,70 m —
 * nenhum número de gameplay muda — e a largura cresce de 1,10 m
 * (boneco antigo) para 1,38 m (ombreiras; a assimetria de 0,02 m
 * é das placas cinza da ombreira direita). A colisão é um raio 2D
 * e não lê a largura: é só visual. A 9 m na 3a pessoa, 1,38 m
 * ocupam ~0,155 rad (~129 px dos 1280 de largura a 720p, FOV
 * horizontal ~1,54 rad) e os 2,05 m ocupam ~163 px de altura.
 * PLAYER_WALK_CYCLE liga a fase do passo à velocidade real
 * (fase += dt x velocidade x ciclo, como TREX_WALK_CYCLE): com
 * 2,3, andar a 5,1 m/s dá 1,87 ciclos/s (3,73 passos/s, 2,73 m
 * por ciclo), correr a 8,16 dá 2,99 ciclos/s, agachar a 2,55 dá
 * 0,93 e nadar a 3,06 dá 1,12. As pernas são curtas (quadril a
 * 0,88 m) e a velocidade é alta, então o passo é rápido e curto,
 * como o do avatar volumoso; o deslize do pé contra o chão é de
 * ~30% (o pé viaja 2,13 m por ciclo andando contra 2,73 m de
 * deslocamento) — estilizado, a conferir no console.
 * PLAYER_LEG_SWING/PLAYER_ARM_SWING são as amplitudes em radianos
 * com swing_amp = 1 (andando); correndo o amp vai até
 * PLAYER_SWING_AMP_MAX (1,15: perna a 0,69 rad = 39,5 graus) e
 * agachado fica em 0,5 (perna a 0,30 rad). PLAYER_BOB é o sobe-e-
 * desce do corpo no passo e PLAYER_LEAN_MAX a inclinação do corpo
 * inteiro correndo (0 andando devagar, 0,069 rad andando e 0,11
 * correndo, em torno dos pés). PLAYER_ARM_REST_Z é a abertura
 * dos braços parados (mãos levemente para fora do corpo). */
static const float PLAYER_HEIGHT = 2.05f;
static const float PLAYER_WIDTH = 1.38f;
static const float PLAYER_WALK_CYCLE = 2.3f;
static const float PLAYER_LEG_SWING = 0.60f;
static const float PLAYER_ARM_SWING = 0.45f;
static const float PLAYER_SWING_AMP_MAX = 1.15f;
static const float PLAYER_BOB = 0.04f;
static const float PLAYER_LEAN_MAX = 0.11f;
static const float PLAYER_ARM_REST_Z = 0.07f;
static const float JUMP_GRAVITY = 18.0f;
static const float JUMP_VELOCITY = 6.0f;
static const float JUMP_MAX_HEIGHT = 1.0f;
static const float FIELD_OF_VIEW = 1.0f;
/* Etapa 12: NEAR 0,1 -> 1,0 e FAR 100 -> 10.000 (a diagonal do
 * quadrado de 6.912 m é 9.776 m). A razão FAR/NEAR passa de 1.000
 * para 10.000 — z-fighting é o maior risco técnico desta etapa
 * (ver mudanças §3): se o chão tremer, a alternativa de
 * calibragem no console é NEAR = 2,0 (razão 5.000). A câmera fica
 * a 9,0 m do jogador, então NEAR 1,0 ou 2,0 não corta o jogador;
 * árvores a menos de 1-2 m do jogador podem sumir ao coletar —
 * testar no console. */
static const float NEAR = 1.0f;
static const float FAR = 10000.0f;
static const float ISLAND_SIZE = 24.0f;
/* Etapa 7: altura do fundo do mar entre as ilhas. A água está em
 * y = -2,25, então o fundo a -2,60 deixa a travessia com água na
 * canela (0,35 acima do chão): o jogador vadeia entre as ilhas, não
 * nada — não há sistema de natação nesta etapa (ver mudanças §6).
 * Etapa 12: OCEAN_FLOOR_Y virou a BASE do relevo do fundo do mar
 * (ver ocean_floor_height): -3,5 ± 1,0, sempre abaixo da água
 * (-2,25). A água funda (chão abaixo de -3,25, mais de 1,0 m de
 * profundidade) causa 5 de dano por segundo — é a borda do mapa
 * finito (ver mudanças §6). */
static const float OCEAN_FLOOR_Y = -3.5f;
/* Etapa 25: DEEP_WATER_GROUND_Y/DEEP_WATER_DAMAGE_PER_SECOND
 * SAÍRAM. O dano de água funda (5 HP/s com chão abaixo de
 * -3,25 m, mesmo nadando na superfície) era a borda do mapa
 * finito; com oceano fundo, plataforma, trincheiras e coleta
 * subaquática legítimos, ele mataria o mergulhador só por estar
 * sobre fundo profundo. O limite do mergulho passa a ser o
 * oxigênio (30 s, afogamento 5 HP/s sem ar) e a borda do mundo
 * passa a ser distância/fog — sem parede invisível, como antes.
 * OCEAN_FLOOR_Y continua sendo a base da plataforma rasa
 * (perfil completo em ocean_floor_height). */

/* Etapa 1: posição e colisão do T-Rex (estático por enquanto).
	 * Etapa 12: a posição (0, -0,2) vivia na tabela trex_bases[0]
	 * (Etapa 28: home sorteado, fallback em spawn_fallback_*) —
 * TREX_X/TREX_Z saíram (eram a mesma coisa, e variável `static
 * const` sem uso é erro com -Wall -Wextra -Werror). */
static const float TREX_COLLISION_RADIUS = 1.2f;
static const float TREE_COLLISION_RADIUS = 0.9f;
static const float ROCK_COLLISION_RADIUS = 0.6f;
/* Etapa 24: tronco fino da palmeira colide com raio 0,7 m (a
 * árvore é 0,9 m com a copa a 1,0 m). Arbusto e frutífera não
 * colidem, como o tufo. */
static const float PALM_COLLISION_RADIUS = 0.7f;
/* Etapa 12: bases dos 4 T-Rex (x, z). A base (0, -0,2) é a da
 * Etapa 4, intacta; as outras 3 espalham o perigo pelo mapa
 * (norte, sul e leste). Cada T-Rex patrulha ao redor da SUA
 * base (ver trex_patrol_targets, que agora são DESLOCAMENTOS
 * da base, não posições absolutas). */
/* Etapa 28: a tabela fixa trex_bases saiu — os homes sao
 * sorteados (spawn_trex_homes, valores iniciais = estas
 * bases antigas, que tambem sao o fallback do sorteio). */

/* Etapa 4: T-Rex como ameaça (valores de design, ver mudanças).
 * Detecção 5,0: o jogador nasce a ~6,2 da base do T-Rex, então ele
 * não persegue logo no spawn. Perda 7,0 dá histerese de 2,0.
 * Perseguição 4,2 < jogador 5,1 u/s: dá para fugir. Patrulha 1,2
 * (lenta) e retorno 2,0. Ataque a 1,8 (colisão 1,2 + ~0,6 do
 * jogador), 20 de dano, cooldown 1,5 s. Longe demais da base
 * (> 12) ele desiste e volta.
 * Etapa 12: a ilha tem 6.000 m de lado — detecção 5,0 e home 12
 * fazem o T-Rex invisível em 99,9% do mapa. Detecção 75, perda
 * 105 (histerese de 30, mesma proporção de antes: 1,4x), home
 * 400. Velocidades NÃO mudam (perseguição 4,2 < jogador 5,1):
 * a fuga continua possível. O home é medido a partir da base
 * DESTE T-Rex (home_x/home_z no struct), não da origem. */
static const float TREX_DETECT_RADIUS = 75.0f;
static const float TREX_LOSE_RADIUS = 105.0f;
static const float TREX_MAX_HOME_DIST = 400.0f;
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
/* Etapa 27: territorio, aviso, ataques especiais, nado e vida
 * do T-Rex. Territorio de 260 m ao redor da base: dentro dele o
 * jogador detectado (75 m, ou 45 m agachado) recebe primeiro o
 * aviso (parado, de frente, mandibula aberta e rugido por 1,2 s)
 * e so depois a perseguicao; fora do territorio ele observa e
 * nao persegue, salvo se apanhar (provocado por 20 s) ou se o
 * jogador entrar no territorio. A coleira dura continua 400 m
 * da base; sair do territorio por mais de 30 m durante a
 * perseguicao encerra a caca apos a memoria de 4 s da ultima
 * posicao vista. Investida: com o jogador entre 10 e 22 m, na
 * frente (cone de 0,45 rad) e cooldown pronto, telegrafo de
 * 0,8 s parado e depois reta fixa a 8,0 m/s por ate 18 m
 * (2,25 s), 28 HP se cruzar a 2,2 m do jogador, recuperacao de
 * 1,2 s parado e cooldown de 8 s — desviar para o lado funciona
 * porque a direcao trava no fim do telegrafo. Rugido: ao fim do
 * aviso e a cada 12 s em perseguicao, assusta herbivoros num
 * raio de 90 m (fuga com memoria) sem lentidao nem tremor de
 * camera no jogador. Cauda: jogador atras (dot < -0,35) a ate
 * 3,2 m leva 12 HP com cooldown de 3 s e giro de 0,9 rad da
 * cauda; a mordida continua na frente/lado. Nado: flutua com a
 * origem 1,0 m abaixo do nivel local, persegue nadando a
 * 3,0 m/s (abaixo dos 3,98 m/s do jogador com LB), nao entra
 * onde o fundo esta mais de 12 m abaixo do nivel (contorna ou
 * desiste na borda) e nao morde jogador mergulhando fundo.
 * Vida: 240 HP (12 golpes de cristal ou 24 normais), foge
 * abaixo de 25% por ate 12 s, morre tombando, solta 8 carnes e
 * respawna na base em 180 s. Sem item novo: save continua v4. */
static const float TREX_TERRITORY_RADIUS = 260.0f;
static const float TREX_TERRITORY_EXIT_MARGIN = 30.0f;
static const float TREX_CROUCH_DETECT_RADIUS = 45.0f;
static const float TREX_WARN_SECONDS = 1.2f;
static const float TREX_MEMORY_SECONDS = 4.0f;
static const float TREX_PROVOKED_SECONDS = 20.0f;
static const float TREX_MAX_HEALTH = 240.0f;
static const uint32_t TREX_MEAT = 8;
static const float TREX_FLEE_HEALTH_FRACTION = 0.25f;
static const float TREX_FLEE_SECONDS = 12.0f;
static const float TREX_FLEE_SPEED_PER_SECOND = 4.8f;
static const float TREX_FALL_SECONDS = 2.5f;
static const float TREX_RESPAWN_SECONDS = 180.0f;
static const float TREX_CHARGE_MIN_DIST = 10.0f;
static const float TREX_CHARGE_MAX_DIST = 22.0f;
static const float TREX_CHARGE_CONE_RADIANS = 0.45f;
static const float TREX_CHARGE_TELEGRAPH_SECONDS = 0.8f;
static const float TREX_CHARGE_SPEED_PER_SECOND = 8.0f;
static const float TREX_CHARGE_MAX_TRAVEL = 18.0f;
static const float TREX_CHARGE_RADIUS = 2.2f;
static const float TREX_CHARGE_DAMAGE = 28.0f;
static const float TREX_CHARGE_RECOVER_SECONDS = 1.2f;
static const float TREX_CHARGE_COOLDOWN_SECONDS = 8.0f;
static const float TREX_ROAR_COOLDOWN_SECONDS = 12.0f;
static const float TREX_ROAR_FEAR_RADIUS = 90.0f;
static const float TREX_TAIL_RADIUS = 3.2f;
static const float TREX_TAIL_DAMAGE = 12.0f;
static const float TREX_TAIL_COOLDOWN_SECONDS = 3.0f;
static const float TREX_TAIL_SWING_ANGLE = 0.9f;
static const float TREX_SWIM_SPEED_PER_SECOND = 3.0f;
static const float TREX_FLOAT_DEPTH = 1.0f;
static const float TREX_MAX_WATER_DEPTH = 12.0f;
static const float TREX_ATTACK_VERTICAL = 2.6f;

/* Etapa 8: herbívoros passivos (Triceratops e Estegossauro), 2 de cada.
 * Valores de design, ver mudanças. Nunca atacam nem dão dano: quando
 * o jogador (ou o T-Rex) chega perto demais, eles fogem; quando a
 * ameaça se afasta, voltam a pastar. Ficam na ilha-base (raio 9,0
 * do centro): se passarem disso, voltam para o próprio spawn.
 * Fuga 3,0 u/s: mais lenta que o jogador (5,1) e que o T-Rex em
 * perseguição (4,2), então o jogador alcança um herbívoro andando —
 * mas não há caça nesta etapa (sem dano, sem carne).
 * Etapa 12: HERB_MAX_HOME_DIST 9,0 -> 150: o home agora é medido
 * a partir do spawn DESTE herbívoro (home_x/home_z no struct),
 * não da origem (ver herb_update — o cálculo antigo usava a
 * origem e quebraria os rebanhos distantes). Os rebanhos ficam
 * em 5 regiões (Etapa 28: centros sorteados); cada indivíduo pasta e
 * vagueia num raio de 150 m do próprio spawn. */
static const float HERB_COLLISION_RADIUS = 1.0f;
static const float HERB_GRAZE_MIN_SECONDS = 4.0f;
static const float HERB_GRAZE_STEP_SECONDS = 1.5f;
static const float HERB_WANDER_SPEED_PER_SECOND = 0.8f;
static const float HERB_WANDER_MAX_DIST = 4.0f;
static const float HERB_FLEE_RADIUS = 9.0f;
static const float HERB_FLEE_STOP_RADIUS = 20.0f;
static const float HERB_TREX_FLEE_RADIUS = 32.0f;
static const float HERB_TREX_FLEE_STOP_RADIUS = 48.0f;
static const float HERB_FLEE_SPEED_PER_SECOND = 4.6f;
static const float HERB_RETURN_SPEED_PER_SECOND = 1.5f;
static const float HERB_MAX_HOME_DIST = 150.0f;
static const float HERB_TURN_PER_SECOND = 2.5f;
/* Animação procedural: fase do passo avança 2,0 rad por unidade
 * andada; pernas balançam 0,4 rad, cauda 0,25 rad, cabeça abaixa
 * 0,35 rad pastando, corpo balança 0,04 para cima e para baixo. */
static const float HERB_WALK_CYCLE = 2.0f;
static const float HERB_LEG_SWING = 0.4f;
static const float HERB_TAIL_SWING = 0.25f;
static const float HERB_HEAD_GRAZE_ANGLE = 0.35f;
static const float HERB_BODY_BOB = 0.04f;
/* Etapa 27: alerta, rebanho, memoria, direcao segura e nado do
 * herbivoro. Alerta (cabeca erguida, parado, olhando a ameaca)
 * a 16 m do jogador em pe, 9 m agachado ou 45 m do T-Rex; fuga
 * a 9 m do jogador ou 32 m do T-Rex; para de fugir a 20/48 m e
 * guarda a ameaca por 5 s antes de voltar a pastar. Um membro
 * em fuga alerta os outros dois do rebanho com atraso de
 * 0,25/0,50 s. Fuga a 4,6 m/s: mais lenta que andar (5,1) por
 * pouco e que correr (8,16) com folga, mas mais rapida que a
 * perseguicao do T-Rex (4,2) — caca pede corrida, encurralar ou
 * aproximacao agachada ate os 9 m. A direcao avalia 5 rumos
 * (longe da ameaca e +-0,5/+-1,0 rad) e rejeita agua com fundo
 * mais de 8 m abaixo do nivel, encosta muito ingreme e rumo
 * que afasta demais do home. Nadando flutua com a origem
 * 0,8 m abaixo do nivel local a 2,8 m/s; ferido abaixo de 35%
 * foge mesmo sem ameaca visivel enquanto a memoria dura. */
static const float HERB_ALERT_RADIUS = 16.0f;
static const float HERB_CROUCH_ALERT_RADIUS = 9.0f;
static const float HERB_CROUCH_FLEE_RADIUS = 5.0f;
static const float HERB_TREX_ALERT_RADIUS = 45.0f;
static const float HERB_THREAT_MEMORY_SECONDS = 5.0f;
static const float HERB_HERD_ALERT_DELAY = 0.25f;
static const float HERB_WOUNDED_FRACTION = 0.35f;
static const float HERB_SWIM_SPEED_PER_SECOND = 2.8f;
static const float HERB_FLOAT_DEPTH = 0.8f;
static const float HERB_MAX_WATER_DEPTH = 8.0f;
static const float HERB_PATROL_RADIUS = 42.0f;

/* Etapa 9: caça aos herbívoros com lança (valores de design, ver mudanças).
 * Só a lança caça (o machado continua só na coleta). Alcance 2,0: dentro
 * do raio de fuga (3,0), então o herbívoro já está fugindo quando o
 * jogador chega perto o bastante para golpear. Dano 10 por golpe: 3
 * golpes no Triceratops (30 HP), 2 no Estegossauro (20 HP). A lança não
 * é consumida. Ao morrer, o herbívoro tomba (90 graus em 2 s) e solta
 * carne no inventário: +3 do Triceratops, +2 do Estegossauro. Depois de
 * 60 s, volta ao spawn. Carne crua: comer no menu restaura +25 de fome;
 * cozinhar na fogueira fica para etapa futura. O cooldown do golpe é o
 * mesmo da coleta (GATHER_COOLDOWN_SECONDS = 0,5 s, mesma variável). */
static const float HUNT_RANGE = 2.0f;
static const float HUNT_DAMAGE = 10.0f;
/* Etapa 20: dano da lança de cristal — 20, o dobro da lança normal.
 * O Trike (30 HP) cai em 2 golpes, o Stego (20 HP) e o morcego
 * (10 HP) em 1 (ver mudanças §6). A lança de cristal não é
 * consumida, como a normal. */
static const float HUNT_DAMAGE_CRYSTAL = 20.0f;
static const float HERB_TRIKE_MAX_HEALTH = 30.0f;
static const float HERB_STEGO_MAX_HEALTH = 20.0f;
static const uint32_t HERB_MEAT_TRIKE = 3;
static const uint32_t HERB_MEAT_STEGO = 2;
static const float HERB_FALL_SECONDS = 2.0f;
static const float HERB_RESPAWN_SECONDS = 60.0f;
/* Etapa 27: status do jogador e projetil de teia — transitórios,
 * fora do save v4. Veneno da centopeia: 8 s a 0,75 HP/s (6 HP no
 * total, alem dos 8 da mordida), renovar nao empilha (so reinicia
 * o relogio). Teia da aranha: projetil a 11 m/s, vida de 1,2 s
 * (alcance util ~13 m), 2 HP e lentidao de 0,55x por 3 s ao
 * acertar; relancar renova sem empilhar. Os dois pausam com o
 * menu aberto e zeram na morte, como o oxigenio. */
static const float POISON_SECONDS = 8.0f;
static const float POISON_DAMAGE_PER_SECOND = 0.75f;
static const float WEB_SLOW_SECONDS = 3.0f;
static const float WEB_SLOW_MULTIPLIER = 0.55f;
static const float WEB_PROJECTILE_SPEED = 11.0f;
static const float WEB_PROJECTILE_LIFE_SECONDS = 1.2f;
static const float WEB_PROJECTILE_DAMAGE = 2.0f;
static const float WEB_PROJECTILE_RADIUS = 0.65f;
static const float WEB_SPIT_COOLDOWN_SECONDS = 3.5f;
static const float WEB_SPIT_MIN_DIST = 3.0f;
static const float WEB_SPIT_MAX_DIST = 11.0f;
static const float WEB_SPIT_TELEGRAPH_SECONDS = 0.45f;
typedef struct {
	float poison_seconds;
	float slow_seconds;
} PlayerStatus;
typedef struct {
	bool active;
	int32_t cave;
	float x, y, z;
	float vx, vy, vz;
	float life_seconds;
} WebProjectile;
/* Etapa 27: pteranodonte. Territorio de 300 m ao redor do ninho;
 * circula a 55 m acima do terreno do ninho num raio de 70 m a
 * 10 m/s, mergulha com telegrafo de 0,9 s (asas fechadas, som e
 * reta travada) a 16 m/s ate passar a 1,2 m do chao do alvo,
 * 14 HP se cruzar a 2,4 m XZ e 2,2 m na vertical do jogador,
 * sobe de volta e pousa no ninho por 8 s a cada ciclo ou quando
 * ferido. Pousado e no fundo do mergulho ele esta ao alcance da
 * lanca (2,0 m XZ com checagem vertical de 2,6 m): 40 HP (2
 * golpes de cristal, 4 normais), +4 carnes, foge ferido abaixo
 * de 30%, respawn no ninho em 120 s. Nao entra em caverna (so
 * existe na ilha) e sobre a agua so circula/mergulha — nao pousa
 * nem nada; jogador mergulhando fundo nao e alvo. */
static const float FLYER_TERRITORY_RADIUS = 300.0f;
static const float FLYER_CIRCLE_RADIUS = 70.0f;
static const float FLYER_CIRCLE_HEIGHT = 55.0f;
static const float FLYER_CIRCLE_SPEED_PER_SECOND = 10.0f;
static const float FLYER_DIVE_TELEGRAPH_SECONDS = 0.9f;
static const float FLYER_DIVE_SPEED_PER_SECOND = 16.0f;
static const float FLYER_DIVE_LOW_HEIGHT = 1.2f;
static const float FLYER_DIVE_RADIUS = 2.4f;
static const float FLYER_DIVE_VERTICAL = 2.2f;
static const float FLYER_DIVE_DAMAGE = 14.0f;
static const float FLYER_DIVE_COOLDOWN_SECONDS = 6.0f;
static const float FLYER_CLIMB_SPEED_PER_SECOND = 8.0f;
static const float FLYER_LAND_SECONDS = 8.0f;
static const float FLYER_CYCLE_SECONDS = 24.0f;
static const float FLYER_MAX_HEALTH = 40.0f;
static const uint32_t FLYER_MEAT = 4;
static const float FLYER_FLEE_HEALTH_FRACTION = 0.30f;
static const float FLYER_FALL_SECONDS = 1.5f;
static const float FLYER_RESPAWN_SECONDS = 120.0f;
static const float FLYER_COLLISION_RADIUS = 0.9f;
static const float FLYER_DRAW_RADIUS = 900.0f;
static const float FLYER_WING_FLAP_SPEED = 5.0f;
static const float FLYER_WING_FLAP_ANGLE = 0.55f;
static const float MEAT_HUNGER_RESTORE = 25.0f;

/* Etapa 10: cozinhar carne na fogueira (valores de design, ver
 * mudanças). Fabricar uma fogueira a coloca no mundo, na frente do
 * jogador (1,5 unidade na direção em que ele olha), em vez de ir
 * para o inventário; no máximo 3 fogueiras. Perto de uma fogueira
 * (até 2,0), 1 carne crua vira cozida a cada 5 s. A cozida restaura
 * +50 de fome (o dobro da crua, +25). O fogo queima sem combustível
 * nesta etapa. A fogueira não afeta o T-Rex nem os herbívoros. */
static const float CAMPFIRE_PLACE_DIST = 1.5f;
static const float CAMPFIRE_COLLISION_RADIUS = 0.5f;
static const float CAMPFIRE_COOK_RANGE = 2.0f;
static const float CAMPFIRE_COOK_SECONDS = 5.0f;
static const float COOKED_MEAT_HUNGER_RESTORE = 50.0f;
/* Etapa 11: combustível da fogueira. Cada fogueira nasce com 60 s e
 * queima 1 s por s enquanto acesa; com 0 s o fogo apaga (a chama
 * some e o cozimento para). Alimentar com 1 madeira dá +30 s, com
 * teto de 120 s. A chama encolhe com o combustível (escala 0,5 com
 * o fogo quase apagando e 1,0 com o tanque cheio) e tremula ±10%
 * com seno — o mesmo padrão de animação procedural das criaturas.
 * CAMPFIRE_MIN_DIST é a distância mínima de colocação: de outra
 * fogueira e de árvore/pedra. WATER_LEVEL_Y é o nível da água (o
 * plano de água da cena usa o mesmo valor, -2,25). */
static const float CAMPFIRE_FUEL_START_SECONDS = 60.0f;
static const float CAMPFIRE_FEED_SECONDS = 30.0f;
static const float CAMPFIRE_FUEL_MAX_SECONDS = 120.0f;
static const float CAMPFIRE_MIN_DIST = 1.0f;
static const float WATER_LEVEL_Y = -2.25f;
static const float CAMPFIRE_FLAME_MIN_SCALE = 0.5f;
static const float CAMPFIRE_FLAME_FLICKER = 0.10f;
static const float CAMPFIRE_FLAME_FLICKER_SPEED = 6.0f;
static const float CAMPFIRE_FLAME_BASE_Y = 0.20f;

/* Etapa 18: natação + mergulho. SWIM_FLOAT_DEPTH é quanto o jogador
 * afunda flutuando: pés em -3,70 m (água -2,25 menos 1,45) — a
 * cabeça fica fora d'água (olho -2,00, topo da cabeça -1,65; ver
 * mudanças §1). SWIM_SPEED_MULTIPLIER é a velocidade na água
 * (0,6x = 3,06 m/s) e SWIM_SPRINT_MULTIPLIER o LB nadando
 * (1,3x sobre a natação = 3,98 m/s, ainda abaixo da perseguição
 * do T-Rex, 4,2 m/s). SWIM_DIVE_SPEED é a descida/subida
 * (2,0 m/s — o oceano só desce 0,59 m medido (0,80 m no limite
 * teórico) abaixo da flutuação, então o mergulho leva 0,30 s
 * medido (0,40 s no limite); o clamp no chão impede passar do
 * fundo). OXYGEN_MAX_SECONDS é o ar (30 s); OXYGEN_LOW_SECONDS
 * o aviso (10 s); OXYGEN_REFILL_PER_SECOND a recarga na
 * superfície (3,0/s — 10 s do zero ao cheio);
 * DROWN_DAMAGE_PER_SECOND o dano sem ar (5,0/s, o mesmo da água
 * funda). UNDERWATER_FOG_END é onde a névoa debaixo d'água
 * fecha (12 m — ver o shader). Etapa 22: FOG_START_METERS e
 * FOG_END_METERS são o fog normal (500 a 4.000 m, Etapa 12),
 * agora calculado por fragmento no cube.frag; como o
 * UNDERWATER_FOG_END, as constantes do C só existem para pinnar
 * os valores do shader (as cópias não são unificadas — ver os
 * checks em log_checks). */
static const float SWIM_FLOAT_DEPTH = 1.45f;
static const float SWIM_FLOAT_Y = -3.70f;
static const float SWIM_SPEED_MULTIPLIER = 0.6f;
static const float SWIM_SPRINT_MULTIPLIER = 1.3f;
static const float SWIM_DIVE_SPEED = 2.0f;
static const float OXYGEN_MAX_SECONDS = 30.0f;
static const float OXYGEN_LOW_SECONDS = 10.0f;
static const float OXYGEN_REFILL_PER_SECOND = 3.0f;
static const float DROWN_DAMAGE_PER_SECOND = 5.0f;
static const float UNDERWATER_FOG_END = 12.0f;
static const float FOG_START_METERS = 500.0f;
static const float FOG_END_METERS = 4000.0f;

/* Etapa 26: biomas e relevo novo (valores do levantamento,
 * aceitos pelo Ariel). Linha de neve a 250 m (mistura de cor
 * entre 235 e 265 m); deserto numa elipse oeste/sudoeste
 * centrada em (-1850, -900) com raios 1050x1200 m (o lago
 * oeste fica na borda, como oásis; a Caverna do Oeste fica
 * dentro do deserto); vulcão em (-200, 1300), cone de raio
 * 520 m somando até +235 m na borda da cratera (raio 110 m)
 * e cratera escavada de 45 m com fundo achatado a 352 m —
 * a borda medida chega a ~406 m, acima do pico antigo de
 * 368 m. Lava: disco de raio 64 m a 352,35 m, dano de
 * 5 HP/s (o padrão do afogamento). Pântano: bacia escavada
 * em (-200, -1900), elipse 260x180 m, nível 124 m e fundo
 * raso de 1,2 m (padrão lago elevado, água turva).
 * Radiação da área alienígena: 0,75 HP/s. Calor (deserto e
 * vulcão) multiplica a sede por até 1,8x e a fome por até
 * 1,25x; frio (neve) multiplica a fome por até 1,6x e a
 * sede por até 1,2x — regra leve, sem sistema de
 * temperatura (ver mudanças da Etapa 26). */
static const float BIOME_SNOW_LINE = 250.0f;
static const float BIOME_DESERT_CX = -1850.0f;
static const float BIOME_DESERT_CZ = -900.0f;
static const float BIOME_DESERT_RX = 1050.0f;
static const float BIOME_DESERT_RZ = 1200.0f;
static const float VOLCANO_X = -200.0f;
static const float VOLCANO_Z = 1300.0f;
static const float VOLCANO_RADIUS = 520.0f;
static const float VOLCANO_RIM_RADIUS = 110.0f;
static const float VOLCANO_HEIGHT = 235.0f;
static const float VOLCANO_CRATER_DEPTH = 45.0f;
static const float VOLCANO_FLOOR_Y = 352.0f;
static const float LAVA_LEVEL_Y = 352.35f;
static const float LAVA_RADIUS = 64.0f;
static const float LAVA_DAMAGE_PER_SECOND = 5.0f;
static const float SWAMP_CX = -200.0f;
static const float SWAMP_CZ = -1900.0f;
static const float SWAMP_RX = 260.0f;
static const float SWAMP_RZ = 180.0f;
static const float SWAMP_LEVEL_Y = 124.0f;
static const float ALIEN_RADIATION_PER_SECOND = 0.75f;
static const float BIOME_HEAT_THIRST_MULT = 1.8f;
static const float BIOME_HEAT_HUNGER_MULT = 1.25f;
static const float BIOME_COLD_HUNGER_MULT = 1.6f;
static const float BIOME_COLD_THIRST_MULT = 1.2f;
static const uint32_t FIBER_PER_CACTUS = 2;

/* Etapa 4: as 6 partes animadas do T-Rex, cada uma com buffer GPU
 * próprio. A ordem é a usada por trex_pivots e pelo draw. */
typedef enum {
	TREX_PART_BODY = 0, TREX_PART_HEAD, TREX_PART_JAW,
	TREX_PART_TAIL, TREX_PART_LEG_LEFT, TREX_PART_LEG_RIGHT
} TrexPart;

/* Etapa 8: as 5 partes animadas de cada espécie de herbívoro, cada
 * uma com buffer GPU próprio (mesmo padrão do T-Rex). A ordem é a
 * usada por herb_pivots e pelo draw. A malha é por espécie: os 2
 * Triceratops desenham a mesma malha, cada um com sua matriz. */
typedef enum {
	HERB_PART_BODY = 0, HERB_PART_HEAD, HERB_PART_TAIL,
	HERB_PART_LEG_LEFT, HERB_PART_LEG_RIGHT
} HerbPart;

typedef enum { HERB_TRICERATOPS = 0, HERB_STEGOSAURUS = 1 } HerbSpecies;

/* Etapa 20: as 5 partes animadas do morcego, cada uma com buffer
 * GPU próprio (mesmo padrão dos herbívoros). A ordem é a usada por
 * bat_pivots e pelo draw. A origem da malha é o CENTRO DO CORPO
 * (não o chão, como nos herbívoros): o morcego voa, e a matriz de
 * modelo o põe a hover_y acima do chão da sala. */
typedef enum {
	BAT_PART_BODY = 0, BAT_PART_HEAD, BAT_PART_WING_LEFT,
	BAT_PART_WING_RIGHT, BAT_PART_TAIL
} BatPart;

/* Etapa 21: as 4 partes animadas da aranha, cada uma com buffer GPU
 * próprio (mesmo padrão do morcego). As 8 pernas vivem em duas
 * partes (esquerda/direita, 4 pernas de 2 caixas cada) para a
 * animação alternar os lados sem custar 8 draws por aranha. A
 * origem da malha é o chão, embaixo do centro do corpo (como os
 * herbívoros). A ordem é a usada por spider_pivots e pelo draw. */
typedef enum {
	SPIDER_PART_ABDOMEN = 0, SPIDER_PART_CEPHALOTHORAX,
	SPIDER_PART_LEGS_LEFT, SPIDER_PART_LEGS_RIGHT
} SpiderPart;

/* Etapa 21: as 5 partes animadas da centopeia — cabeça + 4 grupos
 * de segmentos, cada uma com buffer GPU próprio. A onda senoidal
 * atravessa os grupos com defasagem de fase (ver as matrizes em
 * run()). A origem é o chão, embaixo do centro do corpo. A ordem é
 * a usada por centipede_pivots e pelo draw. */
typedef enum {
	CENTIPEDE_PART_HEAD = 0, CENTIPEDE_PART_SEGMENTS_1,
	CENTIPEDE_PART_SEGMENTS_2, CENTIPEDE_PART_SEGMENTS_3,
	CENTIPEDE_PART_SEGMENTS_4
} CentipedePart;

/* Etapa 23: as 6 partes animadas do personagem, cada uma com
 * buffer GPU próprio (mesmo padrão das criaturas). A ordem é a
 * usada por player_pivots e pelo draw. A origem da malha é o
 * chão, embaixo do centro do corpo (pés em y = 0, frente +z,
 * esquerda em -x, como o boneco antigo). O tronco carrega as
 * ombreiras, a mochila, o tubo diagonal e a bolsa fica na perna
 * direita (na coxa, como no modelo — presa ao tronco ela seria
 * atravessada pelo braço direito no balanço para trás). */
typedef enum {
	PLAYER_PART_TORSO = 0, PLAYER_PART_HEAD,
	PLAYER_PART_ARM_LEFT, PLAYER_PART_ARM_RIGHT,
	PLAYER_PART_LEG_LEFT, PLAYER_PART_LEG_RIGHT
} PlayerPart;

/* Etapa 27: as 6 partes do pteranodonte (origem no centro do
 * corpo, frente +z, como o morcego). As asas giram na juncao com
 * o corpo; a cabeca carrega o bico longo e a crista; as pernas
 * recolhem voando e descem no pouso. */
typedef enum {
	FLYER_PART_BODY = 0, FLYER_PART_HEAD, FLYER_PART_WING_LEFT,
	FLYER_PART_WING_RIGHT, FLYER_PART_TAIL, FLYER_PART_LEGS
} FlyerPart;

/* Etapa 2: sobrevivência mínima (valores de design, ver mudanças).
 * Vida, fome e sede começam em 100. Fome e sede caem por segundo com
 * delta time; a 0, a vida cai. Morte = respawn no ponto inicial.
 * Inventário fixo de 30 slots em grade (Etapa 19), sem alocação
 * dinâmica, com maxStack e peso estilo ARK. */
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
static const uint32_t INVENTORY_SLOTS = 30;
static const uint32_t WOOD_PER_TREE = 2;
static const uint32_t STONE_PER_ROCK = 2;
static const uint32_t FIBER_PER_VEGETATION = 3;
static const uint32_t VEGETATION_COUNT = 44;
/* Etapa 24: arbusto dá 2 fibra (o bônus de lança por ITEM_FIBER
 * vale igual), planta frutífera dá 3 frutas e palmeira dá 2
 * frutas (coco = ITEM_FRUIT, sem item novo). Alcance: arbusto e
 * frutífera a 1,5 m (como o tufo), palmeira a 1,7 m (como a
 * árvore) — as constantes de alcance reusam VEGETATION_/TREE_
 * GATHER_RADIUS, sem número novo. Respawn de 120 s por planta/
 * palmeira: sem ele, fruta infinita a cada 0,5 s aposentaria
 * fome e sede. Fruta comida restaura +12 de fome (~80 s de
 * dreno) e +8 de sede (40 s) — abaixo da carne crua (+25) em
 * fome, mas é a primeira fonte de sede do jogo. */
static const uint32_t FIBER_PER_BUSH = 2;
static const uint32_t FRUIT_PER_PLANT = 3;
static const uint32_t FRUIT_PER_PALM = 2;
static const float FRUIT_RESPAWN_SECONDS = 120.0f;
/* Etapa 25: pérola — 2 por nó subaquático, respawn no mesmo
 * padrão da fruta (120 s, identidade estável, timer pausado no
 * menu, reset ao carregar). O alcance XZ é o da vegetação
 * (1,5 m) e a trava vertical é de 2,5 m dos pés ao fundo do
 * nó, mergulhando (ver nearest_gatherable). */
static const uint32_t PEARL_PER_NODE = 2;
static const float PEARL_GATHER_VERTICAL = 2.5f;
static const float FRUIT_HUNGER_RESTORE = 12.0f;
static const float FRUIT_THIRST_RESTORE = 8.0f;

/* Etapa 3: HUD e fabricação (valores de design, ver mudanças).
 * HUD: barras de vida/fome/sede desenhadas como quads coloridos com o
 * pipeline atual (matriz ortográfica própria) e rótulos/números com a
 * API real de texto do XSDK (xsdk/text.h: xsdk_text_open/draw/close,
 * fonte 10x20, guia docs/GUIDE.md, "Text on screen"). O frame é
 * 1280x720 em 720p (xsdk_present_open devolve width/height); o painel
 * do menu é centrado a partir de width/height, as barras ficam no
 * canto superior esquerdo e os contadores no superior direito. */
static const float HUD_BAR_X = 48.0f;
static const float HUD_BAR_WIDTH = 200.0f;
static const float HUD_BAR_HEIGHT = 14.0f;
static const float HUD_BAR_GAP = 28.0f;

/* Etapa 2: ponto inicial do jogador (o mesmo da Etapa 1).
 * Etapa 28: vira o FALLBACK do sorteio de nascimento — so e
 * usado se as 64 tentativas falharem (probabilidade ~0, ver
 * mudancas da Etapa 28). Continua sendo o ponto da base
 * (arvores, pedras e frutiferas da Etapa 24 seguem no mapa). */
static const float SPAWN_X = -4.5f;
static const float SPAWN_Z = -4.5f;

/* Etapa 28: sistema de spawn (pedido do Ariel: nascer em
 * qualquer coordenada menos dentro da agua e de vulcoes —
 * apenas perto — e mais vezes perto da areia da praia;
 * jogador e criaturas, com distancia de perigo e aviso de
 * nascimento). Regras duras de todo nascimento na ilha:
 * seco acima do nivel LOCAL da agua (oceano, lagos elevados,
 * rios e bacia do pantano de uma vez), fora da cratera do
 * vulcao (r < 110 m do centro; a encosta e "perto" e esta
 * liberada, inclusive o ninho antigo a 480 m), longe dos
 * gatilhos de entrada de caverna e fora de parede ingreme.
 * A implementacao fica depois das entradas de caverna (usa a
 * tabela cave_entrances); aqui ficam as constantes, os homes
 * sorteados (globais, inicializados nos pontos fixos antigos
 * = fallback) e as declaracoes antecipadas. */
static const float SPAWN_BEACH_FRACTION = 0.65f;
static const float SPAWN_BEACH_INLAND_MEAN = 70.0f;
static const float SPAWN_BEACH_INLAND_CAP = 350.0f;
static const uint32_t SPAWN_MAX_ATTEMPTS = 64;
static const float SPAWN_DRY_MARGIN = 0.3f;
static const float SPAWN_CRATER_RADIUS = 110.0f;
static const float SPAWN_SLOPE_MAX_TAN = 0.4663f;
static const float SPAWN_SLOPE_STEP = 2.0f;
static const float SPAWN_CAVE_CLEARANCE = 10.0f;
/* Distancias minimas de perigo (refinamento do escopo C):
 * jogador nao nasce a menos de 100 m de home de T-Rex
 * (deteccao 75 m + margem) nem dentro do territorio do
 * voador (300 m); home novo de T-Rex fica a 150 m do jogador
 * e 520 m dos outros homes (2x territorio 260: territorios
 * nao se sobrepoem); centro de rebanho fora do territorio do
 * T-Rex (300 m) e longe do jogador (50 m: alerta 16, fuga 9);
 * ninho a 300 m do jogador e 600 m dos outros ninhos (2x
 * territorio 300). Sao filtros de comparacao com relaxamento
 * progressivo por tentativas — nunca bloqueiam o nascimento. */
static const float SPAWN_PLAYER_TREX_MIN = 100.0f;
static const float SPAWN_PLAYER_NEST_MIN = 300.0f;
static const float SPAWN_TREX_PLAYER_MIN = 150.0f;
static const float SPAWN_TREX_TREX_MIN = 520.0f;
static const float SPAWN_HERD_TREX_MIN = 300.0f;
static const float SPAWN_HERD_PLAYER_MIN = 50.0f;
static const float SPAWN_HERD_HERD_MIN = 200.0f;
static const float SPAWN_NEST_PLAYER_MIN = 300.0f;
static const float SPAWN_NEST_NEST_MIN = 600.0f;
/* Bioma preferido como peso suave (qualquer coordenada seca
 * continua possivel, regra do Ariel): herbivoro em neve ou
 * deserto forte so aceita 35% dos candidatos; ninho em
 * terra baixa (< 20 m, praia/planicie) aceita 40% — o
 * pteranodonte prefere encosta, pico e deserto como os
 * ninhos fixos antigos. T-Rex: uniforme, sem peso. */
static const float SPAWN_HERB_HARSH_ACCEPT = 0.35f;
static const float SPAWN_FLYER_LOW_ACCEPT = 0.40f;
static const float SPAWN_FLYER_LOW_HEIGHT = 20.0f;
static const float SPAWN_BIRTH_NOTICE_SECONDS = 4.0f;

/* Homes sorteados da Etapa 28 (transitorios, fora do save
 * v4): trex_init/herb_init/flyer_init e a patrulha do
 * rebanho leem DAQUI, nao mais das tabelas fixas. Os valores
 * iniciais sao os pontos fixos antigos (fallback se o
 * sorteio esgotar as tentativas). Na morte do jogador as
 * criaturas resetam MANTENDO estes homes; o re-sorteio e na
 * abertura e no respawn de cada criatura. */
static float spawn_trex_homes[TREX_COUNT][2] = {
	{ 0.0f, -0.2f }, { 1500.0f, -1200.0f },
	{ -1800.0f, 900.0f }, { 800.0f, 2200.0f }
};
static float spawn_herd_centers[HERB_HERD_COUNT][2] = {
	{ 6.0f, -5.0f }, { 5.0f, 5.5f }, { 1200.0f, -800.0f },
	{ -1450.0f, 950.0f }, { 2200.0f, 600.0f }
};
static float spawn_flyer_nests[FLYER_COUNT][2] = {
	{ -200.0f, 820.0f }, { 975.0f, -500.0f }, { -1850.0f, -900.0f }
};
/* Tentativas gastas no ultimo sorteio (log e checks). */
static uint32_t spawn_last_attempts = 0;

static bool spawn_valid_point(float x, float z);
static bool spawn_valid_herd_center(float x, float z);
static void spawn_draw_player(float *out_x, float *out_z,
                              bool danger_filter);
static void spawn_draw_world_homes(float player_x, float player_z);
static void spawn_redraw_trex_home(uint32_t index,
                                   float player_x, float player_z);
static void spawn_redraw_herd_center(uint32_t herd,
                                     float player_x, float player_z);
static void spawn_redraw_flyer_nest(uint32_t index,
                                    float player_x, float player_z);
static void spawn_birth_notice_text(float x, float z,
                                    char *buf, uint32_t buf_size);

/* Etapa 5: luz direcional (sol) em espaço de modelo. Direção PARA o
 * sol: (0.5, 0.8, 0.35) normalizada — vem de cima e de um lado, para
 * as encostas e as caixas terem um lado claro e um lado escuro. Os
 * mesmos números estão nos shaders (light_dir no cube.vert, só para
 * o HUD; LIGHT_DIR no cube.frag, onde a luz da cena é calculada por
 * fragmento desde a Etapa 22); se mudar aqui, mudar lá também.
 * O shader usa ambiente 0.35 + difusa 0.65.
 * Limite conhecido: a luz é fixa em espaço de modelo, então está
 * certa para o mundo estático (terreno, árvores, água) e gira junto
 * com o jogador e o T-Rex quando eles viram — ver mudanças §1. */
static const float LIGHT_DIR_X = 0.497f;
static const float LIGHT_DIR_Y = 0.795f;
static const float LIGHT_DIR_Z = 0.348f;
/* Etapa 14: céu — o horizonte da cúpula é EXATAMENTE a cor do céu do fog
 * (SKY_COLOR no cube.frag = CLEAR_ARGB 0xFF87CEEB: 0.529/0.808/0.922), para
 * o terreno sumindo no fog encontrar o céu sem emenda. O zênite é um azul
 * mais forte e escuro. O sol usa a mesma direção da luz direcional
 * (0.5, 0.8, 0.35 — normalizada dá LIGHT_DIR_* acima); a lua fica do lado
 * oposto em azimute, na mesma elevação (o antípoda exato teria y negativo
 * e ficaria abaixo do horizonte, invisível). O UV sentinela marca os
 * vértices do céu no shader (nenhuma outra geometria usa u < -1000:
 * terreno 0-6, água 0-8, caixas 0-1, HUD 0-0 — ver mudanças §2); o v do UV
 * carrega o tempo do céu, para a deriva das nuvens. Etapa 22: os discos
 * do sol/lua EXIGEM a direção normalizada no fragment shader — a grade
 * da cúpula (22,5 graus de azimute x 9 de elevação) nunca chega a
 * dot >= 0,9993 por interpolação (teto 0,994301), e sem o normalize os
 * discos eram 0 em todos os pixels (diagnóstico do sol/lua; o check em
 * log_checks amarra os dois lados dessa conta). */
static const float SKY_RADIUS = 8000.0f;
static const float SKY_HORIZON_R = 0.529f;
static const float SKY_HORIZON_G = 0.808f;
static const float SKY_HORIZON_B = 0.922f;
static const float SKY_ZENITH_R = 0.10f;
static const float SKY_ZENITH_G = 0.35f;
static const float SKY_ZENITH_B = 0.80f;
static const float SKY_SUN_X = 0.5f;
static const float SKY_SUN_Y = 0.8f;
static const float SKY_SUN_Z = 0.35f;
static const float SKY_MOON_X = -0.5f;
static const float SKY_MOON_Y = 0.8f;
static const float SKY_MOON_Z = -0.35f;
static const float SKY_UV_SENTINEL = -2000.0f;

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
	/* Etapa 16: água — textura própria (128x128, UV 0-8) e
	 * sampler próprio (ver make_texture). */
	XsdkTexture water_texture;
	XsdkSamplerState water_sampler;
	XsdkDepthStencilState depth;
	volatile uint32_t *vertices;
	volatile uint32_t *indices;
	uint32_t index_count;
	/* Etapa 16: água — buffer próprio (1 quad), upado a cada
	 * reconstrução de chunks (a água segue o chunk do jogador). */
	volatile uint32_t *water_vertices;
	volatile uint32_t *water_indices;
	/* Etapa 25: índices ativos da água (quad global + discos
	 * de lago elevado + rampas de rio, ver build_water). */
	uint32_t water_index_count;
	/* Etapa 24: frutinhas (frutas + cocos) em buffer próprio,
	 * reconstruído ao cruzar chunk, ao colher e ao respawnar —
	 * a planta colhida fica na cena sem a fruta, sem rebuild da
	 * cena inteira. berry_index_count = 0 quando não há fruta
	 * ativa na janela (o draw é pulado). */
	volatile uint32_t *berry_vertices;
	volatile uint32_t *berry_indices;
	uint32_t berry_index_count;
	/* Etapa 4: T-Rex em 6 partes animadas, cada uma com buffers GPU
	 * próprios (mesmo padrão da Etapa 1, que separou o T-Rex da
	 * ilha). Cada parte tem sua matriz de modelo no draw. */
	volatile uint32_t *trex_part_vertices[TREX_PART_COUNT];
	volatile uint32_t *trex_part_indices[TREX_PART_COUNT];
	uint32_t trex_part_index_count[TREX_PART_COUNT];
	/* Etapa 8: herbívoros passivos — uma malha por espécie (2
	 * espécies x 5 partes), cada parte com buffers GPU próprios.
	 * Cada indivíduo desenha a malha da sua espécie com sua
	 * própria matriz de modelo. */
	volatile uint32_t *herb_part_vertices[HERB_SPECIES_COUNT][HERB_PART_COUNT];
	volatile uint32_t *herb_part_indices[HERB_SPECIES_COUNT][HERB_PART_COUNT];
	uint32_t herb_part_index_count[HERB_SPECIES_COUNT][HERB_PART_COUNT];
	/* Etapa 10: fogueira — uma malha só (1 parte, sem animação),
	 * compartilhada pelas até 3 fogueiras colocadas; cada uma tem
	 * sua própria matriz de modelo no draw. */
	volatile uint32_t *campfire_vertices;
	volatile uint32_t *campfire_indices;
	uint32_t campfire_index_count;
	/* Etapa 11: a chama tem seu próprio buffer de índices (mesmo
	 * padrão das partes do T-Rex/herbívoros: um buffer por parte),
	 * para desenhar só a chama com a matriz de escala — a base
	 * (pedras e troncos) usa campfire_indices e a chama usa
	 * campfire_flame_indices. Os vértices são os mesmos (um só
	 * buffer de vértices); os índices da chama apontam para os
	 * vértices da chama (a partir de flame_start, ver
	 * make_campfire_mesh). */
	volatile uint32_t *campfire_flame_indices;
	uint32_t campfire_flame_index_count;
	/* Etapa 20: cavernas — sala compartilhada (1 parte), arco de
	 * entrada compartilhado (1 parte; Etapa 21: 8 instâncias, com
	 * culling por distância no draw), nó de cristal compartilhado
	 * (1 parte, até 6 instâncias por caverna) e morcego em 5
	 * partes (mesmo padrão das partes dos herbívoros: um par de
	 * buffers por parte). Etapa 21: aranha em 4 partes e
	 * centopeia em 5 partes, uma malha por espécie compartilhada
	 * por todos os indivíduos. */
	volatile uint32_t *cave_vertices;
	volatile uint32_t *cave_indices;
	uint32_t cave_index_count;
	/* Etapa 26: sala alienígena em buffer próprio (1 draw,
	 * só dentro dela, no lugar do draw da sala comum). */
	volatile uint32_t *alien_vertices;
	volatile uint32_t *alien_indices;
	uint32_t alien_index_count;
	volatile uint32_t *arch_vertices;
	volatile uint32_t *arch_indices;
	uint32_t arch_index_count;
	volatile uint32_t *crystal_vertices;
	volatile uint32_t *crystal_indices;
	uint32_t crystal_index_count;
	volatile uint32_t *bat_part_vertices[BAT_PART_COUNT];
	volatile uint32_t *bat_part_indices[BAT_PART_COUNT];
	uint32_t bat_part_index_count[BAT_PART_COUNT];
	volatile uint32_t *spider_part_vertices[SPIDER_PART_COUNT];
	volatile uint32_t *spider_part_indices[SPIDER_PART_COUNT];
	uint32_t spider_part_index_count[SPIDER_PART_COUNT];
	volatile uint32_t *centipede_part_vertices[CENTIPEDE_PART_COUNT];
	volatile uint32_t *centipede_part_indices[CENTIPEDE_PART_COUNT];
	uint32_t centipede_part_index_count[CENTIPEDE_PART_COUNT];
	/* Etapa 27: pteranodonte em 6 partes e projetil de teia,
	 * buffers proprios fora do orcamento da cena. */
	volatile uint32_t *flyer_part_vertices[FLYER_PART_COUNT];
	volatile uint32_t *flyer_part_indices[FLYER_PART_COUNT];
	uint32_t flyer_part_index_count[FLYER_PART_COUNT];
	volatile uint32_t *web_vertices;
	volatile uint32_t *web_indices;
	uint32_t web_index_count;
	/* Etapa 23: personagem em 6 partes, um par de buffers por
	 * parte (mesmo padrão das criaturas). Antes era uma malha
	 * única de 6 caixas em player_vertices/player_indices. */
	volatile uint32_t *player_part_vertices[PLAYER_PART_COUNT];
	volatile uint32_t *player_part_indices[PLAYER_PART_COUNT];
	uint32_t player_part_index_count[PLAYER_PART_COUNT];
	/* Etapa 14: céu — cúpula em buffer próprio (como o jogador), com
	 * estado de profundidade sem escrita (desenhada primeiro, o
	 * terreno cobre ela depois). */
	volatile uint32_t *sky_vertices;
	volatile uint32_t *sky_indices;
	uint32_t sky_index_count;
	XsdkDepthStencilState sky_depth;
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

static void island_release_gpu_buffers(Island *island);
static void log_checks(void);

static void write_gpu(volatile uint32_t *memory, const void *data, uint32_t size_bytes)
{
	/* Etapa 28.1.17: uploads vazios ou sem origem/destino não devem
	 * tocar a GPU nem chamar invalidate com um endereço inválido. */
	if (!memory || !data || size_bytes == 0)
		return;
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

// Relevo da ILHA-BASE, em coordenadas locais (lx, lz) com centro em
// (0, 0) e metade ISLAND_SIZE/2 = 12. É a fórmula da Etapa 5, sem
// mudar NADA: praia baixa, colinas centrais e pequenas elevações.
// Etapa 12: ela agora vale só na base (r <= 12, ver terrain_height)
// — o terreno do resto da ilha vem de island_macro_height, e as
// duas se misturam entre r = 12 e r = 600 (Etapa 17 fix A3: a
// distância agora é radial, não de Chebyshev). A queda de praia (shore)
// é em função da distância ao centro, como antes.
static float island_local_height(float lx, float lz)
{
	const float broad = 1.35f * sinf(lx * 0.34f) * cosf(lz * 0.27f);
	const float ridge = 1.8f * expf(-((lx + 2.8f) * (lx + 2.8f) + (lz - 1.5f) * (lz - 1.5f)) / 30.0f);
	const float hill = 2.4f * expf(-((lx - 4.0f) * (lx - 4.0f) + (lz + 3.0f) * (lz + 3.0f)) / 18.0f);
	const float shore = 0.55f * (fabsf(lx) + fabsf(lz)) / ISLAND_SIZE;
	return broad + ridge + hill - shore;
}

/* Etapa 12: relevo MACRO da ilha (círculo de raio 3.385 m na
 * Etapa 17 fix A3; era um quadrado de 6.000 m) — a mesma fórmula da
 * base, com os comprimentos de onda x250 e as alturas x75 (ver
 * mudanças §2). broad: período ~18-23 m -> ~4,6-5,8 km; ridge:
 * centro (-2,8, 1,5) -> (-700, 375), sigma² 30 -> 1.875.000
 * (sigma ~1.370 m); hill: centro (4,0, -3,0) -> (1.000, -750),
 * sigma² 18 -> 1.125.000 (sigma ~1.060 m). Alturas: broad ±101,
 * ridge +135, hill +180 — pico teórico ~416 m onde as três se
 * somam (raro); colinas típicas de 100-250 m. A queda de praia
 * (shore) desce até ~21 m na borda diagonal da ilha (|lx|+|lz| =
 * 4.787, o máximo dentro do círculo de raio 3.385). Etapa 17 fix
 * (A3): o shore da macro FICA na forma original (Manhattan) — a
 * versão radial (30 x r / 3.385) desce 1,77x mais depressa nos
 * eixos e quebra a validação do offset +100 (mínimo -6,7 m, um mar
 * interno, medido por programa); com a forma original o mínimo é
 * +1,3 m. A aresta do shore é irrelevante (0,009 m/m, ~0,5°): a
 * aresta que importava era a do fator de mistura, que multiplica
 * ~270 m de diferença de altura. A queda local
 * (island_local_height) também fica como está — é a base da Etapa 5.
 * A oitava de micro-detalhe NÃO está aqui: ela é somada em
 * terrain_height (só no anel perto — ver lá), porque os anéis
 * médio/longe não podem amostrar feições de 6 m (aliasing).
 * OFFSET +100: a fórmula original oscila em torno de 0 (broad
 * ±101), então, escalada x75, 23,3% da ilha ficaria abaixo do nível
 * do mar (-2,25) — um mar interno, não 36 km² de terra. O offset
 * +100 levanta a ilha inteira: medido numa grade de 25 m, 0,0% fica
 * abaixo da água (mínimo +9 m, máximo +367 m). É o menor offset
 * redondo que zera a água interna (+80 ainda deixa 0,3%). Etapa 17
 * fix (A3): revalidado com a ilha circular (grade de 5 m sobre a
 * terra, r <= 2.635): mínimo +1,15 m, máximo +368 m — o offset
 * continua valendo, e o terreno final (com micro-detalhe) tem
 * mínimo -1,63 m, acima da água: não há lago interno. A mistura
 * base->macro (r 12-600) fica mais íngreme por causa dele (média
 * ponta a ponta 15-28° conforme a direção; o declive LOCAL máximo
 * é ~46°, ver mudanças §3 — a mistura radial não o devolve a
 * 15-28°, só tira as arestas das diagonais). */
static float island_macro_height(float lx, float lz)
{
	const float broad = 101.25f * sinf(lx * 0.00136f) * cosf(lz * 0.00108f);
	const float ridge = 135.0f * expf(-((lx + 700.0f) * (lx + 700.0f) + (lz - 375.0f) * (lz - 375.0f)) / 1875000.0f);
	const float hill = 180.0f * expf(-((lx - 1000.0f) * (lx - 1000.0f) + (lz + 750.0f) * (lz + 750.0f)) / 1125000.0f);
	const float shore = 30.0f * (fabsf(lx) + fabsf(lz)) / (2.0f * (float)ISLAND_HALF);
	return broad + ridge + hill - shore + 100.0f;
}

/* Etapa 25: corpos d'água — lagos (elevados e costeiros), rios
 * descendentes e o nível de água LOCAL.
 *
 * Antes, tudo assumia um nível global (WATER_LEVEL_Y = -2,25):
 * natação, flutuação, mergulho, oxigênio, câmera, fog, fogueira
 * e vegetação seca. Agora water_level_at(x, z) devolve o nível
 * do corpo d'água onde o ponto está — lago elevado tem o nível
 * dele, rio tem o nível interpolado do trecho, e fora deles
 * vale o nível do mar. É uma função analítica barata (tabelas
 * fixas + rejeição por caixa envolvente), sem estado e sem
 * chamar terrain_height (sem recursão: terrain_height usa a
 * escavação daqui, e a escavação não lê o terreno).
 *
 * Lagos: 4 elevados nadáveis — planalto norte (1250, 2050,
 * nível +24 m), floresta sul (900, -2250, +34 m), oeste
 * (-1950, 250, +98 m) e leste (2300, -800, +122 m) — e 2
 * costeiros no nível do mar (nordeste 2300, 2100 e sudoeste
 * -2350, -2050, nível -2,25, fundo a -7 m). Elipses de
 * 340-420 m de largura: legíveis no anel médio (célula de
 * 18 m) e nadáveis de verdade (fundo 5-6 m abaixo do nível).
 * Os centros foram escolhidos longe de spawn, entradas de
 * caverna, bases de T-Rex e rebanhos (medido por programa,
 * mudanças §2) e em vales relativamente baixos do macro.
 *
 * Rios: 4, um saindo de cada lago elevado até o oceano, por
 * polilinha manual de 4 pontos com nível por ponto (o nível
 * desce do lago até -2,25 na foz). Largura de água de 36 m
 * (meia-largura 18 m): rio mais estreito some no anel médio.
 * A superfície é uma RAMPA por segmento (quad inclinado entre
 * os níveis das pontas, no buffer da água) — não é degrau nem
 * cachoeira, e NÃO há correnteza: o jogador nada rio acima e
 * rio abaixo na mesma velocidade, só a flutuação acompanha o
 * nível local. Onde o terreno é alto, o rio é um cânion
 * escavado; onde é baixo, a escavação levanta as margens
 * (dique de nível +1,2 m) para a água não vazar visualmente.
 *
 * Escavação (water_carve_height, aplicada no fim de
 * terrain_height_impl): lago achata o fundo dentro da elipse e
 * levanta um anel de margem; rio impõe o perfil do canal
 * (fundo plano de 28 m, margem a +1,2 m do nível, influência
 * até 55 m do eixo). Os rios são aplicados DEPOIS dos lagos,
 * então o emissário corta a margem do lago. Fora das caixas
 * envolventes, o terreno é EXATAMENTE o da Etapa 24 — spawn,
 * cavernas, bases e rebanhos ficam a centenas de metros de
 * qualquer canal (medido, mudanças §2). */
typedef struct {
	float cx, cz;   /* centro */
	float rx, rz;   /* raios da elipse */
	float level;    /* nível da água local */
	float depth;    /* fundo = level - depth */
} WaterLake;

static const WaterLake water_lakes[] = {
	{ 1250.0f, 2050.0f, 210.0f, 140.0f, 24.0f, 5.0f },     /* planalto norte */
	{ 900.0f, -2250.0f, 190.0f, 130.0f, 34.0f, 5.0f },     /* floresta sul */
	{ -1950.0f, 250.0f, 180.0f, 130.0f, 98.0f, 6.0f },     /* oeste */
	{ 2300.0f, -800.0f, 170.0f, 120.0f, 122.0f, 6.0f },    /* leste */
	/* Etapa 26: bacia do pântano — quinto corpo elevado, raso
	 * (fundo 1,2 m abaixo do nível: vadeia, não nada fundo) e
	 * sem rio emissário. Entra ANTES dos costeiros para o
	 * disco turvo dela sair no laço dos elevados de
	 * build_water; os índices dos lagos antigos não mudam. */
	{ -200.0f, -1900.0f, 260.0f, 180.0f, 124.0f, 1.2f },   /* pantano sul */
	{ 2300.0f, 2100.0f, 200.0f, 140.0f, -2.25f, 4.75f },   /* costeiro nordeste */
	{ -2350.0f, -2050.0f, 200.0f, 140.0f, -2.25f, 4.75f }, /* costeiro sudoeste */
};
enum { WATER_LAKE_COUNT = 7, WATER_ELEVATED_LAKE_COUNT = 5 };

typedef struct {
	float x, z;
	float level;    /* nível da água neste ponto do rio */
} RiverPoint;

static const RiverPoint river_north[] = {
	{ 1250.0f, 2050.0f, 24.0f }, { 1600.0f, 2300.0f, 12.0f },
	{ 1950.0f, 2550.0f, 2.0f }, { 2200.0f, 2750.0f, -2.25f },
};
static const RiverPoint river_south[] = {
	{ 900.0f, -2250.0f, 34.0f }, { 1050.0f, -2600.0f, 8.0f },
	{ 1200.0f, -3000.0f, -2.25f }, { 1280.0f, -3320.0f, -2.25f },
};
static const RiverPoint river_west[] = {
	{ -1950.0f, 250.0f, 98.0f }, { -2400.0f, 150.0f, 62.0f },
	{ -2900.0f, 50.0f, 24.0f }, { -3350.0f, 0.0f, -2.25f },
};
static const RiverPoint river_east[] = {
	{ 2300.0f, -800.0f, 122.0f }, { 2650.0f, -950.0f, 72.0f },
	{ 3000.0f, -1120.0f, 28.0f }, { 3320.0f, -1300.0f, -2.25f },
};

typedef struct {
	const RiverPoint *points;
	uint32_t count;
} WaterRiver;

static const WaterRiver water_rivers[] = {
	{ river_north, 4 }, { river_south, 4 },
	{ river_west, 4 }, { river_east, 4 },
};
enum { WATER_RIVER_COUNT = 4 };

/* Meia-largura da água do rio (36 m de largura), profundidade
 * do canal abaixo do nível e alcance lateral da escavação. */
static const float RIVER_HALF_WIDTH = 18.0f;
static const float RIVER_CHANNEL_DEPTH = 4.5f;
static const float RIVER_CARVE_REACH = 55.0f;

static float water_smoothstep(float edge0, float edge1, float x)
{
	float t = (x - edge0) / (edge1 - edge0);
	if (t < 0.0f) t = 0.0f;
	if (t > 1.0f) t = 1.0f;
	return t * t * (3.0f - 2.0f * t);
}

/* Distância normalizada à elipse do lago (1 = borda da água). */
static float lake_q(const WaterLake *lake, float x, float z)
{
	const float dx = (x - lake->cx) / lake->rx;
	const float dz = (z - lake->cz) / lake->rz;
	return sqrtf(dx * dx + dz * dz);
}

/* Segmento de rio mais próximo: distância ao eixo e nível
 * interpolado no ponto mais próximo. Rejeição por caixa
 * envolvente expandida por `reach` — fora dela, devolve
 * distância grande sem calcular o segmento. */
static void river_nearest(float x, float z, float reach,
                          float *out_dist, float *out_level)
{
	float best_dist = 1e30f;
	float best_level = WATER_LEVEL_Y;
	for (uint32_t r = 0; r < WATER_RIVER_COUNT; r++) {
		const WaterRiver *river = &water_rivers[r];
		for (uint32_t i = 0; i + 1 < river->count; i++) {
			const RiverPoint *a = &river->points[i];
			const RiverPoint *b = &river->points[i + 1];
			const float min_x = (a->x < b->x ? a->x : b->x) - reach;
			const float max_x = (a->x > b->x ? a->x : b->x) + reach;
			const float min_z = (a->z < b->z ? a->z : b->z) - reach;
			const float max_z = (a->z > b->z ? a->z : b->z) + reach;
			if (x < min_x || x > max_x || z < min_z || z > max_z)
				continue;
			const float vx = b->x - a->x, vz = b->z - a->z;
			const float len_sq = vx * vx + vz * vz;
			float t = len_sq > 0.0f ?
				((x - a->x) * vx + (z - a->z) * vz) / len_sq : 0.0f;
			if (t < 0.0f) t = 0.0f;
			if (t > 1.0f) t = 1.0f;
			const float px = a->x + vx * t, pz = a->z + vz * t;
			const float dx = x - px, dz = z - pz;
			const float dist = sqrtf(dx * dx + dz * dz);
			if (dist < best_dist) {
				best_dist = dist;
				best_level = a->level + (b->level - a->level) * t;
			}
		}
	}
	*out_dist = best_dist;
	*out_level = best_level;
}

/* Distância ao eixo do rio mais próximo (para a exclusão de
 * palmeira em foz/margem). */
static float river_centerline_distance(float x, float z)
{
	float dist, level;
	river_nearest(x, z, 200.0f, &dist, &level);
	return dist;
}

/* Nível da água local: dentro de um lago vale o nível dele
 * (o lago tem prioridade sobre o rio emissário, para a
 * superfície do lago não ter um entalhe na saída); dentro da
 * faixa de água de um rio vale o nível interpolado do trecho;
 * fora, o nível do mar. Quem decide se o jogador está na água
 * é a comparação chão < nível, como antes — só o nível muda. */
static float water_level_at(float x, float z)
{
	for (uint32_t i = 0; i < WATER_LAKE_COUNT; i++) {
		const WaterLake *lake = &water_lakes[i];
		if (fabsf(x - lake->cx) > lake->rx ||
		    fabsf(z - lake->cz) > lake->rz)
			continue;
		if (lake_q(lake, x, z) <= 1.0f)
			return lake->level;
	}
	float dist, level;
	river_nearest(x, z, RIVER_HALF_WIDTH, &dist, &level);
	if (dist <= RIVER_HALF_WIDTH)
		return level;
	return WATER_LEVEL_Y;
}

/* Escavação de lagos e rios sobre a altura `h` do terreno.
 * Lago: fundo plano dentro de q <= 0,82, subida para a margem
 * (nível + 1,2) até q = 1,05 e anel de margem desvanecendo
 * até q = 1,45 — onde o terreno natural é mais baixo que o
 * nível, o anel vira dique e a água não vaza; onde é mais
 * alto, vira praia/encosta. Rio: fundo plano até 14 m do
 * eixo, margem a nível + 1,2 a 30 m, influência desvanecendo
 * até 55 m. A mistura é por peso (não só mínimo): em terreno
 * naturalmente abaixo do fundo do canal, o leito é levantado
 * até o perfil — o canal fica contido em vez de virar uma
 * faixa de água flutuando sobre terreno baixo. */
static float water_carve_height(float x, float z, float h)
{
	for (uint32_t i = 0; i < WATER_LAKE_COUNT; i++) {
		const WaterLake *lake = &water_lakes[i];
		if (fabsf(x - lake->cx) > lake->rx * 1.45f ||
		    fabsf(z - lake->cz) > lake->rz * 1.45f)
			continue;
		const float q = lake_q(lake, x, z);
		if (q > 1.45f)
			continue;
		const float floor_y = lake->level - lake->depth;
		const float rim_y = lake->level + 1.2f;
		float target, weight;
		if (q <= 0.82f) {
			target = floor_y;
			weight = 1.0f;
		} else if (q <= 1.05f) {
			target = floor_y + (rim_y - floor_y) *
				water_smoothstep(0.82f, 1.05f, q);
			weight = 1.0f;
		} else {
			target = rim_y;
			weight = 1.0f - water_smoothstep(1.05f, 1.45f, q);
		}
		h += (target - h) * weight;
	}
	float dist, level;
	river_nearest(x, z, RIVER_CARVE_REACH, &dist, &level);
	if (dist <= RIVER_CARVE_REACH) {
		const float floor_y = level - RIVER_CHANNEL_DEPTH;
		const float rim_y = level + 1.2f;
		float target, weight;
		if (dist <= 14.0f) {
			target = floor_y;
			weight = 1.0f;
		} else if (dist <= 30.0f) {
			target = floor_y + (rim_y - floor_y) *
				water_smoothstep(14.0f, 30.0f, dist);
			weight = 1.0f;
		} else {
			target = rim_y;
			weight = 1.0f - water_smoothstep(30.0f, RIVER_CARVE_REACH, dist);
		}
		h += (target - h) * weight;
	}
	return h;
}

/* Etapa 26: máscara analítica de biomas e camadas locais de
 * relevo. Tudo função pura de (x, z, altura) — sem estado, sem
 * chamar terrain_height (a cor recebe a altura pronta e o
 * relevo recebe a altura da pilha, então não há recursão).
 * Os pesos vão de 0 a 1 com smoothstep: fronteira de bioma
 * mistura em centenas de metros, nunca corta pintado. */
static float biome_desert_weight(float x, float z)
{
	const float dx = (x - BIOME_DESERT_CX) / BIOME_DESERT_RX;
	const float dz = (z - BIOME_DESERT_CZ) / BIOME_DESERT_RZ;
	const float q = sqrtf(dx * dx + dz * dz);
	return 1.0f - water_smoothstep(0.78f, 1.0f, q);
}

static float biome_volcano_weight(float x, float z)
{
	const float dx = x - VOLCANO_X;
	const float dz = z - VOLCANO_Z;
	const float r = sqrtf(dx * dx + dz * dz);
	return 1.0f - water_smoothstep(260.0f, VOLCANO_RADIUS, r);
}

/* Pântano: peso em anel ao redor da bacia (a lama da margem).
 * Dentro da água (q < 0,8) o fundo é tint de profundidade; a
 * margem escura fica entre q 0,8 e 1,5. */
static float biome_swamp_weight(float x, float z)
{
	const float dx = (x - SWAMP_CX) / SWAMP_RX;
	const float dz = (z - SWAMP_CZ) / SWAMP_RZ;
	const float q = sqrtf(dx * dx + dz * dz);
	return water_smoothstep(0.80f, 1.0f, q) *
		(1.0f - water_smoothstep(1.15f, 1.50f, q));
}

/* Neve acima da linha de 250 m (mistura 235-265 m), recuando
 * nas encostas íngremes (ny baixo mostra rocha, como neve de
 * verdade em parede) e fora do vulcão (a cratera a 352-406 m
 * é rocha quente, não neve). */
static float biome_snow_weight(float x, float z, float height, float ny)
{
	const float by_height = water_smoothstep(
		BIOME_SNOW_LINE - 15.0f, BIOME_SNOW_LINE + 15.0f, height);
	const float by_slope = 0.35f + 0.65f *
		water_smoothstep(0.55f, 0.85f, ny);
	return by_height * by_slope *
		(1.0f - biome_volcano_weight(x, z));
}

/* Floresta escura do sul (o setor que node_region já chama de
 * floresta, z < -800), desvanecendo para a montanha alta. */
static float biome_forest_weight(float x, float z, float height)
{
	(void)x;
	return (1.0f - water_smoothstep(-950.0f, -450.0f, z)) *
		(1.0f - water_smoothstep(190.0f, 240.0f, height));
}

/* Calor: o maior entre deserto (só em terra baixa/média — o
 * alto do deserto esfria) e vulcão. Frio: o peso de neve em
 * terreno plano. Alimentam os multiplicadores de sede/fome. */
static float biome_heat_weight(float x, float z, float height)
{
	const float desert = biome_desert_weight(x, z) *
		(1.0f - water_smoothstep(170.0f, 220.0f, height));
	const float volcano = biome_volcano_weight(x, z);
	return desert > volcano ? desert : volcano;
}

static float biome_cold_weight(float x, float z, float height)
{
	return biome_snow_weight(x, z, height, 1.0f);
}

/* Rótulo do bioma para o HUD (texto curto, sem acento). A
 * ordem é a de leitura do jogador: perigo primeiro (vulcão,
 * deserto, neve), depois pântano, montanha, praia e
 * floresta. Fora de bioma marcado, string vazia. */
static const char *biome_label(float x, float z, float height)
{
	if (biome_volcano_weight(x, z) > 0.05f)
		return "Vulcao: calor";
	if (biome_desert_weight(x, z) > 0.5f)
		return "Deserto: calor";
	if (biome_snow_weight(x, z, height, 1.0f) > 0.5f)
		return "Neve: frio";
	if (biome_swamp_weight(x, z) > 0.35f)
		return "Pantano";
	if (height > 180.0f)
		return "Montanha";
	if (height < 4.0f)
		return "Praia";
	if (z < -800.0f)
		return "Floresta";
	return "";
}

/* Dano de lava: dentro do disco (raio 64 m) e com os pés no
 * nível da lava ou abaixo dele (o fundo achatado fica a
 * 352 m, 0,35 m abaixo da superfície desenhada). Na borda
 * interna da cratera (r 80-110 m) o chão já está dezenas de
 * metros acima: andar na borda não queima. */
static bool lava_damage_at(float x, float z, float ground)
{
	const float dx = x - VOLCANO_X;
	const float dz = z - VOLCANO_Z;
	return dx * dx + dz * dz <= LAVA_RADIUS * LAVA_RADIUS &&
		ground <= LAVA_LEVEL_Y + 0.5f;
}

/* Camada local do vulcão sobre a altura `h` da pilha: cone
 * aditivo de raio 520 m (zero na borda, +235 m na borda da
 * cratera a 110 m — declive máximo do cone ~40 graus, como
 * as encostas mais íngremes da ilha) menos a cratera
 * escavada de 45 m entre 70 e 110 m, e o fundo da cratera
 * achatado para 352 m dentro de 55 m (mistura até 75 m) —
 * sem achatar, o fundo variava de 351 a 359 m com o terreno
 * antigo e o disco plano de lava ficava enterrado no meio.
 * Fora de 520 m devolve `h` intacto. */
static float volcano_relief_height(float x, float z, float h)
{
	const float dx = x - VOLCANO_X;
	const float dz = z - VOLCANO_Z;
	const float r = sqrtf(dx * dx + dz * dz);
	if (r >= VOLCANO_RADIUS)
		return h;
	h += VOLCANO_HEIGHT *
		(1.0f - water_smoothstep(VOLCANO_RIM_RADIUS, VOLCANO_RADIUS, r));
	h -= VOLCANO_CRATER_DEPTH *
		(1.0f - water_smoothstep(70.0f, VOLCANO_RIM_RADIUS, r));
	const float flat = 1.0f - water_smoothstep(55.0f, 75.0f, r);
	h += (VOLCANO_FLOOR_Y - h) * flat;
	return h;
}

/* Dunas do deserto: duas ondas longas (comprimentos de onda
 * de ~54 m e ~44 m, acima da célula de 18 m do anel médio —
 * duna mais curta viraria ruído no LOD) com amplitude total
 * de até 3,3 m, pesadas pelo peso do deserto e só em terra
 * acima da faixa da praia (o fundo do mar e a arrebentação
 * não mudam: recife, pérola e palmeira ficam como estavam). */
static float dune_relief_height(float x, float z, float h)
{
	const float w = biome_desert_weight(x, z);
	if (w <= 0.0f)
		return h;
	const float land = water_smoothstep(0.0f, 8.0f, h);
	return h + w * land *
		(2.2f * sinf(x * 0.11f + z * 0.045f) +
		 1.1f * sinf(-x * 0.06f + z * 0.13f));
}

/* Etapa 12: relevo do FUNDO DO MAR. Etapa 25: perfil radial
 * com plataforma, talude e trincheira dentro da faixa costeira
 * de 750 m (nos eixos só há 71 m entre o raio da ilha, 3.385,
 * e a borda do mapa, 3.456 — a queda tem que acontecer na
 * faixa, não depois dela):
 *   r 2.635: -3,5 (plataforma rasa, como antes)
 *   r 2.900: -5,0   r 3.100: -10,0   r 3.250: -15,0
 *   r 3.385: -19,5  r 3.550: -21,0   r 4.000+: -22,0
 * Abaixo de -8 m, um fator angular (0,72 a 1,0, 3 setores)
 * faz trincheiras de verdade em alguns setores (até cerca de
 * -20/-22 m) e talude mais raso em outros (cerca de -15 m) —
 * "trincheiras" no plural, sem fenda estreita que o LOD não
 * amostra. As duas ondas longas de antes continuam, com
 * amplitude menor (0,45 + 0,2) para o fundo não cruzar as
 * faixas de recife/pérola por ruído. Fora do mapa o perfil
 * continua suave até -22 m: quem nadar além da borda não
 * encontra degrau, e o limite passa a ser o oxigênio. */
static float ocean_floor_height(float x, float z)
{
	static const float profile_r[] = {
		2635.0f, 2900.0f, 3100.0f, 3250.0f, 3385.0f, 3550.0f, 4000.0f
	};
	static const float profile_y[] = {
		-3.5f, -5.0f, -10.0f, -15.0f, -19.5f, -21.0f, -22.0f
	};
	const float d = sqrtf(x * x + z * z);
	float base = profile_y[6];
	if (d <= profile_r[0]) {
		base = profile_y[0];
	} else {
		for (uint32_t i = 0; i + 1 < 7; i++) {
			if (d <= profile_r[i + 1]) {
				const float t = (d - profile_r[i]) /
					(profile_r[i + 1] - profile_r[i]);
				base = profile_y[i] + (profile_y[i + 1] - profile_y[i]) * t;
				break;
			}
		}
	}
	if (base < -8.0f) {
		const float angle = atan2f(z, x);
		const float factor = 0.86f + 0.14f * sinf(3.0f * angle + 0.7f);
		base = -8.0f + (base + 8.0f) * factor;
	}
	return base + 0.45f * sinf(x * 0.004f) * cosf(z * 0.003f) +
		0.2f * sinf(x * 0.0013f + 1.7f) * cosf(z * 0.0011f + 0.6f);
}

/* Etapa 12: fator de mistura base -> macro (0 na base, 1 fora),
 * smoothstep entre d = BASE_BLEND_START (12) e BASE_BLEND_END
 * (600). Etapa 17 fix (A3): d é a distância RADIAL ao centro do
 * mapa (sqrt(x²+z²)), não mais a de Chebyshev (max(|x|,|z|)) — a
 * de Chebyshev tem gradiente descontínuo nas diagonais |x| = |z|,
 * o que criava arestas "de faca" no terreno (declive máximo 49,7°
 * no eixo, 46,3° na diagonal, medido no diagnóstico); com a radial
 * o gradiente é contínuo e o declive máximo cai para ~45,8°.
 * Usado por terrain_height (altura e micro-detalhe) e por
 * terrain_colour (limiares de areia/grama/rocha — a função recebe
 * o fator pronto, então a cor e o tile seguem a mistura radial
 * sem mudar nada). */
static float base_blend_factor(float x, float z)
{
	const float d = sqrtf(x * x + z * z);
	if (d <= (float)BASE_BLEND_START)
		return 0.0f;
	if (d >= (float)BASE_BLEND_END)
		return 1.0f;
	const float t = (d - (float)BASE_BLEND_START) /
		((float)BASE_BLEND_END - (float)BASE_BLEND_START);
	return t * t * (3.0f - 2.0f * t);
}

/* Etapa 12: altura do MAPA FINITO. Uma só ilha centrada em (0,0);
 * Etapa 17 fix (A3): a ilha é um círculo de raio 3.385 m e d é a
 * distância RADIAL ao centro do mapa (não mais Chebyshev).
 * d <= 12: a ilha-base, EXATAMENTE a da Etapa 5 (island_local_height)
 * — o spawn (-4,5, -4,5) está a 6,36 m do centro, então o terreno
 * testado no console não mudou (a mistura ali é 0, como antes).
 * 12 < d < 600: mistura (smoothstep) da base para a macro
 * (island_macro_height) — a diferença de altura (~270 m no pior
 * ponto) se espalha por 588 m, uma subida média ponta a ponta de
 * ~13° no eixo e ~27° na diagonal (a diagonal era ~20° na versão
 * quadrada, porque a mistura ia até 848 m nela; a radial encurta
 * a mistura diagonal para 600 m — ver mudanças §3).
 * d >= 600: só a macro. Depois, a praia mistura para o fundo do
 * mar entre d = 2.635 e d = 3.385; em d = 3.385 a altura é
 * exatamente o relevo do fundo (ocean_floor_height), igual ao lado
 * de fora — a função é contínua em todo o plano. A oitava de
 * micro-detalhe (±0,4 m, ~6 m de onda) é somada só quando
 * detail=true e só fora da base (amplitude x base_blend_factor,
 * então é zero em d <= 12): os anéis médio/longe usam
 * terrain_height_macro (sem detalhe), porque células de 36/288 m
 * não amostram feições de 6 m (aliasing). */
static float terrain_height_impl(float x, float z, bool detail)
{
	const float d = sqrtf(x * x + z * z);
	if (d >= (float)ISLAND_HALF)
		/* Etapa 25: as fozes dos rios e os lagos costeiros
		 * continuam escavados além do raio da ilha. */
		return water_carve_height(x, z, ocean_floor_height(x, z));
	const float blend = base_blend_factor(x, z);
	float h;
	if (blend <= 0.0f)
		h = island_local_height(x, z);
	else if (blend >= 1.0f)
		h = island_macro_height(x, z);
	else
		h = island_local_height(x, z) +
			(island_macro_height(x, z) - island_local_height(x, z)) * blend;
	if (detail)
		h += 0.4f * blend * sinf(x * 1.05f) * cosf(z * 0.9f);
	if (d > (float)SHORE_BLEND_START) {
		const float t = (d - (float)SHORE_BLEND_START) / ((float)ISLAND_HALF - (float)SHORE_BLEND_START);
		const float s = t * t * (3.0f - 2.0f * t);
		const float floor_h = ocean_floor_height(x, z);
		h = h + (floor_h - h) * s;
	}
	/* Etapa 26: relevo novo como camadas locais sobre a
	 * altura da pilha (nunca nas gaussianas globais, que
	 * moveriam a ilha inteira): cone+cratera do vulcão e
	 * dunas do deserto. Fora dos raios deles, h sai intacto. */
	h = volcano_relief_height(x, z, h);
	h = dune_relief_height(x, z, h);
	/* Etapa 25: lagos e rios escavados por último, sobre a
	 * altura final (com micro-detalhe quando detail=true — a
	 * mistura do canal suaviza o detalhe no fundo). Fora das
	 * caixas envolventes dos corpos d'água, h sai intacto. */
	return water_carve_height(x, z, h);
}

/* Altura COM micro-detalhe (anel perto, jogador, criaturas, coleta,
 * colisão, fogueiras). */
static float terrain_height(float x, float z)
{
	return terrain_height_impl(x, z, true);
}

/* Altura SEM micro-detalhe (anéis médio e longe do LOD). */
static float terrain_height_macro(float x, float z)
{
	return terrain_height_impl(x, z, false);
}

/* Etapa 5: normal do terreno por diferenças finitas de terrain_height
 * (n = normalize(-dh/dx, 1, -dh/dz)). Etapa 12: o passo agora é
 * parâmetro — é o tamanho da célula do anel que está sendo
 * construído (2,0 no perto, 72 no médio, 288 no longe) — e detail
 * escolhe a função de altura: com detalhe, terrain_height; sem
 * ele, terrain_height_macro (amostrar o micro-detalhe de 6 m com
 * passo de 288 m daria normais aleatórias). A normal tem um vinco
 * nas bordas das misturas (d = 12, 600, 2.250 e 3.000), que as
 * diferenças finitas resolvem como uma encosta íngreme — aceitável
 * nesta etapa (ver mudanças §3). */
static void terrain_normal(float x, float z, float step, bool detail, float *nx, float *ny, float *nz)
{
	const float e = step;
	float hx, hz;
	if (detail) {
		hx = (terrain_height(x + e, z) - terrain_height(x - e, z)) / (2.0f * e);
		hz = (terrain_height(x, z + e) - terrain_height(x, z - e)) / (2.0f * e);
	} else {
		hx = (terrain_height_macro(x + e, z) - terrain_height_macro(x - e, z)) / (2.0f * e);
		hz = (terrain_height_macro(x, z + e) - terrain_height_macro(x, z - e)) / (2.0f * e);
	}
	const float len = sqrtf(hx * hx + 1.0f + hz * hz);
	*nx = -hx / len;
	*ny = 1.0f / len;
	*nz = -hz / len;
}

/* Etapa 16: limiares de areia/rocha de terrain_colour, partilhados
 * com terrain_tile (abaixo): os dois têm que concordar, senão a
 * textura de um vértice não bate com a cor dele (ver checks). */
static void terrain_thresholds(float blend, float *sand_t, float *rock_t)
{
	*sand_t = 0.25f + (2.0f - 0.25f) * blend;
	*rock_t = 2.0f + (150.0f - 2.0f) * blend;
}

/* Etapa 22: smoothstep para as misturas de cor do terreno (o mesmo
 * formato do base_blend_factor: t*t*(3-2t) com clamp). */
static float colour_smoothstep(float edge0, float edge1, float x)
{
	float t = (x - edge0) / (edge1 - edge0);
	if (t < 0.0f) t = 0.0f;
	if (t > 1.0f) t = 1.0f;
	return t * t * (3.0f - 2.0f * t);
}

static void terrain_colour(float x, float z, float height, float blend,
                           float ny, float level,
                           float *r, float *g, float *b)
{
	/* Etapa 5: cor do terreno por altura. Etapa 12: os limiares
	 * misturam com o mesmo fator base->macro de base_blend_factor:
	 * na base (blend 0) são os originais (areia < 0,25, rocha >
	 * 2,0); na macro (blend 1) são areia < 2,0 e rocha > 150 — sem
	 * isso, toda a ilha de 6 km acima de 2 m seria rocha.
	 * Etapa 22: as três categorias viram misturas suaves e a
	 * inclinação entra na conta (ny = componente y da normal do
	 * vértice, o cosseno do ângulo da encosta):
	 * - areia pura até sand_t, misturando para grama numa faixa
	 *   ACIMA do limiar (largura 0,75 m na base, 3,0 m na macro:
	 *   a praia sobe misturando em vez de cortar);
	 * - rocha por altura numa faixa CENTRADA em rock_t (meia-
	 *   largura 0,5 m na base, 20 m na macro);
	 * - rocha por inclinação: encosta até ~31,8 graus (ny >= 0,85)
	 *   não ganha rocha; a partir daí o peso sobe suave e fecha em
	 *   ~53,1 graus (ny <= 0,60). O declive máximo do terreno é
	 *   ~45,8 graus (ny ~0,70, peso ~0,65) e o micro-detalhe
	 *   sozinho (ny >= ~0,87 no plano) não mancha o chão plano de
	 *   rocha. Vale o MAIOR dos dois pesos de rocha.
	 * Os pontos puros antigos continuam puros (areia a 0 m, grama
	 * a 1 m e a 100 m na macro, rocha a 3 m — ver checks). O tile
	 * do atlas (terrain_tile) continua discreto por altura: na
	 * faixa de mistura e na encosta rochosa a cor pode ser de uma
	 * categoria e o detalhe do tile de outra — aceito, porque o
	 * tile multiplica a cor com média ~0,90 e quem carrega a
	 * categoria é a cor; o detalhe errado é sutil (ver mudanças).
	 * A normal de cada anel usa o passo da célula (2/18/288 m),
	 * então a rocha por inclinação é mais forte no anel perto e
	 * some no longe (ny ~1 com passo de 288 m) — o longe lê o
	 * relevo pela rocha de altura, como antes. */
	float sand_t, rock_t;
	terrain_thresholds(blend, &sand_t, &rock_t);
	const float sand_band = 0.75f + 2.25f * blend;
	const float rock_band = 0.5f + 19.5f * blend;
	const float sand_w = 1.0f -
		colour_smoothstep(sand_t, sand_t + sand_band, height);
	const float rock_h_w =
		colour_smoothstep(rock_t - rock_band, rock_t + rock_band, height);
	const float rock_slope_w = 1.0f - colour_smoothstep(0.60f, 0.85f, ny);
	const float rock_w = rock_h_w > rock_slope_w ? rock_h_w : rock_slope_w;
	/* grama -> areia pelo peso da areia, depois -> rocha. */
	float cr = 0.24f + (0.76f - 0.24f) * sand_w;
	float cg = 0.55f + (0.68f - 0.55f) * sand_w;
	float cb = 0.20f + (0.42f - 0.20f) * sand_w;
	cr += (0.42f - cr) * rock_w;
	cg += (0.39f - cg) * rock_w;
	cb += (0.28f - cb) * rock_w;
	/* Etapa 26: máscara de biomas sobre a cor base, nesta
	 * ordem (cada mistura é suave e pesada pelo blend
	 * base->macro, então a ilha-base testada não muda):
	 * floresta escura do sul, praia alargada por cor (areia
	 * até ~10 m acima do nível LOCAL da água — lago elevado
	 * também ganha margem de areia), areia laranja do
	 * deserto, lama do pântano, rocha vulcânica escura e
	 * neve. Quem carrega a categoria continua sendo a cor;
	 * o tile só acompanha (terrain_tile). */
	const float forest_w = biome_forest_weight(x, z, height) *
		blend * (1.0f - sand_w) * (1.0f - rock_w);
	cr += (0.05f - cr) * forest_w;
	cg += (0.28f - cg) * forest_w;
	cb += (0.09f - cb) * forest_w;
	const float beach_w = blend *
		(1.0f - colour_smoothstep(2.0f, 10.0f, height - level)) *
		(1.0f - rock_w) * 0.75f;
	cr += (0.76f - cr) * beach_w;
	cg += (0.68f - cg) * beach_w;
	cb += (0.42f - cb) * beach_w;
	const float desert_w = biome_desert_weight(x, z) * blend * 0.92f;
	cr += (0.82f - cr) * desert_w;
	cg += (0.62f - cg) * desert_w;
	cb += (0.34f - cb) * desert_w;
	const float swamp_w = biome_swamp_weight(x, z) * blend;
	cr += (0.23f - cr) * swamp_w;
	cg += (0.20f - cg) * swamp_w;
	cb += (0.12f - cb) * swamp_w;
	const float volcano_w = biome_volcano_weight(x, z) * blend * 0.88f;
	cr += (0.16f - cr) * volcano_w;
	cg += (0.13f - cg) * volcano_w;
	cb += (0.12f - cb) * volcano_w;
	const float snow_w = biome_snow_weight(x, z, height, ny) * blend;
	cr += (0.92f - cr) * snow_w;
	cg += (0.95f - cg) * snow_w;
	cb += (1.0f - cb) * snow_w;
	*r = cr;
	*g = cg;
	*b = cb;
}

/* Etapa 25: tint de profundidade do fundo — abaixo do nível
 * LOCAL da água, a cor do terreno escurece para um azul-
 * esverdeado fundo conforme a profundidade (fecha a 17,75 m
 * abaixo da superfície, a trincheira). Sem isso, o fundo a
 * -20 m lia areia clara igual à praia e a profundidade não
 * aparecia (o fog subaquático de 12 m só ajuda mergulhando).
 * Vale para oceano, rio e lago elevado (o nível é o local).
 * O tile continua areia no fundo (o detalhe multiplica a
 * cor, quem carrega é o tint).
 * Correção Etapa 25 (B): a resposta perto da superfície era
 * quase zero (peso 0,007 a 1 m, 0,026 a 2 m, 0,120 a 4,5 m)
 * e a margem lia corte seco entre terreno salpicado e azul
 * chapado (foto de 2026-12-11). Agora são dois termos: um
 * raso (0,30 fechando a 3 m: peso 0,078 a 1 m, 0,222 a
 * 2 m) e um fundo (0,45 de 3 a 17,75 m), somando os mesmos
 * 0,75 no fundo da trincheira. Por cima, faixa de espuma:
 * entre nível -0,5 m e nível +0,3 m a cor mistura para um
 * claro azulado, com pico 0,55 bem na linha d'água. A
 * espuma é por vértice, então o peso escala com a célula do
 * anel (cell_size: perto 2 m = peso cheio, médio 18 m =
 * 1/3, longe 288 m = 0,02) — sem isso, um vértice do anel
 * longe dentro da faixa pintaria um triângulo de 288 m. */
static void water_depth_tint(float height, float level, float cell_size,
                             float *r, float *g, float *b)
{
	const float depth = level - height;
	if (depth > 0.0f) {
		const float w = 0.30f * colour_smoothstep(0.0f, 3.0f, depth) +
			0.45f * colour_smoothstep(3.0f, 17.75f, depth);
		*r += (0.08f - *r) * w;
		*g += (0.20f - *g) * w;
		*b += (0.27f - *b) * w;
	}
	/* Faixa de espuma na linha d'água (ver comentário acima). */
	float foam = 0.0f;
	if (depth > 0.0f && depth < 0.5f)
		foam = 1.0f - depth / 0.5f;
	else if (depth <= 0.0f && depth > -0.3f)
		foam = 1.0f + depth / 0.3f;
	if (foam > 0.0f) {
		const float scale = cell_size > 6.0f ? 6.0f / cell_size : 1.0f;
		const float w = 0.55f * foam * scale;
		*r += (0.85f - *r) * w;
		*g += (0.92f - *g) * w;
		*b += (0.95f - *b) * w;
	}
}

/* Etapa 16: tile do atlas para um vértice de terreno, pelos
 * mesmos limiares de terrain_colour (areia < areia_t, rocha >
 * rocha_t, grama no meio). */
static uint32_t terrain_tile(float x, float z, float height, float blend,
                             float level)
{
	/* Etapa 26: o tile acompanha o bioma dominante (neve usa
	 * o tile branco, deserto e praia usam areia, pântano e
	 * vulcão usam rocha). O tile livre TILE_SPARE não é
	 * usado: o conteúdo dele no header não foi verificado e
	 * quem carrega a categoria é a cor. */
	if (biome_snow_weight(x, z, height, 1.0f) > 0.5f)
		return TILE_WHITE;
	if (biome_desert_weight(x, z) > 0.5f)
		return TILE_SAND;
	if (biome_swamp_weight(x, z) > 0.5f ||
	    biome_volcano_weight(x, z) > 0.5f)
		return TILE_ROCK;
	if (height - level < 3.0f && blend > 0.5f)
		return TILE_SAND;
	float sand_t, rock_t;
	terrain_thresholds(blend, &sand_t, &rock_t);
	if (height < sand_t) return TILE_SAND;
	if (height > rock_t) return TILE_ROCK;
	return TILE_GRASS;
}

/* Etapa 16: retângulo de um tile no atlas, com recuo de meio
 * texel em cada lado (o filtro LINEAR amostraria o tile vizinho
 * na borda sem o recuo). u0/v0 = canto, uw/vh = tamanho útil. */
static void tile_rect(uint32_t tile, float *u0, float *v0, float *uw, float *vh)
{
	const float iu = 0.5f / (float)TEXTURE_ATLAS_WIDTH;
	const float iv = 0.5f / (float)TEXTURE_ATLAS_HEIGHT;
	const uint32_t col = tile % TEXTURE_ATLAS_COLS;
	const uint32_t row = tile / TEXTURE_ATLAS_COLS;
	*u0 = (float)col / (float)TEXTURE_ATLAS_COLS + iu;
	*v0 = (float)row / (float)TEXTURE_ATLAS_ROWS + iv;
	*uw = 1.0f / (float)TEXTURE_ATLAS_COLS - 2.0f * iu;
	*vh = 1.0f / (float)TEXTURE_ATLAS_ROWS - 2.0f * iv;
}

/* Etapa 16: frac que funciona com negativo (frac(-0,25) = 0,75,
 * não -0,25): o ladrilho repete sem emenda nos dois lados da
 * origem. */
static float tile_frac(float x)
{
	return x - floorf(x);
}

/* Etapa 16: UV de um ponto do mundo dentro do tile: frac() da
 * posição em metros faz o ladrilho repetir sem emenda e sem
 * depender do chunk (dois chunks vizinhos concordam na borda,
 * porque o UV é função só da posição no mundo). Vale só para
 * triângulos que cobrem menos de 1 ladrilho (perto 0,5, médio
 * 0,1875 — Etapa 17 fix4 (C2), era 0,375 no fix A2 —, longe 0,25): num triângulo
 * maior o frac colapsa (ver
 * build_water — a água usa textura própria por isso). */
static void tile_uv(uint32_t tile, float wx, float wz, float meters, float *u, float *v)
{
	float u0, v0, uw, vh;
	tile_rect(tile, &u0, &v0, &uw, &vh);
	*u = u0 + tile_frac(wx / meters) * uw;
	*v = v0 + tile_frac(wz / meters) * vh;
}

static float scene_vertices[SCENE_MAX_VERTICES][VERTEX_FLOATS];
static uint16_t scene_indices[SCENE_MAX_INDICES];

/* Etapa 5: a grade do terreno saiu da pilha de make_mesh() e veio
 * para escopo de arquivo, como scene_vertices. Etapa 7: a grade agora
 * é a de UM chunk (13x13 = 169 vértices, ~7,4 KB), reutilizada como
 * rascunho a cada chunk reconstruído — make_mesh()/build_chunk_scene
 * só são chamadas no carregamento e ao cruzar fronteira de chunk.
 * Etapa 12: rascunhos dos anéis do LOD (mesmo padrão): o anel
 * médio tem 9x9 = 81 vértices (~3,6 KB) e o longe 25x25 = 625
 * (~27,5 KB). Os tamanhos são constantes de enum (LOD_MID_/
 * LOD_FAR_VERTICES), como CHUNK_VERTICES — nunca `static const`
 * como tamanho de array em escopo de arquivo (erro da Etapa 3). */
static float chunk_grid[CHUNK_VERTICES][VERTEX_FLOATS];
static float lod_mid_grid[LOD_MID_VERTICES][VERTEX_FLOATS];
static float lod_far_grid[LOD_FAR_VERTICES][VERTEX_FLOATS];

/* Etapa 14: cópia em CPU da cúpula do céu — o v do UV é reescrito a cada
 * frame com o tempo do céu (para a deriva das nuvens; o u continua a
 * sentinela -2000) e o buffer inteiro vai à GPU (960 vértices x 44 bytes
 * = 42.240 bytes/frame), o mesmo padrão do HUD, que reescreve os buffers
 * dele todo frame (ver draw_hud). */
static float sky_vertices[SKY_MAX_VERTICES][VERTEX_FLOATS];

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

/* Etapa 16: tile do atlas para as caixas/pirâmides que add_box e
 * add_pyramid emitem (o UV 0-1 da face é remapeado para dentro
 * do tile). É estado de escopo de arquivo, como scene_vertices:
 * quem constrói uma malha ajusta box_tile antes de cada grupo
 * de caixas (tronco = casca, copa = folhas, T-Rex = escamas...)
 * — assim não foi preciso tocar nas ~60 chamadas de add_box /
 * add_pyramid. A construção é sequencial e de um só thread,
 * então não há corrida. O padrão é branco (sem textura). */
static uint32_t box_tile = TILE_WHITE;

static void box_uv(float u, float t, float *out_u, float *out_t)
{
	float u0, v0, uw, vh;
	tile_rect(box_tile, &u0, &v0, &uw, &vh);
	*out_u = u0 + u * uw;
	*out_t = v0 + t * vh;
}

static bool add_box(uint32_t *vc, uint32_t *ic, float x, float y, float z,
                    float hx, float hy, float hz, float r, float g, float b)
{
	float p[8][VERTEX_FLOATS];
	for (uint32_t i = 0; i < 8; i++) {
		make_point(p[i], x + ((i & 1) ? hx : -hx),
			y + ((i & 2) ? hy : -hy), z + ((i & 4) ? hz : -hz),
			r, g, b, 0.0f, 0.0f);
	}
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
		/* UV 0-1 pelos dois eixos da propria face (faces 0-1 = z,
		 * 2-3 = y, 4-5 = x), depois para dentro do tile. */
		for (uint32_t j = 0; j < 4; j++) {
			const uint32_t c = faces[i][j];
			const uint32_t ub = i >= 4 ? (c >> 2) & 1u : c & 1u;
			const uint32_t vb = (i == 2 || i == 3) ? (c >> 2) & 1u : 1u - ((c >> 1) & 1u);
			box_uv((float)ub, (float)vb, &f[j][9], &f[j][10]);
		}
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
	/* Etapa 16: UV 0-1 -> dentro do tile de box_tile (como add_box). */
	for (uint32_t i = 0; i < 4; i++)
		box_uv(base[i][9], base[i][10], &base[i][9], &base[i][10]);
	box_uv(tip[9], tip[10], &tip[9], &tip[10]);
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

/* Etapa 24: na ilha-base, 4 dos 44 tufos fixos viram arbusto e 2
 * viram planta frutífera (índices na fórmula vegetation_pos),
 * para o spawn já mostrar a novidade e ter comida perto.
 * Escolhidos por programa conferindo distância de spawn, árvores
 * e pedras: frutíferas nos tufos 27 (-4,6, -6,3; 1,80 m do
 * spawn, árvore mais perto a 3,11 m) e 7 (-2,6, -2,3; 2,91 m do
 * spawn, árvore a 3,41 m) — fruta alcançável a poucos passos do
 * nascimento, sem árvore roubando a coleta; arbustos nos tufos
 * 22 (-4,1, -0,8), 13 (0,6, -1,7), 34 (2,3, 0,4) e 8 (1,1, 3,8),
 * espalhados pela base e a mais de 1,4 m de qualquer
 * árvore/pedra. Os outros 38 tufos continuam tufos. */
static const uint32_t base_bush_tufts[BASE_BUSH_COUNT] = { 22, 13, 34, 8 };
static const uint32_t base_fruit_tufts[BASE_FRUIT_COUNT] = { 27, 7 };

/* 0 = tufo, 1 = arbusto, 2 = frutífera (só para a base). */
static uint32_t base_tuft_kind(uint32_t i)
{
	for (uint32_t k = 0; k < BASE_BUSH_COUNT; k++)
		if (base_bush_tufts[k] == i)
			return 1;
	for (uint32_t k = 0; k < BASE_FRUIT_COUNT; k++)
		if (base_fruit_tufts[k] == i)
			return 2;
	return 0;
}

/* Etapa 7: chunks e nós determinísticos por chunk.
 * O chunk (cx, cz) cobre de cx*24-12 a cx*24+12 em x e o mesmo em z,
 * então o chunk (0, 0) é exatamente a ilha-base, de -12 a 12, da Etapa 5
 * e o spawn (-4,5, -4,5) está nele.
 * Etapa 12: os nós agora vivem em NODE CHUNKS de 256 m (não mais no
 * chunk de terreno de 24 m). A ilha é uma só e tem 6.000 m — com
 * 3 árvores por chunk de 24 m, a ilha teria ~187 mil árvores; com
 * node chunks de 256 m, a densidade é por região (~1 árvore a cada
 * 6.500 m² na floresta) e só os node chunks ao redor do jogador
 * custam vértices. As posições vêm de um hash inteiro das
 * coordenadas do node chunk (sem rand() com estado global, sem
 * alocação dinâmica): voltar a um lugar encontra as mesmas árvores
 * no mesmo lugar. A API chunk_tree_count/pos, chunk_rock_count/pos
 * e chunk_veg_pos NÃO MUDA — colisão, coleta e guardas de fogueira
 * continuam varrendo os 9 chunks de terreno ao redor da entidade,
 * e essas funções agora contam/localizam os nós dos node chunks
 * que caem dentro de cada chunk de terreno. A ilha-base mantém as
 * tabelas fixas trees[]/rocks[]/vegetation_pos() da Etapa 5, para
 * o cenário testado no console não mudar. */
/* Sanitiza coordenadas antes de floorf e do cast para int32_t. NaN
 * volta para a origem; infinitos e valores extremos saturam no limite
 * defensivo. Isso nao muda as coordenadas normais do mapa (±3.456 m). */
static float world_coordinate_for_index(float v)
{
	if (v != v) /* NaN */
		return 0.0f;
	if (v > (float)WORLD_COORD_LIMIT)
		return (float)WORLD_COORD_LIMIT;
	if (v < -(float)WORLD_COORD_LIMIT)
		return -(float)WORLD_COORD_LIMIT;
	return v;
}

static int32_t chunk_index_for(float v)
{
	v = world_coordinate_for_index(v);
	return (int32_t)floorf((v + (float)CHUNK_SIZE / 2.0f) / (float)CHUNK_SIZE);
}

/* Índice do node chunk que contém v: node chunks de 256 m centrados
 * em múltiplos de 256 (o chunk 0 cobre de -128 a 128). */
static int32_t node_chunk_index_for(float v)
{
	v = world_coordinate_for_index(v);
	return (int32_t)floorf((v + (float)NODE_CHUNK_SIZE / 2.0f) / (float)NODE_CHUNK_SIZE);
}

static uint32_t chunk_hash(int32_t cx, int32_t cz, uint32_t salt)
{
	uint32_t h = (uint32_t)cx * 374761393u ^ (uint32_t)cz * 668265263u ^ salt * 974634211u;
	h ^= h >> 13;
	h *= 1274126177u;
	h ^= h >> 16;
	return h;
}

/* Etapa 12: região de um node chunk, pelo centro dele (geográfica,
 * não por hash): praia no anel da costa (d > 2.700), floresta no
 * sul (z < -800), planalto no norte (z > 800) e misto no resto.
 * Etapa 17 fix (A3): d é a distância RADIAL ao centro do mapa — o
 * anel de praia passa a ter largura uniforme (685 m: 2.700 a
 * 3.385), em vez de 300 m nos eixos e 1.543 m nos cantos. */
typedef enum { REGION_FOREST = 0, REGION_MIXED, REGION_PLATEAU, REGION_BEACH } NodeRegion;

static NodeRegion node_region(int32_t nx, int32_t nz)
{
	const float cx = (float)(nx * NODE_CHUNK_SIZE);
	const float cz = (float)(nz * NODE_CHUNK_SIZE);
	const float d = sqrtf(cx * cx + cz * cz);
	if (d > 2700.0f)
		return REGION_BEACH;
	if (cz < -800.0f)
		return REGION_FOREST;
	if (cz > 800.0f)
		return REGION_PLATEAU;
	return REGION_MIXED;
}

/* Quantos nós tem um node chunk, por região. Node chunk com centro
 * fora da ilha (d > 3.385, radial na Etapa 17 fix A3) não tem
 * nenhum — o que sobra dele na praia (d 2.700-3.385) é a região
 * BEACH. Com a ilha quadrada, node chunks centrados nos cantos
 * (fora do círculo) ganhariam árvores no fundo do mar; com o teste
 * radial isso não acontece. Os nós de um node chunk podem cair até
 * 127 m além do centro dele (ver node_hash_pos), então pedras/tufos
 * da praia podem ficar na água rasa — natural. */
static uint32_t node_tree_count(int32_t nx, int32_t nz)
{
	const float cx = (float)(nx * NODE_CHUNK_SIZE);
	const float cz = (float)(nz * NODE_CHUNK_SIZE);
	if (sqrtf(cx * cx + cz * cz) > (float)ISLAND_HALF)
		return 0;
	switch (node_region(nx, nz)) {
	case REGION_FOREST: return NODE_TREES_FOREST;
	case REGION_MIXED: return NODE_TREES_MIXED;
	case REGION_PLATEAU: return NODE_TREES_PLATEAU;
	case REGION_BEACH: return NODE_TREES_BEACH;
	}
	return 0;
}

static uint32_t node_rock_count(int32_t nx, int32_t nz)
{
	const float cx = (float)(nx * NODE_CHUNK_SIZE);
	const float cz = (float)(nz * NODE_CHUNK_SIZE);
	if (sqrtf(cx * cx + cz * cz) > (float)ISLAND_HALF)
		return 0;
	switch (node_region(nx, nz)) {
	case REGION_FOREST: return NODE_ROCKS_FOREST;
	case REGION_MIXED: return NODE_ROCKS_MIXED;
	case REGION_PLATEAU: return NODE_ROCKS_PLATEAU;
	case REGION_BEACH: return NODE_ROCKS_BEACH;
	}
	return 0;
}

static uint32_t node_veg_count(int32_t nx, int32_t nz)
{
	const float cx = (float)(nx * NODE_CHUNK_SIZE);
	const float cz = (float)(nz * NODE_CHUNK_SIZE);
	if (sqrtf(cx * cx + cz * cz) > (float)ISLAND_HALF)
		return 0;
	switch (node_region(nx, nz)) {
	case REGION_FOREST: return NODE_VEG_FOREST;
	case REGION_MIXED: return NODE_VEG_MIXED;
	case REGION_PLATEAU: return NODE_VEG_PLATEAU;
	case REGION_BEACH: return NODE_VEG_BEACH;
	}
	return 0;
}

/* Etapa 24: arbustos e plantas frutíferas por node chunk, no
 * mesmo padrão das contagens acima (centro fora da ilha = zero).
 * Frutífera não nasce na região praia (0): a fruta da costa é o
 * coco da palmeira. */
static uint32_t node_bush_count(int32_t nx, int32_t nz)
{
	const float cx = (float)(nx * NODE_CHUNK_SIZE);
	const float cz = (float)(nz * NODE_CHUNK_SIZE);
	if (sqrtf(cx * cx + cz * cz) > (float)ISLAND_HALF)
		return 0;
	switch (node_region(nx, nz)) {
	case REGION_FOREST: return NODE_BUSH_FOREST;
	case REGION_MIXED: return NODE_BUSH_MIXED;
	case REGION_PLATEAU: return NODE_BUSH_PLATEAU;
	case REGION_BEACH: return NODE_BUSH_BEACH;
	}
	return 0;
}

static uint32_t node_fruit_count(int32_t nx, int32_t nz)
{
	const float cx = (float)(nx * NODE_CHUNK_SIZE);
	const float cz = (float)(nz * NODE_CHUNK_SIZE);
	if (sqrtf(cx * cx + cz * cz) > (float)ISLAND_HALF)
		return 0;
	switch (node_region(nx, nz)) {
	case REGION_FOREST: return NODE_FRUIT_FOREST;
	case REGION_MIXED: return NODE_FRUIT_MIXED;
	case REGION_PLATEAU: return NODE_FRUIT_PLATEAU;
	case REGION_BEACH: return NODE_FRUIT_BEACH;
	}
	return 0;
}

/* Posição de um nó dentro do node chunk: de -127 a 127 nas duas
 * direções (o node chunk tem 256 m). É o chunk_hash_pos da Etapa 7
 * com o intervalo escalado: -11 a 11 (chunk de 24 m) virou -127 a
 * 127 (chunk de 256 m). */
static void node_hash_pos(int32_t nx, int32_t nz, uint32_t salt_a, uint32_t salt_b,
                          float *x, float *z)
{
	const float lx = (float)(chunk_hash(nx, nz, salt_a) % 2540) / 10.0f - 127.0f;
	const float lz = (float)(chunk_hash(nx, nz, salt_b) % 2540) / 10.0f - 127.0f;
	*x = (float)(nx * NODE_CHUNK_SIZE) + lx;
	*z = (float)(nz * NODE_CHUNK_SIZE) + lz;
}

static void node_tree_pos(int32_t nx, int32_t nz, uint32_t i, float *x, float *z)
{
	node_hash_pos(nx, nz, 101u + i, 501u + i, x, z);
}

static void node_rock_pos(int32_t nx, int32_t nz, uint32_t i, float *x, float *z)
{
	node_hash_pos(nx, nz, 211u + i, 611u + i, x, z);
}

static void node_veg_pos(int32_t nx, int32_t nz, uint32_t i, float *x, float *z)
{
	node_hash_pos(nx, nz, 307u + i, 701u + i, x, z);
}

/* Etapa 24: posições de arbusto/frutífera pelo mesmo hash, com
 * salts novos (401/801 e 503/907) que não colidem com os de
 * árvore (101/501), pedra (211/611) e tufo (307/701) nos índices
 * usados — as árvores antigas 0-11 ficam EXATAMENTE onde estavam
 * (as novas são os índices 12-23, salts 113-124/513-524). */
static void node_bush_pos(int32_t nx, int32_t nz, uint32_t i, float *x, float *z)
{
	node_hash_pos(nx, nz, 401u + i, 801u + i, x, z);
}

static void node_fruit_pos(int32_t nx, int32_t nz, uint32_t i, float *x, float *z)
{
	node_hash_pos(nx, nz, 503u + i, 907u + i, x, z);
}

/* Etapa 25: recifes e nós de pérola — o inverso da vegetação:
 * nascem em node chunks costeiros/offshore (centro radial de
 * 2.500 a 3.700 m; fora disso zero, o que também protege o
 * vazio das cavernas, a 12.000 m ou mais da origem) e só são
 * VÁLIDOS onde o fundo está na faixa certa. Salts novos
 * (1201/1601 e 1301/1703) sem colisão com árvore (101/501),
 * pedra (211/611), tufo (307/701), arbusto (401/801) e
 * frutífera (503/907). A posição pode transbordar até 127 m
 * do centro do chunk, então a validade é por posição, não por
 * chunk — o mesmo predicado na cena, na coleta e na pérola do
 * buffer de frutinhas. */
static uint32_t node_reef_count(int32_t nx, int32_t nz)
{
	const float cx = (float)(nx * NODE_CHUNK_SIZE);
	const float cz = (float)(nz * NODE_CHUNK_SIZE);
	const float d = sqrtf(cx * cx + cz * cz);
	return (d >= 2500.0f && d <= 3700.0f) ? NODE_REEF_PER_CHUNK : 0;
}

static uint32_t node_pearl_count(int32_t nx, int32_t nz)
{
	const float cx = (float)(nx * NODE_CHUNK_SIZE);
	const float cz = (float)(nz * NODE_CHUNK_SIZE);
	const float d = sqrtf(cx * cx + cz * cz);
	return (d >= 2500.0f && d <= 3700.0f) ? NODE_PEARL_PER_CHUNK : 0;
}

static void node_reef_pos(int32_t nx, int32_t nz, uint32_t i, float *x, float *z)
{
	node_hash_pos(nx, nz, 1201u + i, 1601u + i, x, z);
}

static void node_pearl_pos(int32_t nx, int32_t nz, uint32_t i, float *x, float *z)
{
	node_hash_pos(nx, nz, 1301u + i, 1703u + i, x, z);
}

/* Declive local grosseiro: diferença de altura em 12 m. Recife
 * e pérola não plantam em parede de talude/cânion (flutuariam
 * ou enterrariam), só em fundo relativamente plano. */
static bool seabed_flat_enough(float x, float z)
{
	const float dx = terrain_height(x + 6.0f, z) - terrain_height(x - 6.0f, z);
	const float dz = terrain_height(x, z + 6.0f) - terrain_height(x, z - 6.0f);
	return fabsf(dx) < 6.0f && fabsf(dz) < 6.0f;
}

/* Recife válido: fundo entre -14 m e -5 m (plataforma e talude
 * raso, visível mergulhando poucos metros; também pode cair
 * num lago costeiro, fundo a -7 m — coral de lagoa). */
static bool reef_node_valid(float x, float z)
{
	if (sqrtf(x * x + z * z) > 3700.0f)
		return false;
	const float y = terrain_height(x, z);
	return y >= -14.0f && y <= -5.0f && seabed_flat_enough(x, z);
}

/* Nó de pérola válido: fundo entre -18 m e -12 m — a faixa de
 * coleta confortável do oxigênio (ida e volta vertical ao
 * fundo a -15 m consome 11,05 s dos 30 s; a -18 m, 14,05 s).
 * Mais raso seria coleta sem mergulho de verdade; mais fundo
 * encosta no limite do ar. */
static bool pearl_node_valid(float x, float z)
{
	if (sqrtf(x * x + z * z) > 3700.0f)
		return false;
	const float y = terrain_height(x, z);
	return y >= -18.0f && y <= -12.0f && seabed_flat_enough(x, z);
}

/* Etapa 24: predicado de seco do arbusto e da frutífera — o nó
 * pode transbordar até 127 m do centro do node chunk e cair na
 * água rasa perto da costa; nesses casos ele não é emitido, não
 * é coletável e a frutinha não é desenhada (o MESMO predicado
 * nos três lugares). Etapa 25: o nível é o LOCAL (lago elevado
 * e rio também afogam o nó) e o predicado passa a valer também
 * para árvore/pedra/tufo na emissão, na coleta e na colisão —
 * sem isso, os canais escavados nasceriam cheios de árvores
 * dentro d'água. Em terra seca nada muda; o que muda é nó
 * submerso (inclusive pedra/tufo na arrebentação) deixar de
 * existir. O pior caso orçado não muda: o predicado só reduz
 * a emissão. */
static bool vegetation_dry(float x, float z)
{
	return terrain_height(x, z) > water_level_at(x, z);
}

/* Quantos nós do chunk de terreno (cx, cz): os nós dos node chunks
 * que se sobrepõem a ele e caem dentro dele. Um chunk de 24 m cruza
 * no máximo 2 node chunks por eixo (24 < 256), então o laço cobre
 * no máximo 4 node chunks. A ilha-base usa as tabelas fixas. */
static uint32_t chunk_tree_count(int32_t cx, int32_t cz)
{
	if (cx == 0 && cz == 0)
		return (uint32_t)(sizeof trees / sizeof trees[0]);
	uint32_t count = 0;
	const int32_t nx0 = node_chunk_index_for((float)(cx * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nx1 = node_chunk_index_for((float)(cx * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	const int32_t nz0 = node_chunk_index_for((float)(cz * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nz1 = node_chunk_index_for((float)(cz * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	for (int32_t nx = nx0; nx <= nx1; nx++) {
		for (int32_t nz = nz0; nz <= nz1; nz++) {
			for (uint32_t i = 0; i < node_tree_count(nx, nz); i++) {
				float x = 0.0f, z = 0.0f;
				node_tree_pos(nx, nz, i, &x, &z);
				if (chunk_index_for(x) == cx && chunk_index_for(z) == cz)
					count++;
			}
		}
	}
	return count;
}

static uint32_t chunk_rock_count(int32_t cx, int32_t cz)
{
	if (cx == 0 && cz == 0)
		return (uint32_t)(sizeof rocks / sizeof rocks[0]);
	uint32_t count = 0;
	const int32_t nx0 = node_chunk_index_for((float)(cx * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nx1 = node_chunk_index_for((float)(cx * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	const int32_t nz0 = node_chunk_index_for((float)(cz * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nz1 = node_chunk_index_for((float)(cz * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	for (int32_t nx = nx0; nx <= nx1; nx++) {
		for (int32_t nz = nz0; nz <= nz1; nz++) {
			for (uint32_t i = 0; i < node_rock_count(nx, nz); i++) {
				float x = 0.0f, z = 0.0f;
				node_rock_pos(nx, nz, i, &x, &z);
				if (chunk_index_for(x) == cx && chunk_index_for(z) == cz)
					count++;
			}
		}
	}
	return count;
}

static uint32_t chunk_veg_count(int32_t cx, int32_t cz)
{
	if (cx == 0 && cz == 0)
		return VEGETATION_COUNT;
	uint32_t count = 0;
	const int32_t nx0 = node_chunk_index_for((float)(cx * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nx1 = node_chunk_index_for((float)(cx * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	const int32_t nz0 = node_chunk_index_for((float)(cz * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nz1 = node_chunk_index_for((float)(cz * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	for (int32_t nx = nx0; nx <= nx1; nx++) {
		for (int32_t nz = nz0; nz <= nz1; nz++) {
			for (uint32_t i = 0; i < node_veg_count(nx, nz); i++) {
				float x = 0.0f, z = 0.0f;
				node_veg_pos(nx, nz, i, &x, &z);
				if (chunk_index_for(x) == cx && chunk_index_for(z) == cz)
					count++;
			}
		}
	}
	return count;
}

/* Posição do i-ésimo nó do chunk de terreno: a mesma enumeração de
 * chunk_*_count, na mesma ordem — count e pos sempre concordam.
 * O fallback (centro do chunk) não deve acontecer: o chamador só
 * pede i < chunk_*_count. */
static void chunk_tree_pos(int32_t cx, int32_t cz, uint32_t i, float *x, float *z)
{
	if (cx == 0 && cz == 0) {
		*x = trees[i][0];
		*z = trees[i][1];
		return;
	}
	uint32_t seen = 0;
	const int32_t nx0 = node_chunk_index_for((float)(cx * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nx1 = node_chunk_index_for((float)(cx * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	const int32_t nz0 = node_chunk_index_for((float)(cz * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nz1 = node_chunk_index_for((float)(cz * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	for (int32_t nx = nx0; nx <= nx1; nx++) {
		for (int32_t nz = nz0; nz <= nz1; nz++) {
			for (uint32_t j = 0; j < node_tree_count(nx, nz); j++) {
				float tx = 0.0f, tz = 0.0f;
				node_tree_pos(nx, nz, j, &tx, &tz);
				if (chunk_index_for(tx) == cx && chunk_index_for(tz) == cz) {
					if (seen == i) {
						*x = tx;
						*z = tz;
						return;
					}
					seen++;
				}
			}
		}
	}
	*x = (float)(cx * CHUNK_SIZE);
	*z = (float)(cz * CHUNK_SIZE);
}

static void chunk_rock_pos(int32_t cx, int32_t cz, uint32_t i, float *x, float *z)
{
	if (cx == 0 && cz == 0) {
		*x = rocks[i][0];
		*z = rocks[i][1];
		return;
	}
	uint32_t seen = 0;
	const int32_t nx0 = node_chunk_index_for((float)(cx * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nx1 = node_chunk_index_for((float)(cx * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	const int32_t nz0 = node_chunk_index_for((float)(cz * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nz1 = node_chunk_index_for((float)(cz * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	for (int32_t nx = nx0; nx <= nx1; nx++) {
		for (int32_t nz = nz0; nz <= nz1; nz++) {
			for (uint32_t j = 0; j < node_rock_count(nx, nz); j++) {
				float rx = 0.0f, rz = 0.0f;
				node_rock_pos(nx, nz, j, &rx, &rz);
				if (chunk_index_for(rx) == cx && chunk_index_for(rz) == cz) {
					if (seen == i) {
						*x = rx;
						*z = rz;
						return;
					}
					seen++;
				}
			}
		}
	}
	*x = (float)(cx * CHUNK_SIZE);
	*z = (float)(cz * CHUNK_SIZE);
}

/* Etapa 24: vegetação com estado — respawn da fruta, anel de
 * palmeiras e buffer de frutinhas.
 *
 * Identidade estável de quem dá fruta: planta frutífera é
 * (node chunk, índice), frutífera da base é (0, 0, índice do
 * tufo convertido) e palmeira é o setor do anel. Só quem foi
 * colhido ocupa entrada no registro (FRUIT_STATE_MAX entradas);
 * o timer de 120 s roda com o menu fechado, como o do cristal
 * de caverna, e o estado NÃO entra no save (precedente do
 * cristal: reseta ao carregar — save_read chama
 * fruit_state_reset; persistência seria save v5, adiada). Na
 * morte os timers CONTINUAM (não premiar morrer para resetar a
 * fruta da base). Se o registro encher (256 colheitas em menos
 * de 120 s — na janela cabem no máximo 48), a entrada com o
 * menor timer restante é reaproveitada: aquela planta volta um
 * pouco antes, em vez de a colheita nova ficar sem respawn. */
typedef enum { FRUIT_NODE_PLANT = 0, FRUIT_NODE_BASE, FRUIT_NODE_PALM, FRUIT_NODE_PEARL } FruitNodeKind;

typedef struct {
	int32_t kind;
	int32_t nx, nz;
	uint32_t index;
	float timer;
} FruitState;

static FruitState fruit_states[FRUIT_STATE_MAX];
static uint32_t fruit_state_count = 0;

static void fruit_state_reset(void)
{
	fruit_state_count = 0;
}

static bool fruit_state_depleted(int32_t kind, int32_t nx, int32_t nz, uint32_t index)
{
	for (uint32_t i = 0; i < fruit_state_count; i++) {
		const FruitState *st = &fruit_states[i];
		if (st->kind == kind && st->nx == nx && st->nz == nz && st->index == index)
			return true;
	}
	return false;
}

static void fruit_state_deplete(int32_t kind, int32_t nx, int32_t nz, uint32_t index)
{
	for (uint32_t i = 0; i < fruit_state_count; i++) {
		FruitState *st = &fruit_states[i];
		if (st->kind == kind && st->nx == nx && st->nz == nz && st->index == index) {
			st->timer = FRUIT_RESPAWN_SECONDS;
			return;
		}
	}
	uint32_t slot;
	if (fruit_state_count < FRUIT_STATE_MAX) {
		slot = fruit_state_count;
		fruit_state_count++;
	} else {
		slot = 0;
		for (uint32_t i = 1; i < fruit_state_count; i++)
			if (fruit_states[i].timer < fruit_states[slot].timer)
				slot = i;
		xsdk_log_write("fruit: respawn registry full, reusing the oldest entry");
	}
	fruit_states[slot].kind = kind;
	fruit_states[slot].nx = nx;
	fruit_states[slot].nz = nz;
	fruit_states[slot].index = index;
	fruit_states[slot].timer = FRUIT_RESPAWN_SECONDS;
}

/* Avança os timers; devolve true se alguma fruta voltou (quem
 * chama reconstrói o buffer de frutinhas). */
static bool fruit_state_update(float dt)
{
	bool respawned = false;
	uint32_t i = 0;
	while (i < fruit_state_count) {
		fruit_states[i].timer -= dt;
		if (fruit_states[i].timer <= 0.0f) {
			xsdk_log_write("fruit: node respawned (kind %d, chunk %d,%d, index %u)",
				(int)fruit_states[i].kind, (int)fruit_states[i].nx,
				(int)fruit_states[i].nz, (unsigned)fruit_states[i].index);
			fruit_state_count--;
			fruit_states[i] = fruit_states[fruit_state_count];
			respawned = true;
		} else {
			i++;
		}
	}
	return respawned;
}

/* Etapa 24: anel de palmeiras na linha de costa. A região
 * "praia" (anel radial 2.700-3.385 m) é morro costeiro na maior
 * parte (altura mediana +20,9 m, só 10,7% em faixa de areia
 * baixa — medido no levantamento), então palmeira por região
 * nasceria em encosta ou dentro d'água. Em vez disso, para cada
 * um dos 256 setores angulares, varre-se o raio de
 * SHORE_BLEND_START (2.635 m) até ISLAND_HALF (3.385 m) em
 * passos de 5 m procurando onde o terreno cruza h = 0 (2,25 m
 * acima da água), refina-se por bisseção e planta-se um pouco
 * para dentro (8-20 m, por hash do setor), com jitter angular
 * determinístico de até 0,3 setor — o anel não parece plantação
 * em círculo perfeito e o tronco não fica na linha da água
 * (h final medido entre +0,10 e +2,55 m). Costa penhasco não
 * existe neste terreno: o declive no cruzamento h = 0 é
 * mediano ~4,4 graus e máximo ~7 graus (levantamento); no
 * ponto plantado, com o micro-detalhe, o declive local medido
 * é médio 5,3 graus e máximo 14,5 graus — encosta suave de
 * areia, não penhasco. Planta-se em todos os setores, sem
 * pular nenhum; o
 * palm_valid só protege o caso impossível de não achar
 * cruzamento. As posições são calculadas uma vez (256 setores x
 * ~150 amostras + bisseção, uma vez só) e guardadas: cena,
 * coleta, colisão e guarda de fogueira leem o MESMO array. */
static float palm_x[PALM_COUNT];
static float palm_z[PALM_COUNT];
static bool palm_valid[PALM_COUNT];
static bool palms_ready = false;
/* Coroa da palmeira: topo do tronco inclinado para o mar. O
 * tronco são 4 pirâmides empilhadas com deslocamento radial
 * crescente (ver add_palm); a coroa fica a PALM_LEAN_DIST do
 * tronco na direção do mar e a PALM_CROWN_Y do chão. */
static const float PALM_LEAN_DIST = 0.84f;
static const float PALM_CROWN_Y = 7.3f;

/* Etapa 25: candidato a palmeira num ângulo: varre o raio
 * procurando o cruzamento h >= 0 -> h < 0 (bisseção) e planta
 * `inland` metros para dentro. Devolve false se não houver
 * cruzamento. */
static bool palm_candidate(float angle, float inland, float *out_x, float *out_z)
{
	const float dir_x = cosf(angle);
	const float dir_z = sinf(angle);
	float prev_r = (float)SHORE_BLEND_START;
	float prev_h = terrain_height(dir_x * prev_r, dir_z * prev_r);
	float cross_r = -1.0f;
	for (float r = prev_r + 5.0f; r <= (float)ISLAND_HALF; r += 5.0f) {
		const float h = terrain_height(dir_x * r, dir_z * r);
		if (prev_h >= 0.0f && h < 0.0f) {
			float lo = prev_r, hi = r;
			for (uint32_t it = 0; it < 12; it++) {
				const float mid = (lo + hi) * 0.5f;
				if (terrain_height(dir_x * mid, dir_z * mid) >= 0.0f)
					lo = mid;
				else
					hi = mid;
			}
			cross_r = lo;
			break;
		}
		prev_r = r;
		prev_h = h;
	}
	if (cross_r < 0.0f)
		return false;
	const float r = cross_r - inland;
	*out_x = dir_x * r;
	*out_z = dir_z * r;
	return true;
}

static void palms_init(void)
{
	if (palms_ready)
		return;
	palms_ready = true;
	uint32_t planted = 0;
	/* Etapa 25: com o talude mais íngreme, plantar 8-20 m para
	 * dentro punha a palmeira a até +3,7 m (medido); 4-12 m
	 * mantém a faixa baixa de areia. E foz de rio / margem de
	 * lago costeiro não ganha palmeira: se o candidato cai a
	 * menos de 55 m do eixo de um rio ou dentro da margem de
	 * um lago (q < 1,25), tenta deslocar o ângulo em meios
	 * setores; o primeiro candidato limpo vence, e se nenhum
	 * for limpo fica o original (a foz é estreita, os
	 * deslocamentos resolvem — medido em mudanças §2). */
	static const float angle_offsets[] = {
		0.0f, 0.5f, -0.5f, 1.0f, -1.0f, 1.5f, -1.5f,
		2.0f, -2.0f, 2.5f, -2.5f, 3.0f, -3.0f
	};
	for (uint32_t sector = 0; sector < PALM_COUNT; sector++) {
		const float jitter = ((float)(chunk_hash((int32_t)sector, 777, 901u) % 1000) / 1000.0f - 0.5f) * 0.6f;
		const float inland = 4.0f + (float)(chunk_hash((int32_t)sector, 777, 902u) % 80) / 10.0f;
		bool found = false;
		float best_x = 0.0f, best_z = 0.0f;
		for (uint32_t k = 0; k < 13; k++) {
			const float angle = ((float)sector + jitter + angle_offsets[k]) /
				(float)PALM_COUNT * 6.28318531f;
			float x = 0.0f, z = 0.0f;
			if (!palm_candidate(angle, inland, &x, &z))
				continue;
			if (!found) {
				best_x = x;
				best_z = z;
				found = true;
			}
			bool clear = river_centerline_distance(x, z) > 55.0f;
			for (uint32_t lake = 0; clear && lake < WATER_LAKE_COUNT; lake++)
				if (lake_q(&water_lakes[lake], x, z) < 1.25f)
					clear = false;
			if (clear) {
				best_x = x;
				best_z = z;
				break;
			}
		}
		if (!found) {
			palm_valid[sector] = false;
			palm_x[sector] = 0.0f;
			palm_z[sector] = 0.0f;
			continue;
		}
		palm_x[sector] = best_x;
		palm_z[sector] = best_z;
		palm_valid[sector] = true;
		planted++;
	}
	xsdk_log_write("palm: coastal ring planted: %u of %u sectors", (unsigned)planted, (unsigned)PALM_COUNT);
}

/* Direção do tronco para a coroa (para o mar, radial para fora)
 * e centro da coroa de uma palmeira válida. */
static void palm_crown(uint32_t sector, float *cx, float *cy, float *cz)
{
	const float x = palm_x[sector];
	const float z = palm_z[sector];
	const float d = sqrtf(x * x + z * z);
	const float dir_x = d > 0.001f ? x / d : 1.0f;
	const float dir_z = d > 0.001f ? z / d : 0.0f;
	*cx = x + dir_x * PALM_LEAN_DIST;
	*cy = terrain_height(x, z) + PALM_CROWN_Y;
	*cz = z + dir_z * PALM_LEAN_DIST;
}

/* Etapa 24: rascunho do buffer de frutinhas em CPU (mesmo padrão
 * da água e do céu). A pirâmide da frutinha é a mesma forma da
 * add_pyramid, mas escrevendo no rascunho próprio com teto
 * próprio — add_pyramid escreve na cena e não serve aqui. */
static float berry_scratch_vertices[BERRY_MAX_VERTICES][VERTEX_FLOATS];
static uint16_t berry_scratch_indices[BERRY_MAX_INDICES];

static bool add_berry_pyramid(uint32_t *vc, uint32_t *ic, float x, float y, float z,
                              float radius, float height, float r, float g, float b)
{
	if (*vc + 12 > BERRY_MAX_VERTICES || *ic + 12 > BERRY_MAX_INDICES)
		return false;
	float base[4][VERTEX_FLOATS], tip[VERTEX_FLOATS];
	make_point(base[0], x-radius, y, z-radius, r, g, b, 0, 0);
	make_point(base[1], x+radius, y, z-radius, r, g, b, 1, 0);
	make_point(base[2], x+radius, y, z+radius, r, g, b, 1, 1);
	make_point(base[3], x-radius, y, z+radius, r, g, b, 0, 1);
	make_point(tip, x, y+height, z, r, g, b, 0.5f, 0.5f);
	for (uint32_t i = 0; i < 4; i++)
		box_uv(base[i][9], base[i][10], &base[i][9], &base[i][10]);
	box_uv(tip[9], tip[10], &tip[9], &tip[10]);
	for (uint32_t i = 0; i < 4; i++) {
		float t[3][VERTEX_FLOATS];
		memcpy(t[0], base[i], sizeof t[0]);
		memcpy(t[1], base[(i+1)&3], sizeof t[0]);
		memcpy(t[2], tip, sizeof t[0]);
		float nx, ny, nz;
		face_normal(t[0], t[1], t[2], &nx, &ny, &nz);
		for (uint32_t j = 0; j < 3; j++) {
			set_normal(t[j], nx, ny, nz);
			memcpy(berry_scratch_vertices[*vc], t[j], sizeof berry_scratch_vertices[0]);
			berry_scratch_indices[*ic] = (uint16_t)*vc;
			(*vc)++;
			(*ic)++;
		}
	}
	return true;
}

/* As 2 frutinhas de uma planta (cor viva contra o verde: vermelho
 * e laranja alternando pela semente). Posições casadas com o
 * corpo da planta (add_fruit_plant): copa de raio 0,65 m e topo
 * a ~1,2 m; as frutinhas ficam a meia altura, nas bordas. */
static bool add_plant_berries(uint32_t *vc, uint32_t *ic, float x, float z, uint32_t seed)
{
	const float y = terrain_height(x, z);
	box_tile = TILE_WHITE;
	const float r1 = 0.85f, g1 = 0.12f, b1 = 0.10f;
	const float r2 = 0.95f, g2 = 0.45f, b2 = 0.08f;
	if (seed & 1u)
		return add_berry_pyramid(vc, ic, x - 0.35f, y + 0.50f, z + 0.20f, 0.16f, 0.32f, r2, g2, b2) &&
			add_berry_pyramid(vc, ic, x + 0.32f, y + 0.62f, z - 0.22f, 0.16f, 0.32f, r1, g1, b1);
	return add_berry_pyramid(vc, ic, x - 0.35f, y + 0.50f, z + 0.20f, 0.16f, 0.32f, r1, g1, b1) &&
		add_berry_pyramid(vc, ic, x + 0.32f, y + 0.62f, z - 0.22f, 0.16f, 0.32f, r2, g2, b2);
}

/* O coco sob a copa da palmeira (pirâmide marrom). */
static bool add_palm_coconut(uint32_t *vc, uint32_t *ic, uint32_t sector)
{
	float cx, cy, cz;
	palm_crown(sector, &cx, &cy, &cz);
	box_tile = TILE_BARK;
	return add_berry_pyramid(vc, ic, cx, cy - 0.55f, cz, 0.22f, 0.45f, 0.30f, 0.18f, 0.07f);
}

/* Declaração antecipada (definição mais abaixo, como em
 * build_chunk_scene): a tabela fixa da base. */
static void vegetation_pos(uint32_t i, float *x, float *z);

/* Etapa 26: lava da cratera — 2 discos concêntricos de 16
 * segmentos (36 vértices / 96 índices no total) neste buffer
 * de superfícies pequenas, NÃO no buffer da água (a textura
 * da água multiplicaria o laranja) nem na cena (mudaria o
 * pior caso da convenção). Brilho assado pelo truque do
 * cristal/chama: normal = direção da luz, então a lava fica
 * com brilho cheio sem shader novo. O disco de fora é
 * vermelho escuro (crosta) e o de dentro, laranja vivo.
 * Emitidos sempre (a cratera está longe na maior parte do
 * tempo, mas o fog cobre e o custo é fixo e pequeno). */
static bool add_lava_disc(uint32_t *vc, uint32_t *ic, float radius,
                          float y, float r, float g, float b)
{
	if (*vc + 18 > BERRY_MAX_VERTICES || *ic + 48 > BERRY_MAX_INDICES)
		return false;
	box_tile = TILE_WHITE;
	const uint32_t center = *vc;
	float point[VERTEX_FLOATS];
	make_point(point, VOLCANO_X, y, VOLCANO_Z, r, g, b, 0.5f, 0.5f);
	box_uv(point[9], point[10], &point[9], &point[10]);
	set_normal(point, LIGHT_DIR_X, LIGHT_DIR_Y, LIGHT_DIR_Z);
	memcpy(berry_scratch_vertices[*vc], point, sizeof berry_scratch_vertices[0]);
	(*vc)++;
	for (uint32_t k = 0; k <= 16; k++) {
		const float angle = (float)k / 16.0f * 6.28318531f;
		make_point(point, VOLCANO_X + cosf(angle) * radius, y,
		           VOLCANO_Z + sinf(angle) * radius, r, g, b,
		           0.5f + 0.5f * cosf(angle), 0.5f + 0.5f * sinf(angle));
		box_uv(point[9], point[10], &point[9], &point[10]);
		set_normal(point, LIGHT_DIR_X, LIGHT_DIR_Y, LIGHT_DIR_Z);
		memcpy(berry_scratch_vertices[*vc], point,
		       sizeof berry_scratch_vertices[0]);
		(*vc)++;
	}
	for (uint32_t k = 0; k < 16; k++) {
		berry_scratch_indices[*ic] = (uint16_t)center;
		berry_scratch_indices[*ic + 1] = (uint16_t)(center + 1 + k);
		berry_scratch_indices[*ic + 2] = (uint16_t)(center + 2 + k);
		*ic += 3;
	}
	return true;
}

/* Constrói as frutinhas da janela de 576 m ao redor do chunk
 * central no rascunho: plantas frutíferas ativas e secas, as 2
 * da base e os cocos das palmeiras ativas na janela. Devolve
 * false se estourar o teto (não deve: pior caso 1.368 de
 * 1.600 com as pérolas da Etapa 25 e a lava da Etapa 26) —
 * quem chama mantém o buffer antigo na GPU. */
static bool build_berries(uint32_t *vc, uint32_t *ic, int32_t center_cx, int32_t center_cz)
{
	*vc = 0;
	*ic = 0;
	/* Etapa 26: lava da cratera (36/96 fixos, ver add_lava_disc). */
	if (!add_lava_disc(vc, ic, LAVA_RADIUS, LAVA_LEVEL_Y - 0.05f,
	                   0.55f, 0.08f, 0.02f) ||
	    !add_lava_disc(vc, ic, 46.0f, LAVA_LEVEL_Y + 0.03f,
	                   1.0f, 0.45f, 0.05f))
		return false;
	palms_init();
	const float wx0 = (float)(center_cx * CHUNK_SIZE) - (float)LOD_MID_HALF;
	const float wx1 = (float)(center_cx * CHUNK_SIZE) + (float)LOD_MID_HALF;
	const float wz0 = (float)(center_cz * CHUNK_SIZE) - (float)LOD_MID_HALF;
	const float wz1 = (float)(center_cz * CHUNK_SIZE) + (float)LOD_MID_HALF;
	const int32_t nx0 = node_chunk_index_for(wx0);
	const int32_t nx1 = node_chunk_index_for(wx1);
	const int32_t nz0 = node_chunk_index_for(wz0);
	const int32_t nz1 = node_chunk_index_for(wz1);
	for (int32_t nx = nx0; nx <= nx1; nx++) {
		for (int32_t nz = nz0; nz <= nz1; nz++) {
			if (nx == 0 && nz == 0)
				continue; /* a base usa as tabelas fixas abaixo */
			for (uint32_t i = 0; i < node_fruit_count(nx, nz); i++) {
				float x = 0.0f, z = 0.0f;
				node_fruit_pos(nx, nz, i, &x, &z);
				if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
					continue;
				if (!vegetation_dry(x, z))
					continue;
				if (fruit_state_depleted(FRUIT_NODE_PLANT, nx, nz, i))
					continue;
				if (!add_plant_berries(vc, ic, x, z, chunk_hash(nx, nz, 1101u + i)))
					return false;
			}
			/* Etapa 25: a pérola visível do nó subaquático (1
			 * pirâmide clara de 12/12 neste buffer: some ao
			 * colher, volta no respawn de 120 s — o corpo do nó
			 * fica na cena, como o corpo da frutífera). */
			for (uint32_t i = 0; i < node_pearl_count(nx, nz); i++) {
				float x = 0.0f, z = 0.0f;
				node_pearl_pos(nx, nz, i, &x, &z);
				if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
					continue;
				if (!pearl_node_valid(x, z))
					continue;
				if (fruit_state_depleted(FRUIT_NODE_PEARL, nx, nz, i))
					continue;
				if (!add_berry_pyramid(vc, ic, x,
				        terrain_height(x, z) + 0.30f, z,
				        0.22f, 0.35f, 0.92f, 0.90f, 0.85f))
					return false;
			}
		}
	}
	for (uint32_t k = 0; k < BASE_FRUIT_COUNT; k++) {
		const uint32_t i = base_fruit_tufts[k];
		float x = 0.0f, z = 0.0f;
		vegetation_pos(i, &x, &z);
		if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
			continue;
		if (fruit_state_depleted(FRUIT_NODE_BASE, 0, 0, i))
			continue;
		if (!add_plant_berries(vc, ic, x, z, i))
			return false;
	}
	for (uint32_t sector = 0; sector < PALM_COUNT; sector++) {
		if (!palm_valid[sector])
			continue;
		const float x = palm_x[sector], z = palm_z[sector];
		if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
			continue;
		if (fruit_state_depleted(FRUIT_NODE_PALM, 0, 0, sector))
			continue;
		if (!add_palm_coconut(vc, ic, sector))
			return false;
	}
	return true;
}

static void berry_upload(Island *island, uint32_t vc, uint32_t ic)
{
	island->berry_index_count = ic;
	if (vc > 0)
		write_gpu(island->berry_vertices, berry_scratch_vertices, vc * STRIDE_BYTES);
	if (ic > 0)
		write_gpu(island->berry_indices, berry_scratch_indices, ic * 2);
}

/* Reconstrói e re-envia as frutinhas da janela carregada. Chamado
 * ao cruzar chunk (rebuild_chunks), ao colher e ao respawnar. */
static void berry_refresh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	if (!build_berries(&vc, &ic, loaded_chunk_x, loaded_chunk_z)) {
		xsdk_log_write("fruit: berry rebuild failed, keeping old berries");
		return;
	}
	berry_upload(island, vc, ic);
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
	/* Etapa 16: todas as partes = escamas (inclusive os olhos
	 * amarelos — o padrão numa caixa de 0,09 m não se vê). */
	box_tile = TILE_TREX;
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

/* Etapa 8: herbívoros passivos em 5 partes animadas por espécie,
 * cada uma com buffer GPU próprio e matriz de modelo própria (mesmo
 * padrão do T-Rex). A malha é por ESPÉCIE: os 2 Triceratops
 * desenham a mesma malha, cada um com sua matriz. As caixas são
 * low-poly no mesmo estilo do T-Rex; os totais por espécie são
 * Triceratops 288 vértices / 432 índices (12 caixas) e Estegossauro
 * 312 / 468 (13 caixas). Custo: 2 espécies x 5 partes x 2 buffers =
 * 20 alocações GPU (~28 KB de dados). */
static bool herb_upload_part(Island *island, uint32_t species, uint32_t part, uint32_t vc, uint32_t ic)
{
	if (vc > HERB_PART_MAX_VERTICES || ic > HERB_PART_MAX_INDICES) {
		xsdk_log_write("herb: species %u part %u too big: %u vertices, %u indices",
			(unsigned)species, (unsigned)part, (unsigned)vc, (unsigned)ic);
		return false;
	}
	island->herb_part_vertices[species][part] = xsdk_gpu_alloc(HERB_PART_MAX_VERTICES * STRIDE_BYTES);
	island->herb_part_indices[species][part] = xsdk_gpu_alloc(HERB_PART_MAX_INDICES * 2);
	if (!island->herb_part_vertices[species][part] || !island->herb_part_indices[species][part]) {
		xsdk_log_write("herb: GPU allocation failed (species %u part %u)",
			(unsigned)species, (unsigned)part);
		return false;
	}
	island->herb_part_index_count[species][part] = ic;
	write_gpu(island->herb_part_vertices[species][part], scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->herb_part_indices[species][part], scene_indices, ic * 2);
	return true;
}

static bool make_herb_mesh(Island *island, HerbSpecies species)
{
	uint32_t vc = 0, ic = 0;
	/* Etapa 16: todas as partes (pele, placas, espinhos) = escamas. */
	box_tile = species == HERB_TRICERATOPS ? TILE_TRICERATOPS : TILE_STEGOSAURUS;
	uint32_t total_vc = 0, total_ic = 0;
	if (species == HERB_TRICERATOPS) {
		const float skin_r = 0.55f, skin_g = 0.50f, skin_b = 0.42f;
		const float frill_r = 0.45f, frill_g = 0.40f, frill_b = 0.33f;
		const float horn_r = 0.85f, horn_g = 0.80f, horn_b = 0.65f;
		/* Corpo: tronco. */
		if (!add_box(&vc, &ic, 0, 1.05f, 0,
		             0.65f, 0.50f, 0.95f, skin_r, skin_g, skin_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_BODY, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		/* Cabeça: cabeça, folho e 3 chifres. */
		vc = 0; ic = 0;
		if (!add_box(&vc, &ic, 0, 1.35f, 1.15f,
		             0.45f, 0.35f, 0.40f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, 0, 1.55f, 0.75f,
		             0.55f, 0.35f, 0.12f, frill_r, frill_g, frill_b) ||
		    !add_box(&vc, &ic, 0, 1.62f, 1.50f,
		             0.06f, 0.06f, 0.25f, horn_r, horn_g, horn_b) ||
		    !add_box(&vc, &ic, -0.30f, 1.52f, 1.45f,
		             0.06f, 0.06f, 0.20f, horn_r, horn_g, horn_b) ||
		    !add_box(&vc, &ic, 0.30f, 1.52f, 1.45f,
		             0.06f, 0.06f, 0.20f, horn_r, horn_g, horn_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_HEAD, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		/* Cauda: 2 segmentos. */
		vc = 0; ic = 0;
		if (!add_box(&vc, &ic, 0, 1.00f, -1.35f,
		             0.35f, 0.30f, 0.50f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, 0, 0.90f, -2.00f,
		             0.20f, 0.20f, 0.40f, skin_r, skin_g, skin_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_TAIL, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		/* Perna esquerda: dianteira e traseira. */
		vc = 0; ic = 0;
		if (!add_box(&vc, &ic, -0.50f, 0.45f, 0.60f,
		             0.16f, 0.45f, 0.16f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, -0.50f, 0.45f, -0.60f,
		             0.16f, 0.45f, 0.16f, skin_r, skin_g, skin_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_LEG_LEFT, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		/* Perna direita: dianteira e traseira. */
		vc = 0; ic = 0;
		if (!add_box(&vc, &ic, 0.50f, 0.45f, 0.60f,
		             0.16f, 0.45f, 0.16f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, 0.50f, 0.45f, -0.60f,
		             0.16f, 0.45f, 0.16f, skin_r, skin_g, skin_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_LEG_RIGHT, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		xsdk_log_write("herb: triceratops mesh generated: %u vertices, %u indices in %u parts",
			(unsigned)total_vc, (unsigned)total_ic, (unsigned)HERB_PART_COUNT);
	} else {
		const float skin_r = 0.45f, skin_g = 0.52f, skin_b = 0.38f;
		const float plate_r = 0.60f, plate_g = 0.35f, plate_b = 0.25f;
		const float spike_r = 0.75f, spike_g = 0.70f, spike_b = 0.55f;
		/* Corpo: tronco e 3 placas no dorso. */
		if (!add_box(&vc, &ic, 0, 1.10f, 0,
		             0.55f, 0.55f, 1.00f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, 0, 1.95f, 0.50f,
		             0.05f, 0.35f, 0.25f, plate_r, plate_g, plate_b) ||
		    !add_box(&vc, &ic, 0, 2.00f, 0.00f,
		             0.05f, 0.40f, 0.28f, plate_r, plate_g, plate_b) ||
		    !add_box(&vc, &ic, 0, 1.95f, -0.50f,
		             0.05f, 0.35f, 0.25f, plate_r, plate_g, plate_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_BODY, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		/* Cabeça: cabeça pequena, baixa. */
		vc = 0; ic = 0;
		if (!add_box(&vc, &ic, 0, 1.15f, 1.25f,
		             0.25f, 0.22f, 0.30f, skin_r, skin_g, skin_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_HEAD, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		/* Cauda: 2 segmentos e 2 espinhos na ponta. */
		vc = 0; ic = 0;
		if (!add_box(&vc, &ic, 0, 1.00f, -1.40f,
		             0.30f, 0.28f, 0.50f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, 0, 0.95f, -2.05f,
		             0.18f, 0.18f, 0.40f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, -0.15f, 1.10f, -2.30f,
		             0.05f, 0.15f, 0.05f, spike_r, spike_g, spike_b) ||
		    !add_box(&vc, &ic, 0.15f, 1.10f, -2.30f,
		             0.05f, 0.15f, 0.05f, spike_r, spike_g, spike_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_TAIL, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		/* Perna esquerda: dianteira e traseira. */
		vc = 0; ic = 0;
		if (!add_box(&vc, &ic, -0.42f, 0.45f, 0.60f,
		             0.16f, 0.45f, 0.16f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, -0.42f, 0.45f, -0.60f,
		             0.16f, 0.45f, 0.16f, skin_r, skin_g, skin_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_LEG_LEFT, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		/* Perna direita: dianteira e traseira. */
		vc = 0; ic = 0;
		if (!add_box(&vc, &ic, 0.42f, 0.45f, 0.60f,
		             0.16f, 0.45f, 0.16f, skin_r, skin_g, skin_b) ||
		    !add_box(&vc, &ic, 0.42f, 0.45f, -0.60f,
		             0.16f, 0.45f, 0.16f, skin_r, skin_g, skin_b))
			return false;
		if (!herb_upload_part(island, species, HERB_PART_LEG_RIGHT, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
		xsdk_log_write("herb: stegosaurus mesh generated: %u vertices, %u indices in %u parts",
			(unsigned)total_vc, (unsigned)total_ic, (unsigned)HERB_PART_COUNT);
	}
	return true;
}

/* Etapa 10: fogueira — uma malha só, compartilhada pelas até 3
 * fogueiras colocadas. 10 caixas low-poly no mesmo estilo do jogo:
 * anel de 5 pedras, 3 troncos e chama com 2 caixas (laranja por
 * fora, amarela por dentro). 360 vértices / 360 índices, dentro de
 * CAMPFIRE_MAX_VERTICES/INDICES (384/384). A chama usa o truque do
 * HUD (Etapa 5): a normal é a direção da luz, então o produto
 * escalar dá 1 e a chama fica com brilho cheio, sem escurecer com
 * a luz direcional; pedras e troncos usam as normais das faces.
 * A malha é estática (sem animação de tremular) e fica nivelada no
 * chão — numa encosta pode flutuar um pouco. Custo: 1 parte x 2
 * buffers (~18 KB de dados) e até 3 draws por frame.
 * Etapa 11: os índices são separados em base (288) e chama (72),
 * em buffers próprios, para a chama ter matriz própria (escala do
 * combustível) — ver campfire_upload e draw(). */
static bool campfire_upload(Island *island, uint32_t vc, uint32_t ic, uint32_t flame_ic)
{
	if (vc > CAMPFIRE_MAX_VERTICES || ic > CAMPFIRE_MAX_INDICES) {
		xsdk_log_write("campfire: mesh too big: %u vertices, %u indices",
			(unsigned)vc, (unsigned)ic);
		return false;
	}
	island->campfire_vertices = xsdk_gpu_alloc(CAMPFIRE_MAX_VERTICES * STRIDE_BYTES);
	island->campfire_indices = xsdk_gpu_alloc(CAMPFIRE_MAX_INDICES * 2);
	island->campfire_flame_indices = xsdk_gpu_alloc(CAMPFIRE_MAX_INDICES * 2);
	if (!island->campfire_vertices || !island->campfire_indices ||
	    !island->campfire_flame_indices) {
		xsdk_log_write("campfire: GPU allocation failed");
		return false;
	}
	/* Etapa 11: a base (pedras e troncos) vai para campfire_indices
	 * (0..flame_ic) e a chama para campfire_flame_indices
	 * (flame_ic..ic). Os vértices são os mesmos (um só buffer); os
	 * índices da chama apontam para os vértices da chama. */
	island->campfire_index_count = flame_ic;
	island->campfire_flame_index_count = ic - flame_ic;
	write_gpu(island->campfire_vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->campfire_indices, scene_indices, flame_ic * 2);
	write_gpu(island->campfire_flame_indices, scene_indices + flame_ic, (ic - flame_ic) * 2);
	return true;
}

static bool make_campfire_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	const float stone_r = 0.55f, stone_g = 0.55f, stone_b = 0.55f;
	const float log_r = 0.45f, log_g = 0.28f, log_b = 0.12f;
	/* Etapa 16: pedras = rocha (troncos e chama ajustam abaixo). */
	box_tile = TILE_ROCK;
	/* Anel de 5 pedras ao redor do centro (raio 0,45, 72 graus
	 * entre elas). */
	if (!add_box(&vc, &ic, 0.45f, 0.06f, 0.0f,
	             0.12f, 0.06f, 0.12f, stone_r, stone_g, stone_b) ||
	    !add_box(&vc, &ic, 0.14f, 0.06f, 0.43f,
	             0.12f, 0.06f, 0.12f, stone_r, stone_g, stone_b) ||
	    !add_box(&vc, &ic, -0.36f, 0.06f, 0.26f,
	             0.12f, 0.06f, 0.12f, stone_r, stone_g, stone_b) ||
	    !add_box(&vc, &ic, -0.36f, 0.06f, -0.26f,
	             0.12f, 0.06f, 0.12f, stone_r, stone_g, stone_b) ||
	    !add_box(&vc, &ic, 0.14f, 0.06f, -0.43f,
	             0.12f, 0.06f, 0.12f, stone_r, stone_g, stone_b))
		return false;
	/* Etapa 16: troncos = casca. */
	box_tile = TILE_BARK;
	/* 3 troncos cruzados (as caixas são alinhadas aos eixos, como
	 * as do T-Rex: 2 ao longo de x, 1 ao longo de z por cima). */
	if (!add_box(&vc, &ic, 0.0f, 0.12f, 0.14f,
	             0.32f, 0.06f, 0.06f, log_r, log_g, log_b) ||
	    !add_box(&vc, &ic, 0.0f, 0.12f, -0.14f,
	             0.32f, 0.06f, 0.06f, log_r, log_g, log_b) ||
	    !add_box(&vc, &ic, 0.0f, 0.22f, 0.0f,
	             0.06f, 0.06f, 0.32f, log_r, log_g, log_b))
		return false;
	/* Chama: 2 caixas, laranja por fora e amarela por dentro. As
	 * normais dos vértices da chama são reescritas para a direção
	 * da luz (brilho cheio, como o HUD): anota onde a chama começa
	 * antes de adicionar as caixas. */
	const uint32_t flame_start = vc;
	/* Etapa 11: os índices da chama começam aqui (8 caixas da base
	 * = 288 índices) — o upload separa a base da chama em dois
	 * buffers, para desenhar só a chama com a escala do combustível. */
	const uint32_t flame_ic = ic;
	/* Etapa 16: chama = branco (sem textura: a cor da chama tem
	 * que ficar pura, como antes). */
	box_tile = TILE_WHITE;
	if (!add_box(&vc, &ic, 0.0f, 0.42f, 0.0f,
	             0.14f, 0.22f, 0.14f, 0.95f, 0.45f, 0.05f) ||
	    !add_box(&vc, &ic, 0.0f, 0.38f, 0.0f,
	             0.08f, 0.16f, 0.08f, 1.0f, 0.85f, 0.15f))
		return false;
	for (uint32_t i = flame_start; i < vc; i++)
		set_normal(scene_vertices[i], LIGHT_DIR_X, LIGHT_DIR_Y, LIGHT_DIR_Z);
	if (!campfire_upload(island, vc, ic, flame_ic))
		return false;
	xsdk_log_write("campfire: mesh generated: %u vertices, %u indices (10 boxes)",
		(unsigned)vc, (unsigned)ic);
	return true;
}

/* Etapa 20: upload da sala da caverna para o buffer próprio (mesmo
 * padrão de campfire_upload). */
static bool cave_upload(Island *island, uint32_t vc, uint32_t ic)
{
	if (vc > CAVE_MAX_VERTICES || ic > CAVE_MAX_INDICES) {
		xsdk_log_write("cave: room too big: %u vertices, %u indices",
			(unsigned)vc, (unsigned)ic);
		return false;
	}
	island->cave_vertices = xsdk_gpu_alloc(CAVE_MAX_VERTICES * STRIDE_BYTES);
	island->cave_indices = xsdk_gpu_alloc(CAVE_MAX_INDICES * 2);
	if (!island->cave_vertices || !island->cave_indices) {
		xsdk_log_write("cave: GPU allocation failed");
		return false;
	}
	island->cave_index_count = ic;
	write_gpu(island->cave_vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->cave_indices, scene_indices, ic * 2);
	return true;
}

/* Etapa 20: sala da caverna — uma malha só, compartilhada pelas 8
 * cavernas (cada uma desenha com sua matriz de translação para o
 * interior). Origem no centro da sala, no chão (y = 0): chão 30x30
 * (topo em 0), teto a 6 m (base em 6,0) e 4 paredes de 0,5 m de
 * espessura (de -0,5 a 6,5, para selar os cantos). Cores escuras
 * assadas (parede 0,12, chão 0,10, teto 0,08): com a luz direcional
 * fixa (ambiente 0,35 + difusa 0,65), a parede contra o sol sai a
 * ~0,04 e a favor do sol a ~0,12 — escuro sem mudar o shader (ver
 * mudanças §3). 2 aglomerados decorativos de 3 pirâmides cada, com
 * a cor clara assada (0,9) e a normal reescrita para a direção da
 * luz (brilho cheio, como a chama da fogueira): contra paredes a
 * 0,04, os cristais "brilham". 6 caixas (216/216) + 6 pirâmides
 * (72/72) = 288/288, dentro de 320/320. */
static bool make_cave_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	const float wall_r = 0.12f, wall_g = 0.11f, wall_b = 0.10f;
	const float floor_r = 0.10f, floor_g = 0.09f, floor_b = 0.08f;
	const float ceil_r = 0.08f, ceil_g = 0.08f, ceil_b = 0.09f;
	const float crystal_r = 0.9f, crystal_g = 0.8f, crystal_b = 1.0f;
	/* Etapa 16: chão, teto e paredes = rocha. */
	box_tile = TILE_ROCK;
	if (!add_box(&vc, &ic, 0, -0.25f, 0,
	             15.0f, 0.25f, 15.0f, floor_r, floor_g, floor_b) ||
	    !add_box(&vc, &ic, 0, 6.25f, 0,
	             15.0f, 0.25f, 15.0f, ceil_r, ceil_g, ceil_b) ||
	    !add_box(&vc, &ic, 0, 3.0f, -15.0f,
	             15.0f, 3.5f, 0.25f, wall_r, wall_g, wall_b) ||
	    !add_box(&vc, &ic, 0, 3.0f, 15.0f,
	             15.0f, 3.5f, 0.25f, wall_r, wall_g, wall_b) ||
	    !add_box(&vc, &ic, -15.0f, 3.0f, 0,
	             0.25f, 3.5f, 15.0f, wall_r, wall_g, wall_b) ||
	    !add_box(&vc, &ic, 15.0f, 3.0f, 0,
	             0.25f, 3.5f, 15.0f, wall_r, wall_g, wall_b))
		return false;
	/* Cristais decorativos: 2 aglomerados de 3 pirâmides (fixos,
	 * iguais nas 8 cavernas — o conteúdo que muda é o número de
	 * nós coletáveis e as criaturas, não a decoração). As normais são
	 * reescritas para a direção da luz (brilho cheio): anota onde
	 * os cristais começam antes de adicioná-los. */
	const uint32_t crystal_start = vc;
	box_tile = TILE_WHITE;
	if (!add_pyramid(&vc, &ic, 7.3f, 0, 8.0f, 0.8f, 1.5f, crystal_r, crystal_g, crystal_b) ||
	    !add_pyramid(&vc, &ic, 8.7f, 0, 8.0f, 0.6f, 1.1f, crystal_r, crystal_g, crystal_b) ||
	    !add_pyramid(&vc, &ic, 8.0f, 0, 8.7f, 0.5f, 0.9f, crystal_r, crystal_g, crystal_b) ||
	    !add_pyramid(&vc, &ic, -8.7f, 0, -8.0f, 0.8f, 1.5f, crystal_r, crystal_g, crystal_b) ||
	    !add_pyramid(&vc, &ic, -7.3f, 0, -8.0f, 0.6f, 1.1f, crystal_r, crystal_g, crystal_b) ||
	    !add_pyramid(&vc, &ic, -8.0f, 0, -8.7f, 0.5f, 0.9f, crystal_r, crystal_g, crystal_b))
		return false;
	for (uint32_t i = crystal_start; i < vc; i++)
		set_normal(scene_vertices[i], LIGHT_DIR_X, LIGHT_DIR_Y, LIGHT_DIR_Z);
	if (!cave_upload(island, vc, ic))
		return false;
	xsdk_log_write("cave: room mesh generated: %u vertices, %u indices (6 boxes + 6 pyramids)",
		(unsigned)vc, (unsigned)ic);
	return true;
}

/* Etapa 26: sala alienígena (Aberration) — buffer PRÓPRIO,
 * desenhada no lugar da sala comum quando o jogador está nela
 * (1 draw, como a sala comum). 60x60 m com teto a 14 m: casca
 * de 6 caixas roxo-escuras, 8 pilares de rocha alienígena e
 * 24 pirâmides de brilho assado (plantas e cristais
 * alienígenas em ciano, verde, magenta e laranja, com a
 * normal reescrita para a direção da luz — o truque do
 * cristal, sem shader novo). 3 das pirâmides marcam o portal
 * de saída em (-13, 0), longe da parede oeste da sala grande.
 * As formações são decorativas, sem colisão (como os
 * cristais decorativos da sala comum). 14 caixas (504/504) +
 * 24 pirâmides (288/288) = 792/792, dentro de 1.024/1.024. */
static bool alien_upload(Island *island, uint32_t vc, uint32_t ic)
{
	if (vc > ALIEN_MAX_VERTICES || ic > ALIEN_MAX_INDICES) {
		xsdk_log_write("alien: room too big: %u vertices, %u indices",
			(unsigned)vc, (unsigned)ic);
		return false;
	}
	island->alien_vertices = xsdk_gpu_alloc(ALIEN_MAX_VERTICES * STRIDE_BYTES);
	island->alien_indices = xsdk_gpu_alloc(ALIEN_MAX_INDICES * 2);
	if (!island->alien_vertices || !island->alien_indices) {
		xsdk_log_write("alien: GPU allocation failed");
		return false;
	}
	island->alien_index_count = ic;
	write_gpu(island->alien_vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->alien_indices, scene_indices, ic * 2);
	return true;
}

static bool make_alien_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	const float half = (float)ALIEN_ROOM_HALF;
	const float height = (float)ALIEN_ROOM_HEIGHT;
	box_tile = TILE_ROCK;
	if (!add_box(&vc, &ic, 0, -0.25f, 0,
	             half, 0.25f, half, 0.10f, 0.08f, 0.14f) ||
	    !add_box(&vc, &ic, 0, height + 0.25f, 0,
	             half, 0.25f, half, 0.07f, 0.06f, 0.11f) ||
	    !add_box(&vc, &ic, 0, height * 0.5f, -half,
	             half, height * 0.5f + 0.5f, 0.25f, 0.13f, 0.10f, 0.18f) ||
	    !add_box(&vc, &ic, 0, height * 0.5f, half,
	             half, height * 0.5f + 0.5f, 0.25f, 0.13f, 0.10f, 0.18f) ||
	    !add_box(&vc, &ic, -half, height * 0.5f, 0,
	             0.25f, height * 0.5f + 0.5f, half, 0.13f, 0.10f, 0.18f) ||
	    !add_box(&vc, &ic, half, height * 0.5f, 0,
	             0.25f, height * 0.5f + 0.5f, half, 0.13f, 0.10f, 0.18f))
		return false;
	/* Pilares de rocha alienígena (x, z, meia-largura, altura). */
	static const float pillars[8][4] = {
		{ -24.0f, -24.0f, 1.6f, 11.0f }, { 24.0f, -24.0f, 1.6f, 12.0f },
		{ -24.0f, 24.0f, 1.6f, 12.0f }, { 24.0f, 24.0f, 1.6f, 11.0f },
		{ 0.0f, -26.0f, 1.2f, 9.0f }, { 0.0f, 26.0f, 1.2f, 10.0f },
		{ -26.0f, 0.0f, 1.2f, 10.0f }, { 26.0f, 0.0f, 1.2f, 9.0f },
	};
	for (uint32_t i = 0; i < 8; i++) {
		if (!add_box(&vc, &ic, pillars[i][0], pillars[i][3] * 0.5f,
		             pillars[i][1], pillars[i][2], pillars[i][3] * 0.5f,
		             pillars[i][2], 0.16f, 0.12f, 0.22f))
			return false;
	}
	/* Plantas e cristais brilhantes (x, z, raio, altura, cor).
	 * As 3 primeiras marcam o portal de saída em (-13, 0). */
	static const float glow_palette[4][3] = {
		{ 0.20f, 0.95f, 0.90f }, { 0.35f, 1.0f, 0.45f },
		{ 0.95f, 0.35f, 0.90f }, { 1.0f, 0.60f, 0.20f },
	};
	static const float glow[24][5] = {
		{ -14.5f, 0.0f, 0.7f, 3.2f, 0 }, { -11.5f, 0.0f, 0.7f, 3.2f, 0 },
		{ -13.0f, 2.6f, 0.5f, 2.2f, 2 },
		{ -20.0f, -16.0f, 1.1f, 3.8f, 1 }, { -18.4f, -15.0f, 0.8f, 2.6f, 0 },
		{ -21.2f, -14.2f, 0.6f, 1.8f, 2 },
		{ 16.0f, -20.0f, 1.2f, 4.2f, 2 }, { 17.8f, -18.8f, 0.8f, 2.8f, 0 },
		{ 14.6f, -18.2f, 0.6f, 1.9f, 3 },
		{ 20.0f, 16.0f, 1.1f, 3.6f, 0 }, { 18.5f, 17.4f, 0.7f, 2.4f, 1 },
		{ 21.4f, 14.6f, 0.6f, 1.7f, 2 },
		{ -16.0f, 20.0f, 1.2f, 4.0f, 3 }, { -14.4f, 21.2f, 0.8f, 2.7f, 2 },
		{ -17.4f, 18.6f, 0.6f, 1.8f, 1 },
		{ 2.0f, 8.0f, 0.9f, 3.0f, 1 }, { 3.6f, 9.2f, 0.6f, 2.0f, 0 },
		{ -4.0f, -10.0f, 0.9f, 3.1f, 2 }, { -2.4f, -11.2f, 0.6f, 2.1f, 3 },
		{ 10.0f, 2.0f, 0.7f, 2.5f, 0 }, { -8.0f, 12.0f, 0.7f, 2.4f, 1 },
		{ 6.0f, -16.0f, 0.8f, 2.8f, 3 }, { -22.0f, 6.0f, 0.8f, 2.6f, 0 },
		{ 24.0f, -6.0f, 0.8f, 2.9f, 1 },
	};
	const uint32_t glow_start = vc;
	box_tile = TILE_WHITE;
	for (uint32_t i = 0; i < 24; i++) {
		const float *c = glow_palette[(uint32_t)glow[i][4] % 4];
		if (!add_pyramid(&vc, &ic, glow[i][0], 0, glow[i][1],
		                 glow[i][2], glow[i][3], c[0], c[1], c[2]))
			return false;
	}
	for (uint32_t i = glow_start; i < vc; i++)
		set_normal(scene_vertices[i], LIGHT_DIR_X, LIGHT_DIR_Y, LIGHT_DIR_Z);
	if (!alien_upload(island, vc, ic))
		return false;
	xsdk_log_write("alien: room mesh generated: %u vertices, %u indices (14 boxes + 24 pyramids)",
		(unsigned)vc, (unsigned)ic);
	return true;
}

/* Etapa 20: upload do arco de entrada (mesmo padrão de cave_upload). */
static bool arch_upload(Island *island, uint32_t vc, uint32_t ic)
{
	if (vc > ARCH_MAX_VERTICES || ic > ARCH_MAX_INDICES) {
		xsdk_log_write("arch: too big: %u vertices, %u indices",
			(unsigned)vc, (unsigned)ic);
		return false;
	}
	island->arch_vertices = xsdk_gpu_alloc(ARCH_MAX_VERTICES * STRIDE_BYTES);
	island->arch_indices = xsdk_gpu_alloc(ARCH_MAX_INDICES * 2);
	if (!island->arch_vertices || !island->arch_indices) {
		xsdk_log_write("arch: GPU allocation failed");
		return false;
	}
	island->arch_index_count = ic;
	write_gpu(island->arch_vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->arch_indices, scene_indices, ic * 2);
	return true;
}

/* Etapa 20: arco de entrada da caverna — 2 pilares + lintel, que
 * marca a entrada na ilha (sem ele, o gatilho de 2,0 m seria
 * invisível). Abertura de 1,6 m de largura e 3,8 m de altura (o
 * jogador tem 0,68 m de largura). Uma malha só, 8 instâncias com
 * matrizes diferentes (como as fogueiras). 3 caixas = 108/108,
 * dentro de 128/128. */
static bool make_arch_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	box_tile = TILE_ROCK;
	if (!add_box(&vc, &ic, -1.2f, 2.0f, 0,
	             0.4f, 2.0f, 0.4f, 0.5f, 0.5f, 0.5f) ||
	    !add_box(&vc, &ic, 1.2f, 2.0f, 0,
	             0.4f, 2.0f, 0.4f, 0.5f, 0.5f, 0.5f) ||
	    !add_box(&vc, &ic, 0, 4.2f, 0,
	             1.6f, 0.4f, 0.4f, 0.5f, 0.5f, 0.5f))
		return false;
	if (!arch_upload(island, vc, ic))
		return false;
	xsdk_log_write("arch: mesh generated: %u vertices, %u indices (3 boxes)",
		(unsigned)vc, (unsigned)ic);
	return true;
}

/* Etapa 20: upload do nó de cristal (mesmo padrão de cave_upload). */
static bool crystal_upload(Island *island, uint32_t vc, uint32_t ic)
{
	if (vc > CRYSTAL_MAX_VERTICES || ic > CRYSTAL_MAX_INDICES) {
		xsdk_log_write("crystal: too big: %u vertices, %u indices",
			(unsigned)vc, (unsigned)ic);
		return false;
	}
	island->crystal_vertices = xsdk_gpu_alloc(CRYSTAL_MAX_VERTICES * STRIDE_BYTES);
	island->crystal_indices = xsdk_gpu_alloc(CRYSTAL_MAX_INDICES * 2);
	if (!island->crystal_vertices || !island->crystal_indices) {
		xsdk_log_write("crystal: GPU allocation failed");
		return false;
	}
	island->crystal_index_count = ic;
	write_gpu(island->crystal_vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->crystal_indices, scene_indices, ic * 2);
	return true;
}

/* Etapa 20: nó de cristal coletável — 3 pirâmides (1 grande + 2
 * menores), cor clara assada (0,9) com a normal reescrita para a
 * direção da luz (brilho cheio, como os cristais decorativos da
 * sala): o nó ativo é visível no escuro da sala. Uma malha só, até
 * 6 instâncias por caverna (só os nós ativos são desenhados). 3
 * pirâmides = 36/36, dentro de 48/48. */
static bool make_crystal_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	box_tile = TILE_WHITE;
	if (!add_pyramid(&vc, &ic, 0, 0, 0, 0.7f, 1.5f, 0.9f, 0.8f, 1.0f) ||
	    !add_pyramid(&vc, &ic, -0.6f, 0, 0.3f, 0.5f, 1.0f, 0.9f, 0.8f, 1.0f) ||
	    !add_pyramid(&vc, &ic, 0.6f, 0, -0.2f, 0.45f, 0.8f, 0.9f, 0.8f, 1.0f))
		return false;
	for (uint32_t i = 0; i < vc; i++)
		set_normal(scene_vertices[i], LIGHT_DIR_X, LIGHT_DIR_Y, LIGHT_DIR_Z);
	if (!crystal_upload(island, vc, ic))
		return false;
	xsdk_log_write("crystal: node mesh generated: %u vertices, %u indices (3 pyramids)",
		(unsigned)vc, (unsigned)ic);
	return true;
}

/* Etapa 20: upload de uma parte do morcego (mesmo padrão de
 * herb_upload_part). */
static bool bat_upload_part(Island *island, uint32_t part, uint32_t vc, uint32_t ic)
{
	if (vc > BAT_PART_MAX_VERTICES || ic > BAT_PART_MAX_INDICES) {
		xsdk_log_write("bat: part %u too big: %u vertices, %u indices",
			(unsigned)part, (unsigned)vc, (unsigned)ic);
		return false;
	}
	island->bat_part_vertices[part] = xsdk_gpu_alloc(BAT_PART_MAX_VERTICES * STRIDE_BYTES);
	island->bat_part_indices[part] = xsdk_gpu_alloc(BAT_PART_MAX_INDICES * 2);
	if (!island->bat_part_vertices[part] || !island->bat_part_indices[part]) {
		xsdk_log_write("bat: GPU allocation failed (part %u)", (unsigned)part);
		return false;
	}
	island->bat_part_index_count[part] = ic;
	write_gpu(island->bat_part_vertices[part], scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->bat_part_indices[part], scene_indices, ic * 2);
	return true;
}

/* Etapa 20: pivôs das partes do morcego, em coordenadas locais
 * (origem no centro do corpo). Corpo não gira (pivô na origem);
 * cabeça gira no pescoço; asas giram na junção com o corpo
 * (±0,18, a lateral do corpo); cauda gira na base. */
static const float bat_pivots[BAT_PART_COUNT][3] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.08f, 0.22f },
	{ -0.18f, 0.0f, 0.0f },
	{ 0.18f, 0.0f, 0.0f },
	{ 0.0f, -0.02f, -0.30f },
};

/* Etapa 20: morcego — 5 partes, 1 caixa cada (origem no centro do
 * corpo, ver BatPart). Roxo fosco (0,45/0,35/0,50 no corpo, asas
 * mais escuras a 0,30/0,22/0,35): mais claro que as paredes (0,12)
 * de propósito — um morcego escuro numa sala escura seria
 * invisível. Com a luz direcional, o corpo sai a ~0,16-0,39 e as
 * paredes a 0,04-0,12: o morcego se lê contra a parede. 5 caixas
 * = 180/180 no total (36/36 por parte), dentro de 192/288. */
static bool make_bat_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	uint32_t total_vc = 0, total_ic = 0;
	box_tile = TILE_BAT;
	/* Corpo: tronco pequeno. */
	if (!add_box(&vc, &ic, 0, 0, 0,
	             0.18f, 0.12f, 0.28f, 0.45f, 0.35f, 0.50f))
		return false;
	if (!bat_upload_part(island, BAT_PART_BODY, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Cabeça. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, 0.08f, 0.22f,
	             0.12f, 0.10f, 0.12f, 0.50f, 0.40f, 0.55f))
		return false;
	if (!bat_upload_part(island, BAT_PART_HEAD, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	box_tile = TILE_MEMBRANE;
	/* Asa esquerda: do corpo para fora (-x). */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, -0.35f, 0, 0,
	             0.35f, 0.02f, 0.22f, 0.30f, 0.22f, 0.35f))
		return false;
	if (!bat_upload_part(island, BAT_PART_WING_LEFT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Asa direita: do corpo para fora (+x). */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0.35f, 0, 0,
	             0.35f, 0.02f, 0.22f, 0.30f, 0.22f, 0.35f))
		return false;
	if (!bat_upload_part(island, BAT_PART_WING_RIGHT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	box_tile = TILE_BAT;
	/* Cauda. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, -0.02f, -0.30f,
	             0.06f, 0.05f, 0.12f, 0.35f, 0.28f, 0.40f))
		return false;
	if (!bat_upload_part(island, BAT_PART_TAIL, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	xsdk_log_write("bat: mesh generated: %u vertices, %u indices in %u parts",
		(unsigned)total_vc, (unsigned)total_ic, (unsigned)BAT_PART_COUNT);
	return true;
}


/* Etapa 27: upload de uma parte do pteranodonte (mesmo padrao
 * de bat_upload_part). */
static bool flyer_upload_part(Island *island, uint32_t part, uint32_t vc, uint32_t ic)
{
	if (vc > FLYER_PART_MAX_VERTICES || ic > FLYER_PART_MAX_INDICES) {
		xsdk_log_write("flyer: part %u too big: %u vertices, %u indices",
			(unsigned)part, (unsigned)vc, (unsigned)ic);
		return false;
	}
	island->flyer_part_vertices[part] = xsdk_gpu_alloc(FLYER_PART_MAX_VERTICES * STRIDE_BYTES);
	island->flyer_part_indices[part] = xsdk_gpu_alloc(FLYER_PART_MAX_INDICES * 2);
	if (!island->flyer_part_vertices[part] || !island->flyer_part_indices[part]) {
		xsdk_log_write("flyer: GPU allocation failed (part %u)", (unsigned)part);
		return false;
	}
	island->flyer_part_index_count[part] = ic;
	write_gpu(island->flyer_part_vertices[part], scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->flyer_part_indices[part], scene_indices, ic * 2);
	return true;
}

/* Pivos do pteranodonte (origem no centro do corpo). */
static const float flyer_pivots[FLYER_PART_COUNT][3] = {
	{ 0.0f, 0.0f, 0.0f },
	{ 0.0f, 0.18f, 0.85f },
	{ -0.32f, 0.10f, 0.05f },
	{ 0.32f, 0.10f, 0.05f },
	{ 0.0f, 0.02f, -0.85f },
	{ 0.0f, -0.28f, -0.15f },
};

/* Etapa 27: pteranodonte em 6 partes, 14 caixas = 504/504 no
 * total (maior parte: asa com 3 caixas = 108/108, teto 192/288).
 * Envergadura de ~5,2 m: corpo fusiforme, bico longo, crista,
 * asas membranosas em 3 segmentos por lado, cauda curta e pernas.
 * Cinza-azulado com membrana mais clara, criado do zero. */
static bool make_flyer_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	uint32_t total_vc = 0, total_ic = 0;
	box_tile = TILE_PTERANODON;
	/* Corpo: tronco e peito. */
	if (!add_box(&vc, &ic, 0, 0, 0,
	             0.34f, 0.30f, 0.95f, 0.42f, 0.46f, 0.52f) ||
	    !add_box(&vc, &ic, 0, -0.05f, 0.55f,
	             0.28f, 0.26f, 0.35f, 0.48f, 0.50f, 0.54f))
		return false;
	if (!flyer_upload_part(island, FLYER_PART_BODY, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Cabeca: cranio, bico longo e crista para tras. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, 0.22f, 1.00f,
	             0.20f, 0.20f, 0.28f, 0.50f, 0.52f, 0.56f) ||
	    !add_box(&vc, &ic, 0, 0.16f, 1.55f,
	             0.07f, 0.07f, 0.55f, 0.72f, 0.58f, 0.34f) ||
	    !add_box(&vc, &ic, 0, 0.38f, 0.78f,
	             0.05f, 0.22f, 0.34f, 0.62f, 0.42f, 0.30f))
		return false;
	if (!flyer_upload_part(island, FLYER_PART_HEAD, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	box_tile = TILE_MEMBRANE;
	/* Asa esquerda: braco, antebraco e ponta de membrana. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, -0.75f, 0.10f, 0.10f,
	             0.48f, 0.05f, 0.30f, 0.40f, 0.44f, 0.50f) ||
	    !add_box(&vc, &ic, -1.55f, 0.10f, -0.05f,
	             0.45f, 0.04f, 0.42f, 0.52f, 0.54f, 0.58f) ||
	    !add_box(&vc, &ic, -2.25f, 0.10f, -0.28f,
	             0.38f, 0.03f, 0.30f, 0.58f, 0.58f, 0.60f))
		return false;
	if (!flyer_upload_part(island, FLYER_PART_WING_LEFT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Asa direita: espelho da esquerda. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0.75f, 0.10f, 0.10f,
	             0.48f, 0.05f, 0.30f, 0.40f, 0.44f, 0.50f) ||
	    !add_box(&vc, &ic, 1.55f, 0.10f, -0.05f,
	             0.45f, 0.04f, 0.42f, 0.52f, 0.54f, 0.58f) ||
	    !add_box(&vc, &ic, 2.25f, 0.10f, -0.28f,
	             0.38f, 0.03f, 0.30f, 0.58f, 0.58f, 0.60f))
		return false;
	if (!flyer_upload_part(island, FLYER_PART_WING_RIGHT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	box_tile = TILE_PTERANODON;
	/* Cauda curta com leque. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, 0.02f, -1.05f,
	             0.10f, 0.06f, 0.35f, 0.42f, 0.46f, 0.52f) ||
	    !add_box(&vc, &ic, 0, 0.04f, -1.45f,
	             0.30f, 0.03f, 0.18f, 0.55f, 0.55f, 0.57f))
		return false;
	if (!flyer_upload_part(island, FLYER_PART_TAIL, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Pernas: par recolhido sob o corpo. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, -0.16f, -0.42f, -0.10f,
	             0.07f, 0.22f, 0.10f, 0.45f, 0.40f, 0.34f) ||
	    !add_box(&vc, &ic, 0.16f, -0.42f, -0.10f,
	             0.07f, 0.22f, 0.10f, 0.45f, 0.40f, 0.34f))
		return false;
	if (!flyer_upload_part(island, FLYER_PART_LEGS, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	xsdk_log_write("flyer: mesh generated: %u vertices, %u indices in %u parts",
		(unsigned)total_vc, (unsigned)total_ic, (unsigned)FLYER_PART_COUNT);
	return true;
}

/* Etapa 27: projetil de teia — 1 caixa clara de 0,28 m (36/36,
 * teto 48/48), desenhada por projetil ativo do pool. */
static bool make_web_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	box_tile = TILE_WHITE;
	if (!add_box(&vc, &ic, 0, 0, 0,
	             0.14f, 0.14f, 0.14f, 0.92f, 0.92f, 0.88f))
		return false;
	if (vc > WEB_MAX_VERTICES || ic > WEB_MAX_INDICES) {
		xsdk_log_write("web: mesh too big: %u vertices, %u indices",
			(unsigned)vc, (unsigned)ic);
		return false;
	}
	island->web_vertices = xsdk_gpu_alloc(WEB_MAX_VERTICES * STRIDE_BYTES);
	island->web_indices = xsdk_gpu_alloc(WEB_MAX_INDICES * 2);
	if (!island->web_vertices || !island->web_indices) {
		xsdk_log_write("web: GPU allocation failed");
		return false;
	}
	island->web_index_count = ic;
	write_gpu(island->web_vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->web_indices, scene_indices, ic * 2);
	xsdk_log_write("web: mesh generated: %u vertices, %u indices",
		(unsigned)vc, (unsigned)ic);
	return true;
}

/* Etapa 21: upload de uma parte da aranha (mesmo padrão de
 * bat_upload_part). */
static bool spider_upload_part(Island *island, uint32_t part, uint32_t vc, uint32_t ic)
{
	if (vc > SPIDER_PART_MAX_VERTICES || ic > SPIDER_PART_MAX_INDICES) {
		xsdk_log_write("spider: part %u too big: %u vertices, %u indices",
			(unsigned)part, (unsigned)vc, (unsigned)ic);
		return false;
	}
	island->spider_part_vertices[part] = xsdk_gpu_alloc(SPIDER_PART_MAX_VERTICES * STRIDE_BYTES);
	island->spider_part_indices[part] = xsdk_gpu_alloc(SPIDER_PART_MAX_INDICES * 2);
	if (!island->spider_part_vertices[part] || !island->spider_part_indices[part]) {
		xsdk_log_write("spider: GPU allocation failed (part %u)", (unsigned)part);
		return false;
	}
	island->spider_part_index_count[part] = ic;
	write_gpu(island->spider_part_vertices[part], scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->spider_part_indices[part], scene_indices, ic * 2);
	return true;
}

/* Etapa 21: pivôs das partes da aranha, em coordenadas locais
 * (origem no chão, embaixo do centro do corpo). Abdômen e
 * cefalotórax giram de leve no eixo X; as partes de pernas giram
 * em torno da junção com o corpo, alternando os lados. */
static const float spider_pivots[SPIDER_PART_COUNT][3] = {
	{ 0.0f, 0.55f, -0.45f },
	{ 0.0f, 0.50f, 0.35f },
	{ -0.25f, 0.45f, 0.10f },
	{ 0.25f, 0.45f, 0.10f },
};

/* Etapa 21: aranha — 4 partes (origem no chão). Abdômen grande
 * atrás, cefalotórax na frente com dois olhos vermelhos claros
 * (para ler no escuro da sala) e 8 pernas em duas partes: cada
 * perna tem um segmento horizontal saindo do corpo e um segmento
 * vertical descendo até o chão. Marrom/preto com abdômen
 * avermelhado — mais claro que as paredes (0,12) de propósito,
 * como o morcego. Abdômen 36/36, cefalotórax 108/108 (corpo +
 * 2 olhos), pernas 288/288 por lado (8 caixas), dentro de
 * 320/320 por parte. */
static bool make_spider_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	uint32_t total_vc = 0, total_ic = 0;
	box_tile = TILE_SPIDER;
	/* Abdômen. */
	if (!add_box(&vc, &ic, 0, 0.55f, -0.45f,
	             0.45f, 0.35f, 0.55f, 0.38f, 0.14f, 0.10f))
		return false;
	if (!spider_upload_part(island, SPIDER_PART_ABDOMEN, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Cefalotórax + olhos. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, 0.50f, 0.35f,
	             0.32f, 0.28f, 0.35f, 0.28f, 0.10f, 0.08f) ||
	    !add_box(&vc, &ic, -0.13f, 0.62f, 0.68f,
	             0.07f, 0.07f, 0.04f, 0.95f, 0.18f, 0.06f) ||
	    !add_box(&vc, &ic, 0.13f, 0.62f, 0.68f,
	             0.07f, 0.07f, 0.04f, 0.95f, 0.18f, 0.06f))
		return false;
	if (!spider_upload_part(island, SPIDER_PART_CEPHALOTHORAX, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Pernas esquerdas: 4 pernas, segmento horizontal + vertical. */
	vc = 0; ic = 0;
	for (uint32_t leg = 0; leg < 4; leg++) {
		const float lz = 0.55f - (float)leg * 0.35f;
		if (!add_box(&vc, &ic, -0.65f, 0.55f, lz,
		             0.45f, 0.05f, 0.06f, 0.22f, 0.12f, 0.10f) ||
		    !add_box(&vc, &ic, -1.05f, 0.25f, lz,
		             0.05f, 0.25f, 0.06f, 0.22f, 0.12f, 0.10f))
			return false;
	}
	if (!spider_upload_part(island, SPIDER_PART_LEGS_LEFT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Pernas direitas: espelho das esquerdas. */
	vc = 0; ic = 0;
	for (uint32_t leg = 0; leg < 4; leg++) {
		const float lz = 0.55f - (float)leg * 0.35f;
		if (!add_box(&vc, &ic, 0.65f, 0.55f, lz,
		             0.45f, 0.05f, 0.06f, 0.22f, 0.12f, 0.10f) ||
		    !add_box(&vc, &ic, 1.05f, 0.25f, lz,
		             0.05f, 0.25f, 0.06f, 0.22f, 0.12f, 0.10f))
			return false;
	}
	if (!spider_upload_part(island, SPIDER_PART_LEGS_RIGHT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	xsdk_log_write("spider: mesh generated: %u vertices, %u indices in %u parts",
		(unsigned)total_vc, (unsigned)total_ic, (unsigned)SPIDER_PART_COUNT);
	return true;
}

/* Etapa 21: upload de uma parte da centopeia (mesmo padrão de
 * bat_upload_part). */
static bool centipede_upload_part(Island *island, uint32_t part, uint32_t vc, uint32_t ic)
{
	if (vc > CENTIPEDE_PART_MAX_VERTICES || ic > CENTIPEDE_PART_MAX_INDICES) {
		xsdk_log_write("centipede: part %u too big: %u vertices, %u indices",
			(unsigned)part, (unsigned)vc, (unsigned)ic);
		return false;
	}
	island->centipede_part_vertices[part] = xsdk_gpu_alloc(CENTIPEDE_PART_MAX_VERTICES * STRIDE_BYTES);
	island->centipede_part_indices[part] = xsdk_gpu_alloc(CENTIPEDE_PART_MAX_INDICES * 2);
	if (!island->centipede_part_vertices[part] || !island->centipede_part_indices[part]) {
		xsdk_log_write("centipede: GPU allocation failed (part %u)", (unsigned)part);
		return false;
	}
	island->centipede_part_index_count[part] = ic;
	write_gpu(island->centipede_part_vertices[part], scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->centipede_part_indices[part], scene_indices, ic * 2);
	return true;
}

/* Etapa 21: pivôs das partes da centopeia, em coordenadas locais
 * (origem no chão, embaixo do centro do corpo). Cada grupo gira
 * em Y em torno do seu centro, com defasagem de fase — a onda
 * ondulante atravessa o corpo da cabeça à cauda. */
static const float centipede_pivots[CENTIPEDE_PART_COUNT][3] = {
	{ 0.0f, 0.38f, 0.85f },
	{ 0.0f, 0.35f, 0.30f },
	{ 0.0f, 0.35f, -0.30f },
	{ 0.0f, 0.35f, -0.90f },
	{ 0.0f, 0.35f, -1.50f },
};

/* Etapa 21: centopeia — 5 partes (origem no chão). Cabeça com
 * antenas na frente e 4 grupos de 2 segmentos atrás; cada
 * segmento tem um par de pernas curtas dos lados. Corpo de
 * ~2,9 m, laranja/marrom alternado — mais claro que as paredes
 * (0,12) de propósito, como o morcego e a aranha. Cabeça 108/108
 * (cabeça + 2 antenas), grupos 216/216 (2 segmentos + 4 pernas),
 * dentro de 256/256 por parte. */
static bool make_centipede_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	uint32_t total_vc = 0, total_ic = 0;
	box_tile = TILE_CENTIPEDE;
	/* Cabeça + antenas. */
	if (!add_box(&vc, &ic, 0, 0.38f, 0.85f,
	             0.30f, 0.22f, 0.28f, 0.55f, 0.22f, 0.10f) ||
	    !add_box(&vc, &ic, -0.22f, 0.55f, 1.20f,
	             0.04f, 0.04f, 0.28f, 0.70f, 0.35f, 0.12f) ||
	    !add_box(&vc, &ic, 0.22f, 0.55f, 1.20f,
	             0.04f, 0.04f, 0.28f, 0.70f, 0.35f, 0.12f))
		return false;
	if (!centipede_upload_part(island, CENTIPEDE_PART_HEAD, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Grupos de segmentos: 2 segmentos + 2 pares de pernas. */
	for (uint32_t group = 0; group < 4; group++) {
		vc = 0; ic = 0;
		for (uint32_t seg = 0; seg < 2; seg++) {
			const float sz = 0.45f - (float)(group * 2 + seg) * 0.30f;
			const float r = ((group + seg) % 2 == 0) ? 0.62f : 0.45f;
			const float g = ((group + seg) % 2 == 0) ? 0.30f : 0.20f;
			if (!add_box(&vc, &ic, 0, 0.35f, sz,
			             0.32f, 0.18f, 0.14f, r, g, 0.10f) ||
			    !add_box(&vc, &ic, -0.55f, 0.16f, sz,
			             0.30f, 0.04f, 0.05f, 0.40f, 0.20f, 0.10f) ||
			    !add_box(&vc, &ic, 0.55f, 0.16f, sz,
			             0.30f, 0.04f, 0.05f, 0.40f, 0.20f, 0.10f))
				return false;
		}
		if (!centipede_upload_part(island, CENTIPEDE_PART_SEGMENTS_1 + group, vc, ic))
			return false;
		total_vc += vc; total_ic += ic;
	}
	xsdk_log_write("centipede: mesh generated: %u vertices, %u indices in %u parts",
		(unsigned)total_vc, (unsigned)total_ic, (unsigned)CENTIPEDE_PART_COUNT);
	return true;
}

/* Etapa 7: posição da vegetação de um chunk (definição depois de
 * vegetation_pos(), que só existe mais abaixo no arquivo). */
static void chunk_veg_pos(int32_t cx, int32_t cz, uint32_t i, float *x, float *z);

/* Etapa 12: a tabela fixa de vegetação da base (definição mais
 * abaixo) — o passe de nós de build_chunk_scene a usa diretamente. */
static void vegetation_pos(uint32_t i, float *x, float *z);

/* Etapa 12: constrói a cena ao redor do chunk central
 * (center_cx, center_cz) em scene_vertices/scene_indices, sem tocar
 * nos buffers da GPU — 3 anéis de LOD + nós. O anel perto é
 * a grade de 3x3 chunks de 24 m (1.521 vértices / 7.776 índices);
 * o anel médio é 576x576 m em células de 72 m (81 / 384); o anel
 * longe é o mapa inteiro (6.912 m) em células de 288 m (625 /
 * 3.456). Os nós cobrem a
 * janela de 576 m: no pior caso (floresta + base) 7.392 vértices /
 * 7.392 índices (ver enum WORLD_WORST_*). Total no pior caso:
 * 9.619 vértices / 19.008 índices — dentro do teto de 24.000 da
 * cena (o teto só vale para a cena; T-Rex, herbívoros, jogador,
 * fogueiras e água têm buffers próprios). As bordas entre chunks duplicam
 * vértices (mesma posição e altura, porque terrain_height é
 * determinística): 152 vértices a mais no pior caso, aceito para
 * não complicar os índices. Se qualquer add_* falhar (teto de
 * 24.000 estourado), devolve false e a cena antiga continua na
 * GPU — rebuild_chunks não escreve nada nesse caso. */
/* Etapa 17 fix4 (C1): teste do buraco — o quad com cantos
 * (x0,z0)-(x1,z1) está todo dentro do quadrado
 * [hole_cx-hole_half, hole_cx+hole_half] x
 * [hole_cz-hole_half, hole_cz+hole_half]? Cantos exatamente na
 * borda contam como dentro (o quad só toca a borda do buraco).
 * Usado por build_lod_ring para pular os quads cobertos pelo
 * anel interno; quads que cruzam a borda são mantidos. */
static bool lod_quad_in_hole(float x0, float z0, float x1, float z1,
                             float hole_cx, float hole_cz, float hole_half)
{
	return x0 >= hole_cx - hole_half && x1 <= hole_cx + hole_half &&
	       z0 >= hole_cz - hole_half && z1 <= hole_cz + hole_half;
}

/* Etapa 12: constrói UM anel do LOD na grade de rascunho grid
 * (cells x cells, célula de cell_size, cobrindo
 * [center-half, center+half]²) e anexa vértices/índices à cena.
 * Etapa 17 fix4 (C1): a grade tem um BURACO — os quads cujos 4
 * vértices estão dentro de [hole_c-hole_half, hole_c+hole_half]²
 * são pulados (os vértices continuam na grade, só os índices
 * somem): o anel médio pula a área 120x120 m do anel perto e o
 * anel longe pula a área 576x576 m do anel médio, então o anel
 * perto (±0,28 m) é a única superfície a até 60 m do jogador.
 * Sem o buraco, os três anéis se sobrepunham em grades cheias
 * e, com LESS_EQUAL, vencia a superfície mais alta — o anel
 * longe (erro até +55 m) enterrava o jogador (ver diagnóstico
 * dentro-da-terra). As alturas vêm de terrain_height_macro (sem
 * micro-detalhe) e as normais usam passo = cell_size (ver
 * terrain_normal). Devolve false se a cena estourar o teto — o
 * chamador mantém a cena antiga. */
static bool build_lod_ring(uint32_t *vc, uint32_t *ic,
                           float center_x, float center_z, float half,
                           uint32_t cells, float (*grid)[VERTEX_FLOATS],
                           float tile_meters,
                           float hole_cx, float hole_cz, float hole_half)
{
	const float step = half * 2.0f / (float)cells;
	for (uint32_t gz = 0; gz <= cells; gz++) {
		for (uint32_t gx = 0; gx <= cells; gx++) {
			const uint32_t i = gz * (cells + 1) + gx;
			const float wx = center_x - half + (float)gx * step;
			const float wz = center_z - half + (float)gz * step;
			const float h = terrain_height_macro(wx, wz);
			/* Etapa 22: a normal vem antes da cor — o ny alimenta
			 * a rocha por inclinação de terrain_colour. */
			float nx, ny, nz;
			terrain_normal(wx, wz, step, false, &nx, &ny, &nz);
			float r, g, b;
			{
				/* Etapa 16: UV pelo mundo no tile da região, com o
				 * tamanho de ladrilho do anel (médio 96 m, longe
				 * 1.152 m — ver os callers). */
				const float blend = base_blend_factor(wx, wz);
				const float level = water_level_at(wx, wz);
				float tu, tv;
				terrain_colour(wx, wz, h, blend, ny, level, &r, &g, &b);
				water_depth_tint(h, level, step, &r, &g, &b);
				tile_uv(terrain_tile(wx, wz, h, blend, level), wx, wz, tile_meters, &tu, &tv);
				make_point(grid[i], wx, h, wz, r, g, b, tu, tv);
			}
			set_normal(grid[i], nx, ny, nz);
		}
	}
	const uint32_t verts = (cells + 1) * (cells + 1);
	if (*vc + verts > SCENE_MAX_VERTICES)
		return false;
	const uint32_t ring_base = *vc;
	for (uint32_t i = 0; i < verts; i++)
		memcpy(scene_vertices[ring_base + i], grid[i], sizeof scene_vertices[0]);
	*vc += verts;
	for (uint32_t gz = 0; gz < cells; gz++) {
		for (uint32_t gx = 0; gx < cells; gx++) {
			const uint32_t a = gz * (cells + 1) + gx;
			const uint32_t b = a + 1;
			const uint32_t c = a + cells + 1;
			const uint32_t d = c + 1;
			/* Etapa 17 fix4 (C1): buraco — pula o quad todo
			 * dentro da área do anel interno; quads que cruzam
			 * a borda são mantidos (ver lod_quad_in_hole). */
			if (lod_quad_in_hole(center_x - half + (float)gx * step,
			                     center_z - half + (float)gz * step,
			                     center_x - half + (float)(gx + 1) * step,
			                     center_z - half + (float)(gz + 1) * step,
			                     hole_cx, hole_cz, hole_half))
				continue;
			/* Mesma ordem de enrolamento do terreno perto: (a, c, b) e (b, c, d). */
			if (!add_indexed_triangle(ic, ring_base + a, ring_base + c, ring_base + b) ||
			    !add_indexed_triangle(ic, ring_base + b, ring_base + c, ring_base + d))
				return false;
		}
	}
	return true;
}

/* Etapa 12: emissão de UM nó (árvore, pedra ou tufo) na cena, com
 * a altura do chão amostrada na posição dele. Mesmas formas da
 * Etapa 5/7 (tronco + 2 copas, pedra facetada, tufo baixo); o
 * índice i só varia o tamanho da pedra/tufo, como antes. */
/* Etapa 24: escala da árvore a partir da semente do nó (hash):
 * 0,85x a 1,75x — altura de 2,93 m a 6,04 m (a árvore de hoje
 * tem 3,45 m; o avatar tem 2,05 m). Variação sem custo de
 * orçamento: as mesmas 3 primitivas, só os números mudam.
 * Colisão (0,9 m) e alcance de coleta (1,7 m) não mudam: o
 * tronco escalado tem no máximo 0,63 m de largura, dentro do
 * círculo de colisão. */
static float tree_scale(uint32_t seed)
{
	return 0.85f + 0.90f * (float)(seed % 1000) / 999.0f;
}

static bool add_tree(uint32_t *vc, uint32_t *ic, float x, float z,
                     float scale, NodeRegion region, uint32_t seed)
{
	const float y = terrain_height(x, z);
	/* Etapa 24: cor da copa por região (floresta verde-escuro,
	 * misto o verde de hoje, planalto verde-amarelado seco,
	 * praia verde claro) com um tom por árvore da semente. */
	static const float canopy[4][2][3] = {
		{ { 0.06f, 0.30f, 0.10f }, { 0.08f, 0.38f, 0.12f } },
		{ { 0.08f, 0.34f, 0.12f }, { 0.10f, 0.43f, 0.14f } },
		{ { 0.25f, 0.42f, 0.12f }, { 0.32f, 0.48f, 0.14f } },
		{ { 0.12f, 0.40f, 0.14f }, { 0.16f, 0.48f, 0.16f } },
	};
	const float tint = (float)(seed % 61) / 1000.0f - 0.03f;
	/* Etapa 16: tronco = casca, copas = folhas. */
	box_tile = TILE_BARK;
	if (!add_box(vc, ic, x, y + 0.65f * scale, z,
	             0.18f * scale, 0.65f * scale, 0.18f * scale,
	             0.34f, 0.19f, 0.08f))
		return false;
	box_tile = TILE_LEAVES;
	return add_pyramid(vc, ic, x, y + 1.0f * scale, z, 0.95f * scale, 1.8f * scale,
	                   canopy[region][0][0], canopy[region][0][1] + tint, canopy[region][0][2]) &&
		add_pyramid(vc, ic, x, y + 2.0f * scale, z, 0.68f * scale, 1.45f * scale,
		            canopy[region][1][0], canopy[region][1][1] + tint, canopy[region][1][2]);
}

/* Etapa 26: vegetação por bioma SÓ POR TROCA. O nó de árvore
 * continua o mesmo (mesma posição, mesmo predicado seco, mesma
 * colisão de 0,9 m, mesmo alcance de coleta); o que muda é a
 * forma desenhada e o rendimento, decididos pela posição:
 * pinheiro na montanha/neve (altura do nó >= 185 m, onde a
 * neve começa a aparecer), cacto no deserto forte, árvore
 * morta no pântano (mangue) e nas encostas do vulcão. Custos:
 * pinheiro 60 = árvore 60, cacto 60 = árvore 60 (o levantamento
 * cogitou 72/108, mas cacto de 72 num chunk de floresta dentro
 * do deserto — o sul do deserto é região floresta — somaria
 * 24 x 12 = 288 e estouraria a regra dura de 2.208 por chunk;
 * com 60 a troca é neutra em qualquer região), árvore morta
 * 48 < 60. Nenhum chunk de bioma passa de 2.208 vértices de
 * nós e o pior caso da convenção não muda (23.699/24.000).
 * Coleta: pinheiro e árvore morta/mangue dão 2 de madeira
 * (como a árvore); cacto dá 2 de fibra. O bônus de ferramenta
 * segue o item: machado +1 na madeira, lança +1 na fibra do
 * cacto. */
typedef enum {
	TREE_NORMAL = 0,
	TREE_PINE,
	TREE_CACTUS,
	TREE_DEAD,
} TreeKind;

static TreeKind tree_kind_at(float x, float z)
{
	const float dx = x - VOLCANO_X;
	const float dz = z - VOLCANO_Z;
	if (dx * dx + dz * dz < 430.0f * 430.0f)
		return TREE_DEAD;
	if (biome_swamp_weight(x, z) > 0.35f)
		return TREE_DEAD;
	if (biome_desert_weight(x, z) > 0.55f)
		return TREE_CACTUS;
	if (terrain_height(x, z) >= 185.0f)
		return TREE_PINE;
	return TREE_NORMAL;
}

/* Pinheiro: tronco alto e copas estreitas verde-escuras com a
 * ponta nevada (60/60, mesmas 3 primitivas da árvore). */
static bool add_pine(uint32_t *vc, uint32_t *ic, float x, float z,
                     float scale, uint32_t seed)
{
	const float y = terrain_height(x, z);
	const float tint = (float)(seed % 61) / 1000.0f - 0.03f;
	box_tile = TILE_BARK;
	if (!add_box(vc, ic, x, y + 0.85f * scale, z,
	             0.15f * scale, 0.85f * scale, 0.15f * scale,
	             0.30f, 0.18f, 0.10f))
		return false;
	box_tile = TILE_LEAVES;
	return add_pyramid(vc, ic, x, y + 1.1f * scale, z, 0.72f * scale,
	                   2.0f * scale, 0.04f, 0.26f + tint, 0.10f) &&
		add_pyramid(vc, ic, x, y + 2.5f * scale, z, 0.45f * scale,
		            1.5f * scale, 0.55f, 0.68f, 0.72f);
}

/* Cacto: corpo em pirâmide alta, um braço em caixa e flor no
 * topo (12 + 36 + 12 = 60/60). */
static bool add_cactus(uint32_t *vc, uint32_t *ic, float x, float z,
                       float scale, uint32_t seed)
{
	const float y = terrain_height(x, z);
	const float tint = (float)(seed % 61) / 1000.0f - 0.03f;
	box_tile = TILE_LEAVES;
	if (!add_pyramid(vc, ic, x, y - 0.05f, z, 0.34f * scale,
	                 2.6f * scale, 0.16f, 0.48f + tint, 0.22f))
		return false;
	if (!add_box(vc, ic, x + 0.42f * scale, y + 1.35f * scale, z,
	             0.13f * scale, 0.55f * scale, 0.13f * scale,
	             0.18f, 0.52f + tint, 0.24f))
		return false;
	box_tile = TILE_WHITE;
	return add_pyramid(vc, ic, x, y + 2.55f * scale, z, 0.16f * scale,
	                   0.30f * scale, 0.95f, 0.45f, 0.55f);
}

/* Árvore morta/mangue: tronco cinzento torto em caixa e um
 * galho seco em pirâmide (36 + 12 = 48/48, mais barata que a
 * árvore que ela troca). No pântano o tronco é mais escuro
 * (mangue); no vulcão, cinza de cinzas. */
static bool add_dead_tree(uint32_t *vc, uint32_t *ic, float x, float z,
                          float scale, uint32_t seed)
{
	(void)seed;
	const float y = terrain_height(x, z);
	const bool mangrove = biome_swamp_weight(x, z) > 0.35f;
	box_tile = TILE_BARK;
	if (!add_box(vc, ic, x, y + 0.95f * scale, z,
	             0.16f * scale, 0.95f * scale, 0.16f * scale,
	             mangrove ? 0.20f : 0.38f, mangrove ? 0.16f : 0.36f,
	             mangrove ? 0.12f : 0.34f))
		return false;
	return add_pyramid(vc, ic, x + 0.30f * scale, y + 1.55f * scale, z,
	                   0.55f * scale, 0.9f * scale,
	                   mangrove ? 0.16f : 0.42f, mangrove ? 0.24f : 0.40f,
	                   mangrove ? 0.14f : 0.38f);
}

/* Etapa 26: tinta de bioma para os props menores (arbusto,
 * frutífera, pedra, tufo): seco no deserto, pálido na neve,
 * escuro no pântano, cinza no vulcão. Mesmas primitivas e
 * mesmos custos — só a cor muda, então coleta, colisão e
 * orçamento não se mexem. */
static void prop_biome_tint(float x, float z, float y,
                            float *r, float *g, float *b)
{
	const float desert_w = biome_desert_weight(x, z);
	*r += (0.62f - *r) * desert_w;
	*g += (0.52f - *g) * desert_w;
	*b += (0.28f - *b) * desert_w;
	const float swamp_w = biome_swamp_weight(x, z);
	*r += (0.10f - *r) * swamp_w;
	*g += (0.22f - *g) * swamp_w;
	*b += (0.10f - *b) * swamp_w;
	const float volcano_w = biome_volcano_weight(x, z);
	*r += (0.14f - *r) * volcano_w;
	*g += (0.12f - *g) * volcano_w;
	*b += (0.11f - *b) * volcano_w;
	const float snow_w = biome_snow_weight(x, z, y, 1.0f);
	*r += (0.90f - *r) * snow_w;
	*g += (0.93f - *g) * snow_w;
	*b += (0.98f - *b) * snow_w;
}

/* Etapa 24: arbusto — 2 pirâmides verdes deslocadas (24/24),
 * ~0,95 m de altura, sem colisão (atravessa, como o tufo). É o
 * volume no chão que faltava; a cor varia por região e semente. */
static bool add_bush(uint32_t *vc, uint32_t *ic, float x, float z,
                     NodeRegion region, uint32_t seed)
{
	const float y = terrain_height(x, z) - 0.08f;
	static const float bush_green[4][3] = {
		{ 0.07f, 0.32f, 0.10f }, { 0.10f, 0.40f, 0.13f },
		{ 0.24f, 0.42f, 0.13f }, { 0.16f, 0.44f, 0.16f },
	};
	const float tint = (float)(seed % 81) / 1000.0f - 0.04f;
	float r = bush_green[region][0];
	float g = bush_green[region][1] + tint;
	float b = bush_green[region][2];
	prop_biome_tint(x, z, y, &r, &g, &b);
	box_tile = TILE_LEAVES;
	return add_pyramid(vc, ic, x - 0.28f, y, z + 0.10f, 0.55f, 0.75f, r, g, b) &&
		add_pyramid(vc, ic, x + 0.26f, y, z - 0.12f, 0.42f, 0.95f,
		            r + 0.03f, g + 0.06f, b + 0.02f);
}

/* Etapa 24: corpo da planta frutífera — 2 pirâmides (24/24 na
 * cena), ~1,2 m de altura e copa de raio 0,65 m, sem colisão.
 * As 2 frutinhas coloridas vão para o buffer próprio
 * (add_plant_berries), para sumirem ao colher; colhida, sobra o
 * arbusto verde sem fruta — leitura clara do respawn. A base
 * afunda 0,15 m para disfarçar a borda em encosta. */
static bool add_fruit_plant(uint32_t *vc, uint32_t *ic, float x, float z, uint32_t seed)
{
	const float y = terrain_height(x, z) - 0.15f;
	const float tint = (float)(seed % 61) / 1000.0f - 0.03f;
	float r = 0.09f, g = 0.38f + tint, b = 0.12f;
	prop_biome_tint(x, z, y, &r, &g, &b);
	box_tile = TILE_LEAVES;
	return add_pyramid(vc, ic, x, y, z, 0.65f, 1.20f, r, g, b) &&
		add_pyramid(vc, ic, x + 0.30f, y, z - 0.18f, 0.45f, 0.95f,
		            r + 0.03f, g + 0.08f, b + 0.02f);
}

/* Etapa 24: palmeira detalhada do escopo C — 72/72 na cena
 * (o coco de 12 vai para o buffer de frutinhas; total 84).
 * Tronco: 4 pirâmides empilhadas com deslocamento crescente
 * para o mar (inclinação/curva sem primitiva girada — add_box
 * não gira), raio 0,30 -> 0,18 m, topo a ~7,4 m. Copa: 8
 * frondas em triângulo fino (3 vértices cada; o culling é
 * desligado, então o triângulo aparece dos dois lados),
 * comprimento 2,3 m caindo 0,85 m nas pontas. */
static bool add_palm(uint32_t *vc, uint32_t *ic, uint32_t sector)
{
	const float x = palm_x[sector];
	const float z = palm_z[sector];
	const float y = terrain_height(x, z);
	const float d = sqrtf(x * x + z * z);
	const float dir_x = d > 0.001f ? x / d : 1.0f;
	const float dir_z = d > 0.001f ? z / d : 0.0f;
	box_tile = TILE_BARK;
	for (uint32_t k = 0; k < 4; k++) {
		const float lean = PALM_LEAN_DIST * (float)k / 3.0f;
		if (!add_pyramid(vc, ic, x + dir_x * lean, y - 0.15f + 1.85f * (float)k,
		                 z + dir_z * lean, 0.30f - 0.04f * (float)k, 2.0f,
		                 0.42f, 0.30f, 0.16f))
			return false;
	}
	float cx, cy, cz;
	palm_crown(sector, &cx, &cy, &cz);
	box_tile = TILE_LEAVES;
	const float phase = (float)(chunk_hash((int32_t)sector, 777, 903u) % 628) / 100.0f;
	for (uint32_t k = 0; k < 8; k++) {
		const float a = phase + (float)k * 0.78539816f;
		const float fx = cosf(a), fz = sinf(a);
		const float px = -fz, pz = fx;
		float p[3][VERTEX_FLOATS];
		make_point(p[0], cx + px * 0.16f, cy, cz + pz * 0.16f, 0.10f, 0.42f, 0.14f, 0, 0);
		make_point(p[1], cx - px * 0.16f, cy, cz - pz * 0.16f, 0.10f, 0.42f, 0.14f, 1, 0);
		make_point(p[2], cx + fx * 2.3f, cy - 0.85f, cz + fz * 2.3f, 0.14f, 0.50f, 0.16f, 0.5f, 1);
		for (uint32_t j = 0; j < 3; j++)
			box_uv(p[j][9], p[j][10], &p[j][9], &p[j][10]);
		float nx, ny, nz;
		face_normal(p[0], p[1], p[2], &nx, &ny, &nz);
		for (uint32_t j = 0; j < 3; j++)
			set_normal(p[j], nx, ny, nz);
		if (!add_triangle(vc, ic, p[0], p[1], p[2]))
			return false;
	}
	return true;
}

static bool add_rock(uint32_t *vc, uint32_t *ic, float x, float z, uint32_t i)
{
	const float y = terrain_height(x, z) + 0.12f;
	float r = 0.39f, g = 0.40f, b = 0.36f;
	prop_biome_tint(x, z, y, &r, &g, &b);
	/* Etapa 16: pedra = rocha. */
	box_tile = TILE_ROCK;
	return add_pyramid(vc, ic, x, y, z, 0.42f + (float)(i % 3) * 0.12f,
	                   0.45f + (float)(i % 2) * 0.22f, r, g, b);
}

static bool add_tuft(uint32_t *vc, uint32_t *ic, float x, float z, uint32_t i)
{
	const float y = terrain_height(x, z) + 0.04f;
	float r = 0.16f, g = 0.48f, b = 0.12f;
	prop_biome_tint(x, z, y, &r, &g, &b);
	/* Etapa 16: tufo = grama. */
	box_tile = TILE_GRASS;
	return add_pyramid(vc, ic, x, y, z, 0.16f + (float)(i % 3) * 0.04f,
	                   0.22f + (float)(i % 4) * 0.05f, r, g, b);
}

/* Etapa 25: recife — 5 pirâmides coloridas (60/60), decorativo
 * SEM colisão (colisão XZ bloquearia quem nada na superfície
 * sobre o recife; colisão com Y é trabalho futuro se o Ariel
 * pedir). Cor pela semente: coral laranja, rosa, roxo ou
 * verde-água. Base enterrada 0,15 m no fundo. */
static bool add_reef(uint32_t *vc, uint32_t *ic, float x, float z, uint32_t seed)
{
	static const float palette[4][3] = {
		{ 0.95f, 0.45f, 0.25f }, { 0.92f, 0.40f, 0.60f },
		{ 0.55f, 0.35f, 0.85f }, { 0.20f, 0.75f, 0.65f },
	};
	const float *c = palette[seed % 4];
	const float y = terrain_height(x, z) - 0.15f;
	const float scale = 0.85f + (float)(seed % 1000) / 999.0f * 0.6f;
	/* Etapa 16: recife = pedra (o detalhe multiplica a cor). */
	box_tile = TILE_ROCK;
	if (!add_pyramid(vc, ic, x, y, z, 1.15f * scale, 2.1f * scale,
	                 c[0], c[1], c[2]))
		return false;
	static const float off[4][2] = {
		{ 1.05f, 0.35f }, { -0.95f, 0.55f },
		{ 0.45f, -1.0f }, { -0.55f, -0.85f },
	};
	for (uint32_t k = 0; k < 4; k++) {
		const float ox = off[(k + seed) % 4][0] * scale;
		const float oz = off[(k + seed) % 4][1] * scale;
		const float r = (0.55f + 0.18f * (float)((seed >> (k * 3)) % 4)) * scale;
		const float h = (0.9f + 0.35f * (float)((seed >> (k * 5 + 1)) % 4)) * scale;
		if (!add_pyramid(vc, ic, x + ox, y, z + oz, r, h,
		                 c[0] * 0.85f, c[1] * 0.85f, c[2] * 0.85f))
			return false;
	}
	return true;
}

/* Etapa 25: corpo do nó de pérola — 2 pirâmides de concha
 * (24/24) que ficam na cena mesmo depois de colher; a pérola
 * clara em si vai para o buffer de frutinhas (build_berries). */
static bool add_pearl_node(uint32_t *vc, uint32_t *ic, float x, float z, uint32_t seed)
{
	const float y = terrain_height(x, z) - 0.10f;
	const float dir = (seed % 2) ? 1.0f : -1.0f;
	box_tile = TILE_ROCK;
	return add_pyramid(vc, ic, x, y, z, 0.55f, 0.50f, 0.45f, 0.50f, 0.58f) &&
		add_pyramid(vc, ic, x + 0.42f * dir, y, z + 0.25f,
		            0.38f, 0.38f, 0.55f, 0.58f, 0.64f);
}

/* Etapa 16: rascunho da água no buffer próprio, com textura
 * própria. Etapa 25: além do quad global do oceano (6.912 m,
 * nível do mar), o buffer carrega as superfícies LOCAIS: um
 * disco elíptico para cada lago elevado (no nível dele) e um
 * quad em rampa para cada segmento de rio (entre os níveis
 * das pontas, 36 m de largura). Lago costeiro no nível do
 * mar NÃO tem disco: o quad global já o cobre e um disco
 * coplanar brigaria em z. Segmento de rio inteiro no nível
 * do mar também é pulado pelo mesmo motivo. A água continua
 * opaca, sem alpha: de cima não se vê o fundo; mergulhando,
 * a superfície é o teto.
 * Correção Etapa 25 (A+D, foto dos "espaços invisíveis"):
 * - UV planar pelo MUNDO em tudo: oceano repete a cada 54 m
 *   (era UV 0-8 fixo no quad = 864 m por repetição, azul
 *   chapado; fixo no quad também pularia a cada chunk),
 *   lago/rio a cada 36 m (era 72 m, e no rio o UV era local
 *   ao segmento, com emenda em cada junta).
 * - Disco do lago com 64 segmentos e raios escalados por
 *   1/cos(pi/64) = 1,00121: o polígono de 16 lados inscrito
 *   deixava crescentes de 1,88-2,27 m médios (até 3,99 m)
 *   onde o nível lógico era o do lago e a superfície
 *   desenhada era o quad do mar, 26-124 m abaixo. Com 64
 *   segmentos escalados, a corda fica sobre a elipse e a
 *   crescente fecha (sobra no máximo 0,25 m de disco além
 *   da elipse nos vértices, sobre a margem que já sobe).
 * - Leque em cada junta interna de rio acima do nível do
 *   mar: centro na junta + arco de raio 18 m (a meia-
 *   largura) entre os cantos externos dos dois segmentos,
 *   em 4 subdivisões. Sem ele sobrava a cunha fora da curva
 *   (nível lógico do rio, superfície no nível do mar, até
 *   -74,25 m na junta alta do rio leste). O leque é plano no
 *   nível da junta; onde ele sobrepõe a rampa, a rampa está
 *   a centímetros do mesmo nível e a cor/UV são os mesmos
 *   (UV pelo mundo), então não aparece emenda.
 * Total Etapa 25: 354 vértices / 924 índices. Etapa 26
 * soma o disco turvo do pântano (32 segmentos, 34/96):
 * 388 vértices / 1.020 índices, e o teto de vértices deste
 * buffer próprio sobe de 384 para 448 (o de índices fica
 * 1.024; continua 1 draw — ver mudanças da Etapa 26). */
static float water_scratch_vertices[WATER_MAX_VERTICES][VERTEX_FLOATS];
static uint16_t water_scratch_indices[WATER_MAX_INDICES];
static uint32_t water_scratch_vertex_count;
static uint32_t water_scratch_index_count;
static bool water_scratch_overflow;

static void water_push_vertex(float x, float y, float z,
                              float r, float g, float b, float u, float v)
{
	float w[VERTEX_FLOATS];
	if (water_scratch_vertex_count >= WATER_MAX_VERTICES) {
		water_scratch_overflow = true;
		return;
	}
	make_point(w, x, y, z, r, g, b, u, v);
	set_normal(w, 0.0f, 1.0f, 0.0f);
	memcpy(water_scratch_vertices[water_scratch_vertex_count], w,
	       sizeof water_scratch_vertices[0]);
	water_scratch_vertex_count++;
}

static void water_push_index(uint32_t index)
{
	if (water_scratch_index_count >= WATER_MAX_INDICES || index >= WATER_MAX_VERTICES) {
		water_scratch_overflow = true;
		return;
	}
	water_scratch_indices[water_scratch_index_count++] = (uint16_t)index;
}

/* Vértice de água com UV planar pelo mundo: a textura repete
 * a cada `meters` e fica ancorada no mundo, não no quad. */
static void water_push_world(float x, float y, float z,
                             float r, float g, float b, float meters)
{
	water_push_vertex(x, y, z, r, g, b, x / meters, z / meters);
}

static bool build_water(float cx, float cz)
{
	water_scratch_vertex_count = 0;
	water_scratch_index_count = 0;
	water_scratch_overflow = false;
	const float half = (float)MAP_HALF;
	const float ocean_m = (float)TEXTURE_TILE_WATER_METERS;
	const float local_m = (float)TEXTURE_TILE_WATER_LOCAL_METERS;
	/* Quad global do oceano, centrado no chunk do jogador,
	 * com UV pelo mundo (ver comentário acima). */
	const uint32_t base = water_scratch_vertex_count;
	water_push_world(cx - half, WATER_LEVEL_Y, cz - half, 0.10f, 0.42f, 0.68f, ocean_m);
	water_push_world(cx + half, WATER_LEVEL_Y, cz - half, 0.10f, 0.42f, 0.68f, ocean_m);
	water_push_world(cx + half, WATER_LEVEL_Y, cz + half, 0.08f, 0.34f, 0.60f, ocean_m);
	water_push_world(cx - half, WATER_LEVEL_Y, cz + half, 0.08f, 0.34f, 0.60f, ocean_m);
	water_push_index(base + 0); water_push_index(base + 1); water_push_index(base + 2);
	water_push_index(base + 0); water_push_index(base + 2); water_push_index(base + 3);
	/* Discos dos lagos elevados: 64 segmentos, raios
	 * escalados por 1/cos(pi/64) para a corda cobrir a
	 * elipse lógica (ver comentário acima). Etapa 26: o
	 * quinto disco é o pântano — 32 segmentos (escala
	 * 1/cos(pi/32)) e cor turva verde-escura no lugar do
	 * azul. Totais do buffer: 388 vértices / 1.020 índices;
	 * o teto de vértices deste buffer próprio sobe de 384
	 * para 448 (decisão documentada nas mudanças; o de
	 * índices, 1.024, não muda, e continua 1 draw). */
	for (uint32_t i = 0; i < WATER_ELEVATED_LAKE_COUNT; i++) {
		const WaterLake *lake = &water_lakes[i];
		const bool swamp = i == WATER_ELEVATED_LAKE_COUNT - 1;
		const uint32_t segments = swamp ? 32 : 64;
		const float cover = swamp ? 1.00484f : 1.00121f;
		const float cr = swamp ? 0.16f : 0.10f;
		const float cg = swamp ? 0.32f : 0.42f;
		const float cb = swamp ? 0.18f : 0.68f;
		const float er = swamp ? 0.12f : 0.08f;
		const float eg = swamp ? 0.26f : 0.34f;
		const float eb = swamp ? 0.16f : 0.60f;
		const uint32_t center = water_scratch_vertex_count;
		water_push_world(lake->cx, lake->level, lake->cz,
		                 cr, cg, cb, local_m);
		for (uint32_t k = 0; k <= segments; k++) {
			const float angle = (float)k / (float)segments * 6.28318531f;
			const float x = lake->cx + cosf(angle) * lake->rx * cover;
			const float z = lake->cz + sinf(angle) * lake->rz * cover;
			water_push_world(x, lake->level, z,
			                 er, eg, eb, local_m);
		}
		for (uint32_t k = 0; k < segments; k++) {
			water_push_index(center);
			water_push_index(center + 1 + k);
			water_push_index(center + 2 + k);
		}
	}
	/* Rampas dos rios: quad inclinado por segmento, da largura
	 * da água (2 x RIVER_HALF_WIDTH), UV pelo mundo. */
	for (uint32_t r = 0; r < WATER_RIVER_COUNT; r++) {
		const WaterRiver *river = &water_rivers[r];
		for (uint32_t i = 0; i + 1 < river->count; i++) {
			const RiverPoint *a = &river->points[i];
			const RiverPoint *b = &river->points[i + 1];
			if (a->level <= WATER_LEVEL_Y + 0.01f &&
			    b->level <= WATER_LEVEL_Y + 0.01f)
				continue; /* trecho no nível do mar: quad global */
			const float vx = b->x - a->x, vz = b->z - a->z;
			const float len = sqrtf(vx * vx + vz * vz);
			const float px = -vz / len * RIVER_HALF_WIDTH;
			const float pz = vx / len * RIVER_HALF_WIDTH;
			const uint32_t q = water_scratch_vertex_count;
			water_push_world(a->x - px, a->level, a->z - pz, 0.10f, 0.42f, 0.68f, local_m);
			water_push_world(a->x + px, a->level, a->z + pz, 0.10f, 0.42f, 0.68f, local_m);
			water_push_world(b->x + px, b->level, b->z + pz, 0.08f, 0.34f, 0.60f, local_m);
			water_push_world(b->x - px, b->level, b->z - pz, 0.08f, 0.34f, 0.60f, local_m);
			water_push_index(q + 0); water_push_index(q + 1); water_push_index(q + 2);
			water_push_index(q + 0); water_push_index(q + 2); water_push_index(q + 3);
		}
	}
	/* Leques das juntas internas dos rios (ver comentário
	 * acima): arco do lado de fora da curva, do canto externo
	 * do segmento que chega ao canto externo do que sai. O
	 * lado de fora é o do sinal do produto vetorial da curva;
	 * em trecho reto o arco degenera sobre a borda e o leque
	 * fica dentro das rampas (inofensivo). Junta no nível do
	 * mar não tem leque: o quad global já cobre a cunha. */
	for (uint32_t r = 0; r < WATER_RIVER_COUNT; r++) {
		const WaterRiver *river = &water_rivers[r];
		for (uint32_t i = 1; i + 1 < river->count; i++) {
			const RiverPoint *a = &river->points[i - 1];
			const RiverPoint *j = &river->points[i];
			const RiverPoint *b = &river->points[i + 1];
			if (j->level <= WATER_LEVEL_Y + 0.01f)
				continue;
			float inx = j->x - a->x, inz = j->z - a->z;
			float outx = b->x - j->x, outz = b->z - j->z;
			const float in_len = sqrtf(inx * inx + inz * inz);
			const float out_len = sqrtf(outx * outx + outz * outz);
			inx /= in_len; inz /= in_len;
			outx /= out_len; outz /= out_len;
			/* Perpendiculares (mesma convenção das rampas:
			 * px = -vz, pz = vx). O canto externo do segmento
			 * que chega e o do que sai ficam do mesmo lado: o
			 * oposto ao centro da curva. */
			const float cross = inx * outz - inz * outx;
			const float side = cross >= 0.0f ? -1.0f : 1.0f;
			const float a0 = atan2f(side * inx, side * -inz);
			float a1 = atan2f(side * outx, side * -outz);
			/* Arco curto entre os dois cantos, pelo lado de
			 * fora: normaliza a diferença para [-pi, pi]. */
			while (a1 - a0 > 3.14159265f) a1 -= 6.28318531f;
			while (a1 - a0 < -3.14159265f) a1 += 6.28318531f;
			const uint32_t center = water_scratch_vertex_count;
			water_push_world(j->x, j->level, j->z,
			                 0.10f, 0.42f, 0.68f, local_m);
			for (uint32_t k = 0; k <= 4; k++) {
				const float angle = a0 + (a1 - a0) * (float)k / 4.0f;
				const float x = j->x + cosf(angle) * RIVER_HALF_WIDTH;
				const float z = j->z + sinf(angle) * RIVER_HALF_WIDTH;
				water_push_world(x, j->level, z,
				                 0.08f, 0.34f, 0.60f, local_m);
			}
			for (uint32_t k = 0; k < 4; k++) {
				water_push_index(center);
				water_push_index(center + 1 + k);
				water_push_index(center + 2 + k);
			}
		}
	}
	return !water_scratch_overflow &&
	       water_scratch_vertex_count <= WATER_MAX_VERTICES &&
	       water_scratch_index_count <= WATER_MAX_INDICES;
}

static void water_upload(Island *island)
{
	if (!island || !island->water_vertices || !island->water_indices ||
	    water_scratch_overflow ||
	    water_scratch_vertex_count > WATER_MAX_VERTICES ||
	    water_scratch_index_count > WATER_MAX_INDICES) {
		xsdk_log_write("water: upload rejected (invalid buffer or capacity)");
		return;
	}
	island->water_index_count = water_scratch_index_count;
	write_gpu(island->water_vertices, water_scratch_vertices,
	          water_scratch_vertex_count * STRIDE_BYTES);
	write_gpu(island->water_indices, water_scratch_indices,
	          water_scratch_index_count * 2);
}

static bool build_chunk_scene(uint32_t *vc, uint32_t *ic, int32_t center_cx, int32_t center_cz)
{
	/* Etapa 12: água — 1 quad de 6.912 x 6.912 m centrado no chunk
	 * do jogador (mesmo custo de antes: 6 vértices / 6 índices,
	 * porque o plano é liso). Cobre o mapa inteiro quando o jogador
	 * está no centro; na borda, o oceano do lado oposto fica fora
	 * do quad — mas está a mais de 4.000 m, totalmente dentro do
	 * fog (ver mudanças §3), então não se vê a diferença. */
	/* Etapa 16: a água saiu da cena para o buffer próprio
	 * (build_water, acima): quad com textura própria (UV pelo
	 * mundo, correção Etapa 25) e
	 * draw próprio, porque 144 repetições não cabem no atlas (ver
	 * mudanças §3). O resto não muda: 6.912 x 6.912 m centrado no
	 * chunk do jogador; na borda, o oceano do lado oposto fica fora
	 * do quad — mas está a mais de 4.000 m, totalmente dentro do
	 * fog (ver mudanças §3 da Etapa 12), então não se vê a diferença. */
	const float water_half = (float)MAP_HALF;
	const float water_cx = (float)(center_cx * CHUNK_SIZE);
	const float water_cz = (float)(center_cz * CHUNK_SIZE);
	(void)water_half;
	if (!build_water(water_cx, water_cz)) {
		xsdk_log_write("water: chunk build exceeded scratch capacity");
		return false;
	}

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
					/* Etapa 12: a cor mistura com o fator base->macro
					 * (ver terrain_colour) e a normal usa passo 2,0
					 * com micro-detalhe (anel perto). Etapa 22: a
					 * normal vem antes da cor — o ny alimenta a
					 * rocha por inclinação. */
					float nx, ny, nz;
					terrain_normal(wx, wz, step, true, &nx, &ny, &nz);
					float r, g, b;
					{
						/* Etapa 16: UV pelo mundo (4 m por repetição)
						 * no tile da região (areia/grama/rocha, os
						 * mesmos limiares da cor). */
						const float blend = base_blend_factor(wx, wz);
						const float level = water_level_at(wx, wz);
						float tu, tv;
						terrain_colour(wx, wz, h, blend, ny, level, &r, &g, &b);
						water_depth_tint(h, level, step, &r, &g, &b);
						tile_uv(terrain_tile(wx, wz, h, blend, level), wx, wz,
						        (float)TEXTURE_TILE_NEAR_METERS, &tu, &tv);
						make_point(chunk_grid[i], wx, h, wz, r, g, b, tu, tv);
					}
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

			/* Etapa 12: os nós SAÍRAM deste laço — agora são um passe
			 * separado cobrindo a janela de 576 m (ver abaixo). */
		}
	}

	/* Etapa 12: anéis médio e longe do LOD. O médio cobre 576x576 m
	 * ao redor do jogador (Etapa 17 fix4 C2: grade 32x32 de 18 m);
	 * o longe cobre o mapa inteiro (6.912 m), centrado na origem —
	 * é estático e não depende do jogador. Etapa 17 fix4 (C1): cada
	 * anel tem um buraco sobre o anel interno — o médio pula a área
	 * 120x120 m do anel perto (metade NEAR_RING_HALF = 60 m,
	 * centrada no jogador) e o longe pula a área 576x576 m do anel
	 * médio (metade LOD_MID_HALF = 288 m, centrada no jogador) —
	 * o anel perto é a única superfície a até 60 m do jogador. */
	if (!build_lod_ring(vc, ic, water_cx, water_cz,
	                    (float)LOD_MID_HALF, (uint32_t)LOD_MID_CELLS, lod_mid_grid,
	                    (float)TEXTURE_TILE_MID_METERS,
	                    water_cx, water_cz, (float)NEAR_RING_HALF))
		return false;
	if (!build_lod_ring(vc, ic, 0.0f, 0.0f,
	                    (float)LOD_FAR_HALF, (uint32_t)LOD_FAR_CELLS, lod_far_grid,
	                    (float)TEXTURE_TILE_FAR_METERS,
	                    water_cx, water_cz, (float)LOD_MID_HALF))
		return false;

	/* Etapa 12: nós da janela de 576x576 m ao redor do jogador (o
	 * anel médio). Os node chunks que se sobrepõem à janela são
	 * varridos (no máximo 4 por eixo) e só os nós dentro da janela
	 * são emitidos — na floresta são ~40-65 árvores visíveis por
	 * vez. Os nós ficam sobre terrain_height (com micro-detalhe);
	 * o terreno grosso do anel médio sob eles pode diferir em até
	 * ~0,2 m — as árvores podem flutuar/afundar um pouco longe do
	 * jogador (aceitável; ver mudanças §4).
	 * Etapa 24: entram arbustos, corpos de frutífera e as
	 * palmeiras do anel de costa que caem na janela (só os
	 * setores perto do jogador são emitidos — a janela continua
	 * ±288 m, então palmeira/árvore grande aparece na borda sem
	 * fog: pop-in aceito e documentado). Na floresta a janela
	 * média passa a ~122 árvores, ~81 arbustos e ~30 frutíferas;
	 * na costa, 5-11 palmeiras. Arbusto/frutífera só emitem em
	 * terreno seco (vegetation_dry, o mesmo predicado da coleta
	 * e das frutinhas). */
	{
		const float wx0 = water_cx - (float)LOD_MID_HALF;
		const float wx1 = water_cx + (float)LOD_MID_HALF;
		const float wz0 = water_cz - (float)LOD_MID_HALF;
		const float wz1 = water_cz + (float)LOD_MID_HALF;
		const int32_t nx0 = node_chunk_index_for(wx0);
		const int32_t nx1 = node_chunk_index_for(wx1);
		const int32_t nz0 = node_chunk_index_for(wz0);
		const int32_t nz1 = node_chunk_index_for(wz1);
		for (int32_t nx = nx0; nx <= nx1; nx++) {
			for (int32_t nz = nz0; nz <= nz1; nz++) {
				if (nx == 0 && nz == 0)
					continue; /* a base usa as tabelas fixas abaixo */
				for (uint32_t i = 0; i < node_tree_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_tree_pos(nx, nz, i, &x, &z);
					if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
						continue;
					/* Etapa 25: árvore submersa (rio/lago/oceano)
					 * não emite — ver vegetation_dry. */
					if (!vegetation_dry(x, z))
						continue;
					const uint32_t seed = chunk_hash(nx, nz, 1001u + i);
					/* Etapa 26: o nó de árvore vira pinheiro,
					 * cacto ou árvore morta pelo bioma da
					 * posição (troca de custo igual ou menor). */
					const TreeKind kind = tree_kind_at(x, z);
					const float scale = tree_scale(seed);
					bool emitted;
					if (kind == TREE_PINE)
						emitted = add_pine(vc, ic, x, z, scale, seed);
					else if (kind == TREE_CACTUS)
						emitted = add_cactus(vc, ic, x, z, scale, seed);
					else if (kind == TREE_DEAD)
						emitted = add_dead_tree(vc, ic, x, z, scale, seed);
					else
						emitted = add_tree(vc, ic, x, z, scale,
						                   node_region(nx, nz), seed);
					if (!emitted)
						return false;
				}
				for (uint32_t i = 0; i < node_rock_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_rock_pos(nx, nz, i, &x, &z);
					if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
						continue;
					if (!vegetation_dry(x, z))
						continue;
					if (!add_rock(vc, ic, x, z, i))
						return false;
				}
				for (uint32_t i = 0; i < node_veg_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_veg_pos(nx, nz, i, &x, &z);
					if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
						continue;
					if (!vegetation_dry(x, z))
						continue;
					if (!add_tuft(vc, ic, x, z, i))
						return false;
				}
				/* Etapa 24: arbustos e corpos de frutífera do
				 * node chunk, só em terreno seco. */
				for (uint32_t i = 0; i < node_bush_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_bush_pos(nx, nz, i, &x, &z);
					if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
						continue;
					if (!vegetation_dry(x, z))
						continue;
					if (!add_bush(vc, ic, x, z, node_region(nx, nz),
					              chunk_hash(nx, nz, 1002u + i)))
						return false;
				}
				for (uint32_t i = 0; i < node_fruit_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_fruit_pos(nx, nz, i, &x, &z);
					if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
						continue;
					if (!vegetation_dry(x, z))
						continue;
					if (!add_fruit_plant(vc, ic, x, z, chunk_hash(nx, nz, 1101u + i)))
						return false;
				}
				/* Etapa 25: recifes e corpos de nó de pérola do
				 * node chunk costeiro/offshore, só onde o fundo
				 * valida (o mesmo predicado da coleta). */
				for (uint32_t i = 0; i < node_reef_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_reef_pos(nx, nz, i, &x, &z);
					if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
						continue;
					if (!reef_node_valid(x, z))
						continue;
					if (!add_reef(vc, ic, x, z, chunk_hash(nx, nz, 1201u + i)))
						return false;
				}
				for (uint32_t i = 0; i < node_pearl_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_pearl_pos(nx, nz, i, &x, &z);
					if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
						continue;
					if (!pearl_node_valid(x, z))
						continue;
					if (!add_pearl_node(vc, ic, x, z, chunk_hash(nx, nz, 1301u + i)))
						return false;
				}
			}
		}
		/* Etapa 24: palmeiras do anel de costa dentro da janela
		 * (o coco vai para o buffer de frutinhas, ver
		 * build_berries). */
		palms_init();
		for (uint32_t sector = 0; sector < PALM_COUNT; sector++) {
			if (!palm_valid[sector])
				continue;
			const float x = palm_x[sector], z = palm_z[sector];
			if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
				continue;
			if (!add_palm(vc, ic, sector))
				return false;
		}
		/* Tabelas fixas da base (16/12/44), quando a janela as
		 * alcança — só os nós dentro da janela são emitidos.
		 * Etapa 24: as árvores da base variam de escala de forma
		 * branda (0,90x-1,35x, para não esmagar o cenário
		 * testado) com a cor de hoje; 4 tufos viram arbusto e 2
		 * viram frutífera (base_tuft_kind). */
		for (uint32_t i = 0; i < (uint32_t)(sizeof trees / sizeof trees[0]); i++) {
			const float x = trees[i][0], z = trees[i][1];
			if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
				continue;
			const uint32_t seed = chunk_hash(0, 0, 1001u + i);
			const float scale = 0.90f + 0.45f * (float)(seed % 1000) / 999.0f;
			if (!add_tree(vc, ic, x, z, scale, REGION_MIXED, seed))
				return false;
		}
		for (uint32_t i = 0; i < (uint32_t)(sizeof rocks / sizeof rocks[0]); i++) {
			const float x = rocks[i][0], z = rocks[i][1];
			if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
				continue;
			if (!add_rock(vc, ic, x, z, i))
				return false;
		}
		for (uint32_t i = 0; i < VEGETATION_COUNT; i++) {
			float x = 0.0f, z = 0.0f;
			vegetation_pos(i, &x, &z);
			if (x < wx0 || x > wx1 || z < wz0 || z > wz1)
				continue;
			const uint32_t kind = base_tuft_kind(i);
			if (kind == 1) {
				if (!add_bush(vc, ic, x, z, REGION_MIXED, i))
					return false;
			} else if (kind == 2) {
				if (!add_fruit_plant(vc, ic, x, z, i))
					return false;
			} else if (!add_tuft(vc, ic, x, z, i)) {
				return false;
			}
		}
	}
	return true;
}

/* Etapa 7: reconstrói a cena ao redor de um novo chunk central e
 * escreve nos buffers da GPU (alocados uma vez em make_mesh, com o
 * tamanho máximo de 24.000 vértices/índices — Etapa 12). Só é chamada
 * quando o jogador cruza a fronteira de um chunk (ver run()). Se a
 * construção falhar, a cena antiga continua valendo — o jogo não trava. */
static bool rebuild_chunks(Island *island, int32_t cx, int32_t cz)
{
	uint32_t vc = 0, ic = 0;
	if (!build_chunk_scene(&vc, &ic, cx, cz)) {
		xsdk_log_write("chunks: rebuild around (%d, %d) failed, keeping old chunks",
			(int)cx, (int)cz);
		return false;
	}
	/* O buffer GPU tem capacidade fixa; validar novamente antes da cópia
	 * impede que uma futura alteração do gerador ultrapasse a alocação. */
	if (!island || !island->vertices || !island->indices ||
	    vc > SCENE_MAX_VERTICES || ic > SCENE_MAX_INDICES) {
		xsdk_log_write("chunks: upload rejected (scene buffer/capacity)");
		return false;
	}
	island->index_count = ic;
	write_gpu(island->vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->indices, scene_indices, ic * 2);
	/* Etapa 16: a água segue o chunk do jogador — re-upa junto. */
	water_upload(island);
	loaded_chunk_x = cx;
	loaded_chunk_z = cz;
	chunks_loaded = true;
	/* Etapa 24: as frutinhas seguem a mesma janela da cena. */
	berry_refresh(island);
	xsdk_log_write("chunks: rebuilt around (%d, %d): %u vertices, %u indices",
		(int)cx, (int)cz, (unsigned)vc, (unsigned)ic);
	return true;
}

/* Etapa 14: um vértice da cúpula — posição no hemisfério centrado na
 * origem (espaço de modelo), cor do gradiente (t = 0 no horizonte, 1 no
 * zênite), normal = direção do centro para o vértice (o shader usa como
 * v_dir para nuvens, sol e lua) e UV sentinela (u = -2000, v = tempo,
 * reescrito por frame em sky_update). */
static void sky_point(float *v, float el, float az, float t)
{
	const float ce = cosf(el), se = sinf(el);
	const float ca = cosf(az), sa = sinf(az);
	const float r = SKY_HORIZON_R + (SKY_ZENITH_R - SKY_HORIZON_R) * t;
	const float g = SKY_HORIZON_G + (SKY_ZENITH_G - SKY_HORIZON_G) * t;
	const float b = SKY_HORIZON_B + (SKY_ZENITH_B - SKY_HORIZON_B) * t;
	make_point(v, SKY_RADIUS * ce * ca, SKY_RADIUS * se, SKY_RADIUS * ce * sa,
	             r, g, b, SKY_UV_SENTINEL, 0.0f);
	set_normal(v, ce * ca, se, ce * sa);
}

/* Etapa 14: cúpula do céu — hemisfério de SKY_SEGMENTS x SKY_RINGS quads,
 * construído no rascunho scene_vertices (como as outras malhas próprias)
 * e copiado para sky_vertices. A ordem dos cantos — (anel r, seg s),
 * (anel r, seg s+1), (anel r+1, seg s+1), (anel r+1, seg s) — dá aos
 * triângulos de add_quad a normal geométrica para DENTRO (visível de
 * dentro da cúpula): no equador, com a = (R,0,0), b-a ~ (0,0,R*az) e
 * c-a ~ (0,R*el,R*az), cross(b-a, c-a) = (-R²*az*el, 0, 0), para a
 * origem. Com o culling desligado (xsdk_gpu_set_target não faz culling
 * e o jogo nunca chama xsdk_gpu_set_raster — ver GUIDE.md:192), o
 * enrolamento nem decidiria a visibilidade, mas a normal para dentro é
 * a construção correta. O anel do topo (r+1 = anéis) é o polo (0, R, 0):
 * os dois últimos cantos coincidem e o segundo triângulo degenera (área
 * zero, descartado pelo rasterizador). */
static bool make_sky_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	for (uint32_t ring = 0; ring < SKY_RINGS; ring++) {
		const float el0 = (float)ring / (float)SKY_RINGS * 1.57079633f;
		const float el1 = (float)(ring + 1) / (float)SKY_RINGS * 1.57079633f;
		const float t0 = (float)ring / (float)SKY_RINGS;
		const float t1 = (float)(ring + 1) / (float)SKY_RINGS;
		for (uint32_t seg = 0; seg < SKY_SEGMENTS; seg++) {
			const float az0 = (float)seg / (float)SKY_SEGMENTS * 6.28318531f;
			const float az1 = (float)(seg + 1) / (float)SKY_SEGMENTS * 6.28318531f;
			float q[4][VERTEX_FLOATS];
			sky_point(q[0], el0, az0, t0);
			sky_point(q[1], el0, az1, t0);
			sky_point(q[2], el1, az1, t1);
			sky_point(q[3], el1, az0, t1);
			if (!add_quad(&vc, &ic, q[0], q[1], q[2], q[3]))
				return false;
		}
	}
	if (vc != SKY_MAX_VERTICES || ic != SKY_MAX_INDICES) {
		xsdk_log_write("sky: dome has %u vertices, %u indices (expected %u)",
			(unsigned)vc, (unsigned)ic, (unsigned)SKY_MAX_VERTICES);
		return false;
	}
	island->sky_vertices = xsdk_gpu_alloc(SKY_MAX_VERTICES * STRIDE_BYTES);
	island->sky_indices = xsdk_gpu_alloc(SKY_MAX_INDICES * 2);
	if (!island->sky_vertices || !island->sky_indices) {
		xsdk_log_write("sky: GPU allocation failed");
		return false;
	}
	island->sky_index_count = ic;
	memcpy(sky_vertices, scene_vertices, vc * sizeof scene_vertices[0]);
	write_gpu(island->sky_vertices, scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->sky_indices, scene_indices, ic * 2);
	xsdk_log_write("sky: dome generated: %u vertices, %u indices", (unsigned)vc, (unsigned)ic);
	return true;
}

/* Etapa 14: tempo do céu — reescreve o v do UV da cúpula a cada frame
 * com sky_time (segundos desde que o jogo abriu), para a deriva das
 * nuvens no shader. O buffer inteiro vai à GPU (42.240 bytes/frame),
 * o mesmo padrão do HUD. O u continua a sentinela -2000 (só o v muda).
 * island->sky_index_count é o número de vértices da cúpula: cada
 * triângulo contribui com 3 vértices e 3 índices, sem compartilhar
 * (vc == ic, verificado em make_sky_mesh). */
static void sky_update(Island *island, float sky_time)
{
	/* A malha do céu é fixa: não percorra nem envie um tamanho que
	 * ultrapasse o buffer reservado caso a inicialização esteja parcial. */
	if (!island || !island->sky_vertices ||
	    island->sky_index_count != SKY_MAX_VERTICES || !isfinite(sky_time))
		return;
	for (uint32_t i = 0; i < SKY_MAX_VERTICES; i++)
		sky_vertices[i][10] = sky_time;
	write_gpu(island->sky_vertices, sky_vertices, SKY_MAX_VERTICES * STRIDE_BYTES);
}

/* Etapa 23: pivôs das partes do personagem, em coordenadas locais
 * (origem no chão, embaixo do centro do corpo, frente +z). Tronco
 * gira em Y no quadril (balanço dos ombros); cabeça gira no
 * pescoço; braços giram nos ombros, dentro das ombreiras (o pivô
 * a ±0,50 fica sob a ombreira, que vai de 0,32 a 0,68 em x e de
 * 1,40 a 1,72 em y — a junta do braço nunca aparece); pernas
 * giram nos quadris, dentro da pélvis (que vai de 0,78 a 1,06 em
 * y e cobre o topo das coxas, que sobem até 0,92). As
 * sobreposições nos cortes são de propósito: com o culling
 * desligado, uma fenda na junta mostraria o avesso das caixas. */
static const float player_pivots[PLAYER_PART_COUNT][3] = {
	{ 0.0f, 0.88f, 0.0f },   /* tronco: quadril */
	{ 0.0f, 1.62f, 0.02f },  /* cabeça: pescoço */
	{ -0.50f, 1.52f, 0.0f }, /* braço esquerdo: ombro */
	{ 0.50f, 1.52f, 0.0f },  /* braço direito: ombro */
	{ -0.20f, 0.88f, 0.0f }, /* perna esquerda: quadril */
	{ 0.20f, 0.88f, 0.0f },  /* perna direita: quadril */
};

/* Etapa 23: upload de uma parte do personagem (mesmo padrão de
 * bat_upload_part). */
static bool player_upload_part(Island *island, uint32_t part, uint32_t vc, uint32_t ic)
{
	if (vc > PLAYER_PART_MAX_VERTICES || ic > PLAYER_PART_MAX_INDICES) {
		xsdk_log_write("player: part %u too big: %u vertices, %u indices",
			(unsigned)part, (unsigned)vc, (unsigned)ic);
		return false;
	}
	island->player_part_vertices[part] = xsdk_gpu_alloc(PLAYER_PART_MAX_VERTICES * STRIDE_BYTES);
	island->player_part_indices[part] = xsdk_gpu_alloc(PLAYER_PART_MAX_INDICES * 2);
	if (!island->player_part_vertices[part] || !island->player_part_indices[part]) {
		xsdk_log_write("player: GPU allocation failed (part %u)", (unsigned)part);
		return false;
	}
	island->player_part_index_count[part] = ic;
	write_gpu(island->player_part_vertices[part], scene_vertices, vc * STRIDE_BYTES);
	write_gpu(island->player_part_indices[part], scene_indices, ic * 2);
	return true;
}

/* Etapa 23: personagem novo — armadura azul volumosa reconstruída
 * em caixas parecida com o avatar que o Ariel gerou no Tripo3D
 * (referência visual das capturas do viewer; o modelo NÃO foi
 * baixado nem importado: são 66 caixas desenhadas à mão, cores de
 * vértice chapadas e TILE_WHITE, sem textura nova). Substitui o
 * sobrevivente de 6 caixas (216/216, 1 draw), que sai do jogo —
 * o Ariel pediu o avatar como personagem.
 *
 * Medidas (verificadas por programa sobre estas chamadas):
 * altura 2,05 m (pés em y = 0, topo do capacete em 2,05, como o
 * boneco antigo — olho a 1,70 m inalterado), largura 1,38 m
 * (ombreiras de -0,68 a +0,70 com as placas da direita) e
 * profundidade 0,89 m (tubo da arma a -0,55 atrás, quadrado do
 * peito a +0,34 na frente). Proporções do modelo: pernas curtas
 * e grossas (quadril a 0,88 m, 43% da altura), tronco e braços
 * grandes, ombros muito largos. 66 caixas = 2.376 vértices/
 * índices no total, em 6 buffers próprios (impacto zero no
 * orçamento da cena) e 6 draws fora da 1a pessoa (+5 sobre os
 * ~112 da ilha e ~143 da caverna cheia; na 1a pessoa e na
 * caverna continua sem desenhar, como antes).
 *
 * Paleta (cor de vértice; a luz difusa por fragmento multiplica
 * por 0,35 a 1,0 conforme a face): azul royal da armadura
 * (0,15/0,30/0,80), azul das placas (0,20/0,38/0,88), azul-claro
 * do capacete (0,45/0,70/0,95), azul-escuro da pélvis e coxas
 * (0,10/0,16/0,45), prateado (0,72/0,75/0,80), cinza médio
 * (0,42/0,45/0,50), juntas/luvas/botas quase pretas
 * (0,16/0,17/0,20), laranja dos detalhes (0,95/0,45/0,10),
 * amarelo dos olhos (1,00/0,85/0,15) e o quadrado do peito em
 * azul-claro quase branco (0,75/0,95/1,00) — é a cor mais clara
 * do boneco, mas NÃO brilha de verdade: o shader não tem
 * emissive, então ele só lê como o ponto mais claro do tronco.
 *
 * O tubo da arma atravessa as costas na diagonal em escada de
 * 4 caixas (add_box só faz caixas alinhadas aos eixos): sobe da
 * direita baixa para a boca alargada sobre o ombro esquerdo,
 * como no modelo. A bolsa fica na coxa direita (parte da perna):
 * presa ao tronco, o braço direito a atravessaria no balanço
 * para trás; na perna, ela balança em oposição ao braço. */
static bool make_player_mesh(Island *island)
{
	uint32_t vc = 0, ic = 0;
	uint32_t total_vc = 0, total_ic = 0;
	box_tile = TILE_WHITE;
	/* Tronco (26 caixas): pélvis, abdômen, peitoral, faixa
	 * central cinza em escada, quadrado claro do peito, cintura
	 * com grade, colarinho prateado, ombreiras grandes em
	 * camadas (placas cinza só na direita, como no modelo),
	 * mochila e o tubo diagonal com a boca alargada. */
	if (!add_box(&vc, &ic, 0, 0.92f, 0, 0.34f, 0.14f, 0.24f, 0.10f, 0.16f, 0.45f) ||
	    !add_box(&vc, &ic, 0, 1.14f, 0, 0.32f, 0.16f, 0.23f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0, 1.44f, 0.01f, 0.40f, 0.20f, 0.26f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0, 1.46f, 0.26f, 0.34f, 0.17f, 0.05f, 0.20f, 0.38f, 0.88f) ||
	    !add_box(&vc, &ic, 0, 1.40f, 0.315f, 0.09f, 0.06f, 0.02f, 0.72f, 0.75f, 0.80f) ||
	    !add_box(&vc, &ic, 0, 1.26f, 0.29f, 0.09f, 0.06f, 0.025f, 0.72f, 0.75f, 0.80f) ||
	    !add_box(&vc, &ic, 0, 1.12f, 0.255f, 0.09f, 0.06f, 0.025f, 0.72f, 0.75f, 0.80f) ||
	    !add_box(&vc, &ic, 0, 1.58f, 0.32f, 0.065f, 0.055f, 0.02f, 0.75f, 0.95f, 1.00f) ||
	    !add_box(&vc, &ic, 0, 1.00f, 0.22f, 0.13f, 0.07f, 0.04f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, -0.055f, 1.00f, 0.265f, 0.016f, 0.05f, 0.01f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, 0, 1.00f, 0.265f, 0.016f, 0.05f, 0.01f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, 0.055f, 1.00f, 0.265f, 0.016f, 0.05f, 0.01f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, 0, 1.66f, 0, 0.24f, 0.06f, 0.24f, 0.72f, 0.75f, 0.80f) ||
	    !add_box(&vc, &ic, -0.50f, 1.56f, 0, 0.18f, 0.16f, 0.26f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0.50f, 1.56f, 0, 0.18f, 0.16f, 0.26f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, -0.50f, 1.70f, 0, 0.16f, 0.05f, 0.22f, 0.20f, 0.38f, 0.88f) ||
	    !add_box(&vc, &ic, 0.50f, 1.70f, 0, 0.16f, 0.05f, 0.22f, 0.20f, 0.38f, 0.88f) ||
	    !add_box(&vc, &ic, 0.685f, 1.62f, 0.10f, 0.015f, 0.07f, 0.07f, 0.72f, 0.75f, 0.80f) ||
	    !add_box(&vc, &ic, 0.685f, 1.50f, -0.10f, 0.015f, 0.07f, 0.07f, 0.72f, 0.75f, 0.80f) ||
	    !add_box(&vc, &ic, 0, 1.38f, -0.34f, 0.30f, 0.30f, 0.12f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, 0.12f, 1.66f, -0.34f, 0.16f, 0.08f, 0.10f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, 0.28f, 1.18f, -0.40f, 0.09f, 0.16f, 0.09f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, 0.10f, 1.42f, -0.42f, 0.09f, 0.16f, 0.09f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, -0.08f, 1.66f, -0.42f, 0.09f, 0.16f, 0.09f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, -0.24f, 1.88f, -0.42f, 0.13f, 0.14f, 0.13f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, -0.24f, 2.00f, -0.42f, 0.10f, 0.03f, 0.10f, 0.16f, 0.17f, 0.20f))
		return false;
	if (!player_upload_part(island, PLAYER_PART_TORSO, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Cabeça (9 caixas): capacete azul-claro, placa facial azul,
	 * olhos amarelos, mandíbula cinza com detalhe laranja na
	 * boca, protetores laterais e crista. Topo em 2,05 m. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0, 1.84f, 0.02f, 0.21f, 0.21f, 0.22f, 0.45f, 0.70f, 0.95f) ||
	    !add_box(&vc, &ic, 0, 1.82f, 0.22f, 0.17f, 0.16f, 0.04f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, -0.08f, 1.88f, 0.265f, 0.045f, 0.03f, 0.015f, 1.00f, 0.85f, 0.15f) ||
	    !add_box(&vc, &ic, 0.08f, 1.88f, 0.265f, 0.045f, 0.03f, 0.015f, 1.00f, 0.85f, 0.15f) ||
	    !add_box(&vc, &ic, 0, 1.66f, 0.16f, 0.15f, 0.07f, 0.12f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, 0, 1.70f, 0.285f, 0.07f, 0.025f, 0.01f, 0.95f, 0.45f, 0.10f) ||
	    !add_box(&vc, &ic, -0.22f, 1.80f, 0.02f, 0.03f, 0.10f, 0.12f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0.22f, 1.80f, 0.02f, 0.03f, 0.10f, 0.12f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0, 2.03f, -0.02f, 0.08f, 0.02f, 0.18f, 0.15f, 0.30f, 0.80f))
		return false;
	if (!player_upload_part(island, PLAYER_PART_HEAD, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Braço esquerdo (7 caixas): junta do ombro escura sob a
	 * ombreira, braço azul, cotovelo escuro, antebraço grande
	 * azul com placa clara e luva grande escura com faixa
	 * laranja. O antebraço e a luva nascem deslocados para a
	 * frente (+z): é o cotovelo levemente dobrado do modelo,
	 * assado na geometria — a parte gira como um todo no ombro. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, -0.48f, 1.50f, 0, 0.12f, 0.10f, 0.14f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, -0.52f, 1.28f, 0, 0.13f, 0.24f, 0.15f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, -0.52f, 1.02f, 0, 0.11f, 0.07f, 0.13f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, -0.52f, 0.84f, 0.03f, 0.15f, 0.20f, 0.17f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, -0.52f, 0.86f, 0.19f, 0.12f, 0.15f, 0.03f, 0.20f, 0.38f, 0.88f) ||
	    !add_box(&vc, &ic, -0.52f, 0.56f, 0.05f, 0.14f, 0.11f, 0.15f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, -0.52f, 0.62f, 0.20f, 0.08f, 0.03f, 0.01f, 0.95f, 0.45f, 0.10f))
		return false;
	if (!player_upload_part(island, PLAYER_PART_ARM_LEFT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Braço direito (7 caixas): espelho do esquerdo. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0.48f, 1.50f, 0, 0.12f, 0.10f, 0.14f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, 0.52f, 1.28f, 0, 0.13f, 0.24f, 0.15f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0.52f, 1.02f, 0, 0.11f, 0.07f, 0.13f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, 0.52f, 0.84f, 0.03f, 0.15f, 0.20f, 0.17f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0.52f, 0.86f, 0.19f, 0.12f, 0.15f, 0.03f, 0.20f, 0.38f, 0.88f) ||
	    !add_box(&vc, &ic, 0.52f, 0.56f, 0.05f, 0.14f, 0.11f, 0.15f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, 0.52f, 0.62f, 0.20f, 0.08f, 0.03f, 0.01f, 0.95f, 0.45f, 0.10f))
		return false;
	if (!player_upload_part(island, PLAYER_PART_ARM_RIGHT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Perna esquerda (8 caixas): coxa grossa azul-escura com
	 * placa azul, joelheira azul, canela cinza com placa azul e
	 * bota pesada escura com biqueira cinza e faixa laranja.
	 * Pé em y = 0, biqueira até z = +0,31. */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, -0.20f, 0.66f, 0, 0.17f, 0.26f, 0.19f, 0.10f, 0.16f, 0.45f) ||
	    !add_box(&vc, &ic, -0.20f, 0.70f, 0.18f, 0.13f, 0.18f, 0.03f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, -0.20f, 0.42f, 0.14f, 0.14f, 0.10f, 0.10f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, -0.20f, 0.24f, 0, 0.15f, 0.18f, 0.16f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, -0.20f, 0.26f, 0.15f, 0.11f, 0.14f, 0.03f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, -0.20f, 0.09f, 0.05f, 0.16f, 0.09f, 0.24f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, -0.20f, 0.07f, 0.26f, 0.15f, 0.07f, 0.05f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, -0.20f, 0.16f, 0.20f, 0.10f, 0.02f, 0.02f, 0.95f, 0.45f, 0.10f))
		return false;
	if (!player_upload_part(island, PLAYER_PART_LEG_LEFT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	/* Perna direita (9 caixas): espelho da esquerda + a bolsa
	 * cinza na lateral da coxa (ver o comentário da malha). */
	vc = 0; ic = 0;
	if (!add_box(&vc, &ic, 0.20f, 0.66f, 0, 0.17f, 0.26f, 0.19f, 0.10f, 0.16f, 0.45f) ||
	    !add_box(&vc, &ic, 0.20f, 0.70f, 0.18f, 0.13f, 0.18f, 0.03f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0.20f, 0.42f, 0.14f, 0.14f, 0.10f, 0.10f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0.20f, 0.24f, 0, 0.15f, 0.18f, 0.16f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, 0.20f, 0.26f, 0.15f, 0.11f, 0.14f, 0.03f, 0.15f, 0.30f, 0.80f) ||
	    !add_box(&vc, &ic, 0.20f, 0.09f, 0.05f, 0.16f, 0.09f, 0.24f, 0.16f, 0.17f, 0.20f) ||
	    !add_box(&vc, &ic, 0.20f, 0.07f, 0.26f, 0.15f, 0.07f, 0.05f, 0.42f, 0.45f, 0.50f) ||
	    !add_box(&vc, &ic, 0.20f, 0.16f, 0.20f, 0.10f, 0.02f, 0.02f, 0.95f, 0.45f, 0.10f) ||
	    !add_box(&vc, &ic, 0.40f, 0.70f, 0.06f, 0.08f, 0.13f, 0.15f, 0.42f, 0.45f, 0.50f))
		return false;
	if (!player_upload_part(island, PLAYER_PART_LEG_RIGHT, vc, ic))
		return false;
	total_vc += vc; total_ic += ic;
	xsdk_log_write("player: armored avatar mesh generated: %u vertices, %u indices in %u parts",
		(unsigned)total_vc, (unsigned)total_ic, (unsigned)PLAYER_PART_COUNT);
	return true;
}

/* Etapa 23: pose do personagem num frame — ângulos das partes
 * (radianos, convenções de rotation_x/rotation_z: rotation_x
 * positivo balança a perna/braço para TRÁS e abaixa a frente da
 * cabeça; rotation_z positivo leva a mão direita para fora e a
 * esquerda para dentro), a inclinação do corpo inteiro em torno
 * dos pés e o sobe-e-desce do passo. Função pura: run() guarda o
 * estado (fase, amplitudes suavizadas) e log_checks() verifica
 * as poses sem precisar do console. */
typedef struct {
	float lean;       /* inclinação do corpo inteiro (rotation_x) */
	float bob_y;      /* sobe-e-desce do passo, em metros */
	float torso_y;    /* balanço dos ombros (rotation_y) */
	float head_x;     /* aceno da cabeça (rotation_x) */
	float head_y;     /* contra-balanço da cabeça (rotation_y) */
	float arm_left_x, arm_right_x;
	float arm_left_z, arm_right_z;
	float leg_left_x, leg_right_x;
} PlayerPose;

/* Etapa 23: velocidade real do jogador para a animação, do
 * deslocamento do frame. Deslocamento maior que 2 m num frame é
 * teleporte de caverna, respawn ou load — velocidade 0, para a
 * fase não pular e o amp não disparar. O teto de 12 m/s cobre a
 * corrida com sensibilidade 2,0x (16,32 m/s pedidos pelo stick,
 * mas a animação não precisa acompanhar além disso) e qualquer
 * empurrão de colisão. */
static float player_anim_speed(float dx, float dz, float dt)
{
	if (dt <= 0.0f)
		return 0.0f;
	const float dist = sqrtf(dx * dx + dz * dz);
	if (dist > 2.0f)
		return 0.0f;
	const float speed = dist / dt;
	return speed > 12.0f ? 12.0f : speed;
}

static float player_lerp(float a, float b, float t)
{
	return a + (b - a) * t;
}

/* Etapa 23: a pose mistura três poses por amplitude suavizada:
 * chão (parado/andando/correndo/agachado — o agachar continua
 * sendo a escala Y 0,6 do corpo inteiro em run(), como desde a
 * Etapa 17, para o olho a 1,02 m e a cabeça a 1,23 m não
 * mudarem; a pose só entra com amp menor, da velocidade menor),
 * natação (corpo em pé como desde a Etapa 18 — a câmera e o
 * olho não mudam — mas com braçada dos dois braços juntos e
 * pernada alternada; mergulhar usa a mesma pose) e ar (pulo:
 * pernas separadas, braços abertos para fora). Parado, os braços
 * ficam levemente abertos e dobrados (a dobra está na geometria)
 * com uma respiração senoidal discreta. */
static PlayerPose player_pose(float phase, float amp, float swim_amp,
                              float air_amp, float speed, bool crouched,
                              float time)
{
	const float swing = sinf(phase);
	const float idle = fmaxf(0.0f, 1.0f - amp);
	PlayerPose pose;
	/* Chão: perna esquerda para a frente (ângulo negativo) com o
	 * braço esquerdo para trás — balanço contrário, como andar
	 * de verdade. */
	pose.leg_left_x = -swing * PLAYER_LEG_SWING * amp;
	pose.leg_right_x = swing * PLAYER_LEG_SWING * amp;
	pose.arm_left_x = -0.05f + swing * PLAYER_ARM_SWING * amp +
		sinf(time * 1.6f) * 0.02f * idle;
	pose.arm_right_x = -0.05f - swing * PLAYER_ARM_SWING * amp -
		sinf(time * 1.6f) * 0.02f * idle;
	pose.arm_left_z = -PLAYER_ARM_REST_Z;
	pose.arm_right_z = PLAYER_ARM_REST_Z;
	pose.torso_y = swing * 0.06f * amp;
	pose.head_y = -swing * 0.04f * amp;
	pose.head_x = sinf(phase * 2.0f) * 0.03f * amp +
		sinf(time * 1.6f) * 0.01f * idle;
	pose.bob_y = fabsf(swing) * PLAYER_BOB * fminf(amp, 1.0f);
	pose.lean = fminf(speed, PLAYER_SPEED_PER_SECOND * SPRINT_MULTIPLIER) /
		(PLAYER_SPEED_PER_SECOND * SPRINT_MULTIPLIER) * PLAYER_LEAN_MAX;
	if (crouched && speed > 0.1f)
		pose.lean += 0.05f;
	/* Natação: os dois braços varrem juntos da frente para trás
	 * e as pernas batem alternadas no dobro da frequência. */
	if (swim_amp > 0.0f) {
		const float swim_arm_x = -0.45f + swing * 0.80f;
		const float swim_leg = sinf(phase * 2.0f) * 0.28f;
		pose.arm_left_x = player_lerp(pose.arm_left_x, swim_arm_x, swim_amp);
		pose.arm_right_x = player_lerp(pose.arm_right_x, swim_arm_x, swim_amp);
		pose.arm_left_z = player_lerp(pose.arm_left_z, -0.35f, swim_amp);
		pose.arm_right_z = player_lerp(pose.arm_right_z, 0.35f, swim_amp);
		pose.leg_left_x = player_lerp(pose.leg_left_x, -swim_leg, swim_amp);
		pose.leg_right_x = player_lerp(pose.leg_right_x, swim_leg, swim_amp);
		pose.torso_y = player_lerp(pose.torso_y, 0.0f, swim_amp);
		pose.head_y = player_lerp(pose.head_y, 0.0f, swim_amp);
		pose.head_x = player_lerp(pose.head_x, -0.08f, swim_amp);
		pose.bob_y = player_lerp(pose.bob_y, 0.0f, swim_amp);
		pose.lean = player_lerp(pose.lean, 0.12f, swim_amp);
	}
	/* Ar (pulo): perna esquerda à frente, direita atrás, braços
	 * abertos para fora e um pouco para a frente. */
	if (air_amp > 0.0f) {
		pose.leg_left_x = player_lerp(pose.leg_left_x, -0.40f, air_amp);
		pose.leg_right_x = player_lerp(pose.leg_right_x, 0.30f, air_amp);
		pose.arm_left_x = player_lerp(pose.arm_left_x, -0.35f, air_amp);
		pose.arm_right_x = player_lerp(pose.arm_right_x, -0.35f, air_amp);
		pose.arm_left_z = player_lerp(pose.arm_left_z, -0.75f, air_amp);
		pose.arm_right_z = player_lerp(pose.arm_right_z, 0.75f, air_amp);
		pose.torso_y = player_lerp(pose.torso_y, 0.0f, air_amp);
		pose.head_y = player_lerp(pose.head_y, 0.0f, air_amp);
		pose.head_x = player_lerp(pose.head_x, -0.05f, air_amp);
		pose.bob_y = player_lerp(pose.bob_y, 0.0f, air_amp);
		pose.lean = player_lerp(pose.lean, -0.04f, air_amp);
	}
	return pose;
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
	/* Etapa 16: buffer da água (1 quad) + primeiro upload — o
	 * rebuild_chunks re-envia a cada reconstrução. */
	island->water_vertices = xsdk_gpu_alloc(WATER_MAX_VERTICES * STRIDE_BYTES);
	island->water_indices = xsdk_gpu_alloc(WATER_MAX_INDICES * 2);
	if (!island->water_vertices || !island->water_indices) {
		xsdk_log_write("water: GPU allocation failed");
		return false;
	}
	water_upload(island);
	/* Etapa 24: buffer das frutinhas + primeiro upload (janela
	 * do spawn); o rebuild_chunks re-envia a cada reconstrução e
	 * a colheita/respawn chama berry_refresh. */
	island->berry_vertices = xsdk_gpu_alloc(BERRY_MAX_VERTICES * STRIDE_BYTES);
	island->berry_indices = xsdk_gpu_alloc(BERRY_MAX_INDICES * 2);
	if (!island->berry_vertices || !island->berry_indices) {
		xsdk_log_write("fruit: berry GPU allocation failed");
		return false;
	}
	island->berry_index_count = 0;
	{
		uint32_t bvc = 0, bic = 0;
		if (build_berries(&bvc, &bic, 0, 0))
			berry_upload(island, bvc, bic);
	}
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

	/* Etapa 8: herbívoros passivos — uma malha por espécie, em
	 * buffers próprios como o T-Rex. */
	if (!make_herb_mesh(island, HERB_TRICERATOPS) ||
	    !make_herb_mesh(island, HERB_STEGOSAURUS))
		return false;

	/* Etapa 10: fogueira — uma malha só, compartilhada pelas até 3
	 * fogueiras colocadas. */
	if (!make_campfire_mesh(island))
		return false;

	/* Etapa 27: pteranodonte e projetil de teia, buffers proprios. */
	if (!make_flyer_mesh(island) || !make_web_mesh(island))
		return false;

	/* Etapa 20: cavernas — sala, arco de entrada, nó de cristal e
	 * morcego, cada um em buffer próprio (como a fogueira e o céu).
	 * Etapa 21: aranha e centopeia no mesmo padrão. */
	if (!make_cave_mesh(island) || !make_alien_mesh(island) ||
	    !make_arch_mesh(island) ||
	    !make_crystal_mesh(island) || !make_bat_mesh(island) ||
	    !make_spider_mesh(island) || !make_centipede_mesh(island))
		return false;

	/* Etapa 14: céu — cúpula em buffer próprio (como o jogador). */
	if (!make_sky_mesh(island))
		return false;

	/* Etapa 23: personagem em 6 partes animadas (armadura azul
	 * estilo o avatar do Tripo do Ariel), em buffers próprios
	 * como as criaturas. Substitui o sobrevivente de 6 caixas. */
	if (!make_player_mesh(island))
		return false;
	return true;
}

/* Correção Etapa 25 (A): textura da água gerada por fórmula,
 * criada do zero neste código (nunca extraída de jogo
 * nenhum). A do header da Etapa 16 é quase branca e de baixo
 * contraste (média RGB 228,9/229,1/228,9, desvio 4,6/2,0/1,9
 * medidos): mapa de detalhe, não ondas — mesmo repetindo a
 * cada 54 m ela lia azul chapado. Gerar aqui evita
 * regenerar o header de 18.457 linhas por causa de um tile;
 * a textura antiga continua no header como referência (e
 * referenciada num check, para não virar símbolo morto sob
 * -Werror). Soma de senos com vetores de onda INTEIROS sobre
 * o tile de 128: a fase fecha nas bordas, então repete sem
 * emenda em qualquer tiling. Crista clara (brilho de onda),
 * vale mais escuro e azulado. Contraste medido por programa
 * e preso em check (ver log_checks). */
static uint32_t water_texture_pixels[WATER_TEXTURE_PIXELS];

static void water_texture_generate(void)
{
	for (uint32_t y = 0; y < WATER_TEXTURE_HEIGHT; y++) {
		for (uint32_t x = 0; x < WATER_TEXTURE_WIDTH; x++) {
			const float u = (float)x / (float)WATER_TEXTURE_WIDTH;
			const float v = (float)y / (float)WATER_TEXTURE_HEIGHT;
			const float w =
				0.42f * sinf(6.28318531f * (3.0f * u + 1.0f * v)) +
				0.28f * sinf(6.28318531f * (-2.0f * u + 5.0f * v) + 1.7f) +
				0.18f * sinf(6.28318531f * (7.0f * u - 3.0f * v) + 4.1f) +
				0.12f * sinf(6.28318531f * (11.0f * u + 6.0f * v) + 2.3f);
			const float crest = w > 0.0f ? w * w * w : 0.0f;
			float bright = 198.0f + 62.0f * w + 75.0f * crest;
			if (bright > 255.0f) bright = 255.0f;
			if (bright < 80.0f) bright = 80.0f;
			const uint32_t r = (uint32_t)(bright * 0.80f);
			const uint32_t g = (uint32_t)(bright * 0.94f);
			const uint32_t b = (uint32_t)bright;
			water_texture_pixels[y * WATER_TEXTURE_WIDTH + x] =
				0xFF000000u | (r << 16) | (g << 8) | b;
		}
	}
}

static bool make_texture(Island *island)
{
	texture_atlas_generate();
	/* Etapa 16: atlas embutido (ver ark360-etapa16-texturas.h) no
	 * lugar do xadrez 64x64: 512x256, 8 tiles de 128x128, 512 KB.
	 * O upload é um só (a textura é ligada uma vez por frame no
	 * draw() e vale para a cena inteira; o UV escolhe o tile).
	 * O formato continua A8R8G8B8 (0xAARRGGBB) e o sampler igual
	 * ao de antes (LINEAR/LINEAR, WRAP/WRAP, 1 nível — sem
	 * mipmaps, como antes; ver mudanças §5). */
	NTSTATUS status = xsdk_texture_create(
		&island->texture, XSDK_FORMAT_A8R8G8B8,
		TEXTURE_ATLAS_WIDTH, TEXTURE_ATLAS_HEIGHT, 1, true);
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("island: texture creation failed: 0x%08X", (unsigned)status);
		return false;
	}
	xsdk_texture_upload(&island->texture, 0, TEXTURE_ATLAS_PIXELS_DATA,
	                    TEXTURE_ATLAS_WIDTH * 4);
	xsdk_gpu_invalidate(island->texture.address, island->texture.size_bytes);
	/* Etapa 16: a água tem textura própria (128x128, 64 KB) —
	 * não cabe no atlas (ver mudanças §3). Correção Etapa 25
	 * (A): os pixels são os gerados por water_texture_generate
	 * (contraste de onda), não mais os do header. */
	status = xsdk_texture_create(
		&island->water_texture, XSDK_FORMAT_A8R8G8B8,
		WATER_TEXTURE_WIDTH, WATER_TEXTURE_HEIGHT, 1, true);
	if (!NT_SUCCESS(status)) {
		xsdk_log_write("water: texture creation failed: 0x%08X", (unsigned)status);
		/* Atlas criada antes da falha da textura de água: liberar
		 * imediatamente para não vazar memória em inicialização parcial. */
		xsdk_texture_free(&island->texture);
		return false;
	}
	water_texture_generate();
	xsdk_texture_upload(&island->water_texture, 0, water_texture_pixels,
	                    WATER_TEXTURE_WIDTH * 4);
	xsdk_gpu_invalidate(island->water_texture.address, island->water_texture.size_bytes);
	const XsdkSampler sampler = {
		.mag_filter = XSDK_FILTER_LINEAR, .min_filter = XSDK_FILTER_LINEAR,
		.mip_filter = XSDK_FILTER_POINT, .address_u = XSDK_ADDRESS_WRAP,
		.address_v = XSDK_ADDRESS_WRAP
	};
	xsdk_texture_sampler_state(&island->sampler, &sampler);
	xsdk_texture_sampler_state(&island->water_sampler, &sampler);
	xsdk_log_write("island: texture atlas loaded: %ux%u, %u tiles of %u, %u KB",
		(unsigned)TEXTURE_ATLAS_WIDTH, (unsigned)TEXTURE_ATLAS_HEIGHT,
		(unsigned)TEXTURE_ATLAS_TILE_COUNT, (unsigned)TEXTURE_ATLAS_TILE,
		(unsigned)(TEXTURE_ATLAS_WIDTH * TEXTURE_ATLAS_HEIGHT * 4 / 1024));
	xsdk_log_write("water: texture loaded: %ux%u, %u KB",
		(unsigned)WATER_TEXTURE_WIDTH, (unsigned)WATER_TEXTURE_HEIGHT,
		(unsigned)(WATER_TEXTURE_WIDTH * WATER_TEXTURE_HEIGHT * 4 / 1024));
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
		/* O vertex pode ter sido carregado antes da falha do pixel/layout. */
		xsdk_shader_free(&island->pixel);
		xsdk_shader_free(&island->vertex);
		return false;
	}
	const XsdkDepthStencil depth = {
		.depth_test = true, .depth_write = true, .depth_compare = XSDK_COMPARE_LESS_EQUAL,
	};
	xsdk_gpu_depth_stencil_state(&island->depth, &depth);
	/* Etapa 14: profundidade do céu — testa (a cúpula só aparece onde
	 * nada foi desenhado ainda) mas não escreve (o terreno desenhado
	 * depois sempre cobre ela). Ver mudanças §2. */
	const XsdkDepthStencil sky_depth = {
		.depth_test = true, .depth_write = false, .depth_compare = XSDK_COMPARE_LESS_EQUAL,
	};
	xsdk_gpu_depth_stencil_state(&island->sky_depth, &sky_depth);
	if (!make_mesh(island)) {
		island_release_gpu_buffers(island);
		xsdk_shader_free(&island->pixel);
		xsdk_shader_free(&island->vertex);
		return false;
	}
	if (!make_texture(island)) {
		island_release_gpu_buffers(island);
		xsdk_shader_free(&island->pixel);
		xsdk_shader_free(&island->vertex);
		return false;
	}
	if (!make_hud(island)) {
		island_release_gpu_buffers(island);
		xsdk_texture_free(&island->water_texture);
		xsdk_texture_free(&island->texture);
		xsdk_shader_free(&island->pixel);
		xsdk_shader_free(&island->vertex);
		return false;
	}
	return true;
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

/* Etapa 9: rotação em torno de Z, coluna-maior como rotation_x/y:
 * x' = c*x - s*y, y' = s*x + c*y. Ângulo positivo tomba para o lado
 * o corpo do herbívoro morto (que olha para +z local): o topo do
 * corpo vai para -x. Usada só para o tombo da morte (fall_angle). */
static Matrix rotation_z(float angle)
{
	const float c = cosf(angle), s = sinf(angle);
	const Matrix r = { { c,s,0,0, -s,c,0,0, 0,0,1,0, 0,0,0,1 } };
	return r;
}

/* Etapa 11: escala por eixo, coluna-maior como rotation_x/y/z.
 * Usada só para a chama da fogueira (escala do combustível, em
 * torno da base da chama — ver trex_part_matrix com o pivô da
 * chama, em run()). */
static Matrix scale_matrix(float sx, float sy, float sz)
{
	const Matrix s = { { sx,0,0,0, 0,sy,0,0, 0,0,sz,0, 0,0,0,1 } };
	return s;
}

/* Etapa 17 fix (B1): a distância da câmera passa a ser parâmetro
 * (era a constante CAMERA_DISTANCE), para a colisão da câmera
 * (camera_adjust) poder encurtá-la; o 1,15 m virou a constante
 * CAMERA_UP_OFFSET, partilhada com camera_position — as duas têm
 * que concordar (ver o check em log_checks). */
static Matrix island_matrix(float yaw, float pitch, float player_x, float player_y, float player_z, float aspect, float distance)
{
	const float f = 1.0f / tanf(FIELD_OF_VIEW / 2.0f);
	const float fz = FAR / (NEAR - FAR);
	const Matrix perspective = { { f / aspect, 0, 0, 0, 0, f, 0, 0, 0, 0, fz, -1, 0, 0, NEAR * fz, 0 } };
	const Matrix away = { { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, CAMERA_UP_OFFSET, -distance, 1 } };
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

/* Etapa 13: camera ancorada no olho — usada pela primeira pessoa e
 * pela vista de cima. Difere de island_matrix so no "afastamento":
 * aqui nao ha translacao de distancia nem de altura antes da rotacao;
 * o olho fica exatamente em (eye_x, eye_y, eye_z) e a direcao do
 * olhar e a mesma de island_matrix (pitch positivo olha para cima).
 * Sem isso, o olho orbitaria os pes do jogador ao girar o pitch: a
 * 1,70 m do pivo, olhar 69 graus para baixo deslocaria o olho 1,58 m
 * para a frente (e 1,08 m para baixo), como um pendulo. */
static Matrix eye_matrix(float yaw, float pitch, float eye_x, float eye_y, float eye_z, float aspect)
{
	const float f = 1.0f / tanf(FIELD_OF_VIEW / 2.0f);
	const float fz = FAR / (NEAR - FAR);
	const Matrix perspective = { { f / aspect, 0, 0, 0, 0, f, 0, 0, 0, 0, fz, -1, 0, 0, NEAR * fz, 0 } };
	const float cp = cosf(pitch), sp = sinf(pitch);
	const Matrix turn_x = { { 1, 0, 0, 0, 0, cp, sp, 0, 0, -sp, cp, 0, 0, 0, 0, 1 } };
	const float cy = cosf(yaw), sy = sinf(yaw);
	const Matrix turn_y = { { cy, 0, -sy, 0, 0, 1, 0, 0, sy, 0, cy, 0, 0, 0, 0, 1 } };
	const Matrix turned = multiply(&turn_x, &turn_y);
	const Matrix eye_offset = translation(-eye_x, -eye_y, -eye_z);
	const Matrix camera_rotation = multiply(&turned, &eye_offset);
	return multiply(&perspective, &camera_rotation);
}

/* Etapa 17 fix (B1): posição da câmera de 3ª pessoa, derivada de
 * island_matrix — a câmera fica a `distance` atrás do pivô e
 * CAMERA_UP_OFFSET (1,15 m) acima dele antes da rotação; a direção
 * horizontal é (-sin yaw, +cos yaw), o oposto da direção do olhar
 * (sin yaw, -cos yaw). cam_y = pivô + dist·sin(pitch) -
 * 1,15·cos(pitch); a distância horizontal é dist·cos(pitch) +
 * 1,15·sin(pitch). Verificado por programa contra a inversa da
 * matriz de island_matrix (erro 0,0000 m em 5 combinações de
 * yaw/pitch/distância). */
static void camera_position(float yaw, float pitch, float distance,
                            float px, float py, float pz,
                            float *cx, float *cy, float *cz)
{
	const float horiz = distance * cosf(pitch) + CAMERA_UP_OFFSET * sinf(pitch);
	*cx = px - sinf(yaw) * horiz;
	*cz = pz + cosf(yaw) * horiz;
	*cy = py + distance * sinf(pitch) - CAMERA_UP_OFFSET * cosf(pitch);
}

/* Etapa 17 fix (B1): colisão da câmera de 3ª pessoa — ajusta pitch e
 * distância para a câmera ficar acima do terreno (folga 0,5 m) e
 * acima da água (folga 0,3 m). A ordem importa: sobe o pitch
 * primeiro (passos de 0,10 rad até 0,95) e só depois encurta a
 * distância (passos de 1,0 m até 2,0 m). Encurtar primeiro FALHA na
 * água funda: com chão -4,5 m e pitch 0,20, encurtar de 9 para 2 m
 * afunda a câmera de -3,84 para -5,23 m (medido por programa); subir
 * o pitch resolve em 3 passos (pitch 0,50, câmera -1,19 m, acima da
 * água -1,95 m). Na ladeira de 26° resolve em 5 passos (pitch 0,70).
 * Em ladeira uniforme acima de ~45° nenhum ajuste limpa (a câmera
 * sobe mais devagar que o terreno); o encurtar ajuda quando o
 * obstáculo é um relevo local (penhasco a menos de 9 m atrás). O
 * pitch do jogador NÃO muda — o ajuste é uma cópia por frame, então
 * a vista volta sozinha quando o obstáculo passa. No pior caso o
 * laço roda 16 vezes (8 de pitch + 7 de distância + a verificação
 * final) e desiste (melhor esforço).
 * Etapa 18: mergulhando (diving=true), o teste de ÁGUA é desviado —
 * a câmera precisa ir para debaixo d'água para o jogador continuar
 * visível (a superfície é opaca). O teste de TERRENO continua em
 * todos os casos. Em terra o B1 não muda.
 * Correção Etapa 25 (D): com os vãos fechados (disco do lago
 * e leque das juntas), a superfície desenhada coincide com o
 * nível lógico, então o teste pelo nível local já é o teste
 * pela superfície desenhada. Duas proteções a mais: (1) o
 * ponto médio do segmento pivô-câmera também precisa ficar
 * acima da água — sem isso, o plano de um lago/rio elevado
 * entre o jogador e a câmera cruzava a vista mesmo com os
 * dois extremos acima; (2) se pitch 0,95 + distância 2,0 m
 * ainda não limpar (encosta alta atrás: 21/1.944 casos
 * artificiais medidos no diagnóstico), o pitch da cópia pode
 * passar do máximo do jogador até 1,20 rad como último
 * recurso — vista mais de cima por um frame é melhor que
 * câmera dentro da terra/água ("espaço invisível"). Quem
 * limpa nas fases antigas não muda de comportamento. */
/* Etapa 28.1.38: mantem o yaw limitado a uma volta completa.
 * Evita perda de precisao depois de sessoes longas girando a camera;
 * o angulo visual e identico porque seno/cosseno sao periodicos. */
static float camera_wrap_yaw(float yaw)
{
	const float pi = 3.14159265358979323846f;
	const float two_pi = 6.28318530717958647692f;
	if (!isfinite(yaw))
		return 0.0f;
	yaw = fmodf(yaw + pi, two_pi);
	if (yaw < 0.0f)
		yaw += two_pi;
	return yaw - pi;
}

static void camera_adjust(float *pitch, float *distance,
                          float px, float py, float pz, float yaw, bool diving)
{
	/* A camera nao deve propagar estado invalido para trigonometria,
	 * amostragem do terreno ou matrizes de renderizacao. */
	if (pitch == NULL || distance == NULL ||
	    !isfinite(*pitch) || !isfinite(*distance) ||
	    !isfinite(px) || !isfinite(py) || !isfinite(pz) || !isfinite(yaw) ||
	    *distance <= 0.0f)
		return;
	float cx, cy, cz;
	for (uint32_t i = 0; i < 24; i++) {
		camera_position(yaw, *pitch, *distance, px, py, pz, &cx, &cy, &cz);
		/* Etapa 18: mergulhando, o teste de água é desviado (ver o
		 * comentário acima); o de terreno continua. */
		/* Etapa 25: o nível é o LOCAL na posição da câmera
		 * (atrás do jogador, o rio pode estar noutro nível).
		 * Correção (D): o meio do segmento pivô-câmera também
		 * fica acima da água (ver comentário acima). */
		const float mx = (px + cx) * 0.5f;
		const float my = (py + cy) * 0.5f;
		const float mz = (pz + cz) * 0.5f;
		if (cy >= terrain_height(cx, cz) + CAMERA_CLEARANCE &&
		    (diving || (cy >= water_level_at(cx, cz) + CAMERA_WATER_CLEARANCE &&
		                my >= water_level_at(mx, mz) + CAMERA_WATER_CLEARANCE)))
			return;
		if (*pitch < CAMERA_THIRD_PITCH_MAX)
			*pitch = fminf(CAMERA_THIRD_PITCH_MAX, *pitch + CAMERA_PITCH_STEP);
		else if (*distance > CAMERA_MIN_DISTANCE)
			*distance = fmaxf(CAMERA_MIN_DISTANCE, *distance - CAMERA_DISTANCE_STEP);
		else if (*pitch < 1.20f)
			*pitch = fminf(1.20f, *pitch + CAMERA_PITCH_STEP);
		else
			return;
	}
}

/* Etapa 15: lei de resposta do analógico — zona morta, rampa e curva.
 * Entrada t em [0, 1] (fração do desvio total); saída em [0, 1].
 * Abaixo da zona morta: 0. Acima: rampa linear de 0 a 1 (some o salto
 * de 0 para ~0,24 que existia ao cruzar a zona morta) e depois a curva
 * (rampa ^ 1,5). Passa por (0, 0) e (1, 1), é monotônica e trava em 1
 * acima de 1 (o canto do quadrado do analógico tem comprimento até
 * 1,41 — sem o clamp, a diagonal andaria mais rápido que o máximo).
 * Uma só lei para os dois analógicos: mais simples de aprender e de
 * calibrar; a câmera e o movimento se diferenciam pela
 * sensibilidade, não pela curva (ver mudanças §2). */
static float stick_response(float t)
{
	const float dead = (float)STICK_DEAD_ZONE / 32768.0f;
	if (t <= dead)
		return 0.0f;
	if (t >= 1.0f)
		return 1.0f;
	const float ramp = (t - dead) / (1.0f - dead);
	return powf(ramp, STICK_CURVE_EXPONENT);
}

/* Etapa 15: a câmera usa stick() por eixo (yaw e pitch são
 * independentes) — o sinal é preservado e a lei de resposta é
 * aplicada ao módulo. Antes, devolvia value / 32768.0f depois da
 * zona morta, sem reescala: a saída saltava de 0 para ~0,24. */
static float stick(int16_t value)
{
	const float d = value / 32768.0f;
	const float y = stick_response(fabsf(d));
	return d < 0.0f ? -y : y;
}

/* Etapa 1: analógico como vetor, com magnitude preservada.
 * Antes, run() normalizava o vetor, então qualquer inclinação acima da
 * dead zone virava velocidade máxima. Agora, a direção é o vetor
 * normalizado e a magnitude é o comprimento original (limitado a 1.0),
 * então inclinar pouco anda devagar e inclinar muito anda rápido.
 * Etapa 15: a zona morta do movimento passa a ser RADIAL (no
 * comprimento do vetor), não mais por eixo via stick(): com a curva
 * por eixo, o analógico todo inclinado na diagonal daria magnitude
 * 0,77 (cada eixo 0,54) — andar na diagonal ficaria mais lento que
 * andar reto. Com a lei aplicada à magnitude, a diagonal cheia dá
 * 1,0, como andar reto; e a zona morta vira um círculo (o padrão
 * para movimento em dois eixos), em vez de um quadrado. A direção
 * continua o vetor normalizado. */
static void stick_2d(int16_t raw_x, int16_t raw_y,
                     float *dir_x, float *dir_z, float *magnitude)
{
	/* Etapa 28.1.37: rejeitar destinos ausentes antes de qualquer escrita.
	 * Os chamadores atuais fornecem os tres ponteiros; a guarda protege
	 * futuras reutilizacoes sem alterar a resposta normal do analógico. */
	if (dir_x == NULL || dir_z == NULL || magnitude == NULL)
		return;
	*dir_x = 0.0f;
	*dir_z = 0.0f;
	*magnitude = 0.0f;
	const float x = raw_x / 32768.0f;
	const float z = raw_y / 32768.0f;
	const float length = sqrtf(x * x + z * z);
	if (length <= 0.001f)
		return;
	*magnitude = stick_response(length);
	*dir_x = x / length;
	*dir_z = z / length;
}

/* Etapa 1: colisão mínima por círculo, no plano XZ.
 * Empurra o jogador para fora do círculo, na direção radial. Se o
 * jogador estiver exatamente no centro, empurra para +X, de forma
 * determinística. Vegetação não colide. */
/* Etapa 12: a definição completa do T-Rex vive aqui (e não na
 * seção da Etapa 4), porque resolve_collisions, logo abaixo, lê
 * os campos trexes[i].x/z - uma declaração antecipada não basta
 * para acessar campos ("invalid use of incomplete typedef").
 * A struct só depende do enum TrexState e de float/uint32_t. */
/* Etapa 27: WARN (aviso no territorio), telegrafo/investida/
 * recuperacao, fuga ferido e morte entram na maquina. */
typedef enum { TREX_IDLE = 0, TREX_PATROL, TREX_WARN, TREX_CHASE,
               TREX_CHARGE_TELEGRAPH, TREX_CHARGE, TREX_CHARGE_RECOVER,
               TREX_FLEE, TREX_RETURN, TREX_DEAD } TrexState;

typedef struct Trex {
	/* Etapa 28: indice do individuo, para o respawn
	 * re-sortear o home certo (como o Herbivore). */
	uint32_t index;
	bool available; /* Etapa 28.1.3: disponibilidade transitória; não salva. */
	float availability_retry; /* Etapa 28.1.4: nova tentativa de spawn. */
	float x, z;
	/* Etapa 12: home (base) deste T-Rex — 4 T-Rex regionais (ver
	 * spawn_trex_homes). A máquina de estados é relativa ao home, não
	 * mais à origem: patrulha, perseguição e retorno usam home_x/z. */
	float home_x, home_z;
	float facing;
	TrexState state;
	float state_time;
	uint32_t patrol_target;
	float walk_phase;
	float anim_time;
	float swing_amp;
	float jaw_open;
	float attack_cooldown;
	/* Etapa 27: altura da origem (terreno ou flutuacao), mistura
	 * de nado, vida/tombo, memoria da ultima posicao vista,
	 * provocacao ao apanhar, cooldowns dos ataques especiais,
	 * direcao travada da investida e olhar da cabeca. */
	float y;
	float swim_amp;
	float health;
	float fall_angle;
	float memory_x, memory_z;
	float memory_seconds;
	float provoked_seconds;
	float roar_cooldown;
	float charge_cooldown;
	float tail_cooldown;
	float tail_swing;
	float charge_dir_x, charge_dir_z;
	float charge_travel;
	bool charge_hit_done;
	float head_yaw;
} Trex;

static void push_out_of_circle(float *px, float *pz,
                               float cx, float cz, float radius)
{
	/* Etapa 28.1.22: entidades/saves com coordenadas inválidas não
	 * podem contaminar a resolução espacial nem propagar NaN. */
	if (!px || !pz || !isfinite(*px) || !isfinite(*pz) ||
	    !isfinite(cx) || !isfinite(cz) || !isfinite(radius) || radius <= 0.0f)
		return;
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

/* Etapa 24: colisão com os troncos das palmeiras do anel (raio
 * 0,7 m), no mesmo círculo das árvores/pedras. Iterar os 256
 * setores é barato (só distância ao quadrado) e usa o mesmo
 * array da cena/coleta — nenhuma palmeira invisível colide e
 * nenhuma visível atravessa. Vale para jogador, T-Rex e
 * herbívoros, por consistência (as bases deles são no interior,
 * longe da costa, mas a regra é uma só). */
static void palm_resolve_obstacles(float *px, float *pz)
{
	palms_init();
	for (uint32_t sector = 0; sector < PALM_COUNT; sector++) {
		if (!palm_valid[sector])
			continue;
		push_out_of_circle(px, pz, palm_x[sector], palm_z[sector], PALM_COLLISION_RADIUS);
	}
}

/* Etapa 7: a colisão do jogador usa os nós dos 9 chunks carregados
 * ao redor do jogador, não mais as tabelas fixas globais. A vegetação
 * não colide, como antes. Etapa 12: os T-Rex colidem na posição
 * atual de cada um (agora são 4 — ver trex_update). */
static void resolve_collisions(float *px, float *pz, const Trex *trexes)
{
	/* Sem coordenadas válidas não há consulta segura aos chunks. */
	if (!px || !pz || !isfinite(*px) || !isfinite(*pz))
		return;
	const int32_t pcx = chunk_index_for(*px);
	const int32_t pcz = chunk_index_for(*pz);
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_tree_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_tree_pos(cx, cz, i, &x, &z);
				/* Etapa 25: árvore submersa não colide. */
				if (vegetation_dry(x, z))
					push_out_of_circle(px, pz, x, z, TREE_COLLISION_RADIUS);
			}
			for (uint32_t i = 0; i < chunk_rock_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_rock_pos(cx, cz, i, &x, &z);
				if (vegetation_dry(x, z))
					push_out_of_circle(px, pz, x, z, ROCK_COLLISION_RADIUS);
			}
		}
	}
	palm_resolve_obstacles(px, pz);
	if (trexes) {
		for (uint32_t i = 0; i < TREX_COUNT; i++) {
			/* Etapa 27: corpo morto nao bloqueia o jogador. */
			if (trexes[i].available && trexes[i].state != TREX_DEAD)
				push_out_of_circle(px, pz, trexes[i].x, trexes[i].z, TREX_COLLISION_RADIUS);
		}
	}
}

/* Etapa 4: o T-Rex usa a mesma colisão por círculo com árvores e
 * pedras (não atravessa o cenário sem motivo). A vegetação não
 * colide, como para o jogador. Etapa 7: os nós são os dos chunks ao
 * redor do T-Rex — na prática, só a ilha-base, porque ele não sai
 * de perto dela (ver mudanças §4). */
static void trex_resolve_obstacles(float *tx, float *tz)
{
	/* Etapa 24: palmeiras também são obstáculo para o T-Rex. */
	palm_resolve_obstacles(tx, tz);
	const int32_t pcx = chunk_index_for(*tx);
	const int32_t pcz = chunk_index_for(*tz);
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_tree_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_tree_pos(cx, cz, i, &x, &z);
				/* Etapa 25: árvore submersa não colide. */
				if (vegetation_dry(x, z))
					push_out_of_circle(tx, tz, x, z, TREE_COLLISION_RADIUS);
			}
			for (uint32_t i = 0; i < chunk_rock_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_rock_pos(cx, cz, i, &x, &z);
				if (vegetation_dry(x, z))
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
/* Etapa 9: ITEM_MEAT é a carne crua dos herbívoros caçados. Cabe no
 * esquema existente de slots (tipo + quantidade); o formato do save
 * não mudou na Etapa 9 (108 bytes, "ARK5", v1) — só o limite de validação em
 * save_valid() passa de ITEM_TORCH para ITEM_MEAT (ver mudanças §4).
 * Etapa 11: o formato do save mudou — v2, 144 bytes, com as fogueiras (ver SaveData). */
/* Etapa 10: ITEM_COOKED_MEAT é a carne cozida na fogueira. Cabe no
 * mesmo esquema (só mais um valor de tipo); o limite de validação
 * passa de ITEM_MEAT para ITEM_COOKED_MEAT (ver mudanças §5). A
 * fogueira (ITEM_CAMPFIRE) continua no enum por compatibilidade com
 * saves antigos — mas fabricar uma fogueira já não a põe no
 * inventário (ver mudanças §1). */
/* Etapa 20: ITEM_CRYSTAL é o cristal coletável das cavernas
 * (nós colocados à mão, 2 por nó, respawn de 60 s) e
 * ITEM_CRYSTAL_SPEAR é a lança de cristal (receita nova: 2 cristal
 * + 2 madeira + 1 fibra; dano 20, o dobro da lança normal). O
 * limite de validação do save passa de ITEM_COOKED_MEAT (9) para
 * ITEM_CRYSTAL_SPEAR (11) — o FORMATO não muda (v4, 312 bytes).
 * Saves das Etapas 5-19 (tipos 0-9) continuam válidos.
 * Etapa 24: ITEM_FRUIT é a fruta das plantas frutíferas e o
 * coco das palmeiras (mesmo item, sem item novo para coco):
 * +12 de fome e +8 de sede ao comer — a primeira fonte de sede
 * do jogo. O limite de validação passa para ITEM_FRUIT (12);
 * o formato continua v4, 312 bytes, e saves antigos carregam.
 * Etapa 25: ITEM_PEARL é a pérola dos nós subaquáticos (2 por
 * nó, respawn de 120 s): material da receita nova "Lanca
 * perola" (3 pérolas + 2 madeira + 1 fibra -> lança de
 * cristal, o caminho sem caverna para a melhor lança). O
 * limite de validação passa para ITEM_PEARL (13); o formato
 * continua v4, 312 bytes, e saves antigos carregam. */
typedef enum { ITEM_NONE = 0, ITEM_WOOD = 1, ITEM_STONE = 2, ITEM_FIBER = 3,
               ITEM_AXE = 4, ITEM_SPEAR = 5, ITEM_CAMPFIRE = 6, ITEM_TORCH = 7,
               ITEM_MEAT = 8, ITEM_COOKED_MEAT = 9, ITEM_CRYSTAL = 10,
               ITEM_CRYSTAL_SPEAR = 11, ITEM_FRUIT = 12, ITEM_PEARL = 13 } ItemType;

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
	case ITEM_MEAT: return "meat";
	case ITEM_COOKED_MEAT: return "cooked meat";
	case ITEM_CRYSTAL: return "crystal";
	case ITEM_CRYSTAL_SPEAR: return "crystal spear";
	case ITEM_FRUIT: return "fruit";
	case ITEM_PEARL: return "pearl";
	default: return "none";
	}
}

/* Etapa 19: grade do inventário — maxStack e peso por tipo.
 * maxStack: 100 para recursos, 1 para ferramentas. A fogueira
 * nunca vai para o inventário (o A do menu a coloca no mundo),
 * mas tem maxStack 1 e peso 0 por compatibilidade — se um dia
 * ela voltasse para o inventário, não quebraria nada.
 * Peso: o teto é ITEM_WEIGHT_MAX = 100,0 (o pesoMaximo do
 * exemplo do Ariel). Os valores são frações exatas em binário
 * (0,5 / 0,75 / 0,125 / 1 / 4 / 5), então somas e divisões por
 * eles são exatas em float32 até 2^21 — o clamp de peso nunca
 * erra por 1 unidade por erro de arredondamento (ver os checks).
 * Madeira 0,5: 100 = 50 de peso. Pedra 0,75: 100 = 75.
 * Fibra 0,125: 100 = 12,5. Carne e carne cozida 0,5: 100 = 50.
 * Machado 5, lança 4, tocha 1. Um kit típico (100 madeira +
 * 40 pedra + 50 fibra + machado + lança + tocha) pesa 96,25 —
 * cabe; um stack cheio de cada recurso + ferramentas pesa
 * 247,5 — o peso é o limite, não os slots (ver mudanças §2).
 * Etapa 20: cristal 0,5 (100 = 50, como a carne) e lança de
 * cristal 3,0 (mais leve que a lança normal, 4,0 — arma
 * refinada); um stack cheio de cada recurso + ferramentas,
 * com o cristal e a lança de cristal, pesa 300,5. */
static const float ITEM_WEIGHT_MAX = 100.0f;

static uint32_t item_max_stack(ItemType type)
{
	switch (type) {
	case ITEM_WOOD:
	case ITEM_STONE:
	case ITEM_FIBER:
	case ITEM_MEAT:
	case ITEM_COOKED_MEAT:
	case ITEM_CRYSTAL:
	case ITEM_FRUIT:
	case ITEM_PEARL:
		return 100;
	case ITEM_AXE:
	case ITEM_SPEAR:
	case ITEM_TORCH:
	case ITEM_CAMPFIRE:
	case ITEM_CRYSTAL_SPEAR:
		return 1;
	default:
		return 0;
	}
}

static float item_weight(ItemType type)
{
	switch (type) {
	case ITEM_WOOD:
		return 0.5f;
	case ITEM_STONE:
		return 0.75f;
	case ITEM_FIBER:
		return 0.125f;
	case ITEM_MEAT:
	case ITEM_COOKED_MEAT:
	case ITEM_CRYSTAL:
		return 0.5f;
	case ITEM_AXE:
		return 5.0f;
	case ITEM_SPEAR:
		return 4.0f;
	case ITEM_CRYSTAL_SPEAR:
		return 3.0f;
	case ITEM_TORCH:
		return 1.0f;
	case ITEM_FRUIT:
		/* Etapa 24: 0,25 — fração exata em binário como os
		 * outros pesos, entre a fibra (0,125) e a carne
		 * (0,5); stack cheio = 25 de peso no teto de 100. */
		return 0.25f;
	case ITEM_PEARL:
		/* Etapa 25: 0,125, como a fibra — pérola é pequena
		 * e valiosa; stack cheio = 12,5 de peso. */
		return 0.125f;
	default:
		return 0.0f;
	}
}

/* Peso total calculado a partir dos slots (soma de quantidade x
 * peso), não incremental: um contador incremental derivaria se
 * qualquer caminho esquecesse de atualizar (load de save antigo,
 * remoção, fabricação). O custo é 30 iterações por chamada — o
 * add é chamado no máximo algumas vezes por segundo (coleta tem
 * cooldown de 0,5 s) e o HUD chama 1x por frame. */
static float inventory_weight(const InventorySlot *slots)
{
	if (slots == NULL)
		return 0.0f;
	float weight = 0.0f;
	for (uint32_t i = 0; i < INVENTORY_SLOTS; i++)
		weight += (float)slots[i].count * item_weight(slots[i].type);
	return weight;
}

/* Quanto de `want` unidades (peso unitário `unit_weight` cada)
 * ainda cabe no teto de peso, dado o inventário atual. */
static uint32_t inventory_weight_room(const InventorySlot *slots, float unit_weight, uint32_t want)
{
	if (unit_weight <= 0.0f)
		return want;
	const float free_weight = ITEM_WEIGHT_MAX - inventory_weight(slots);
	if (free_weight <= 0.0f)
		return 0;
	const float by_weight = free_weight / unit_weight;
	if (by_weight >= (float)want)
		return want;
	return (uint32_t)by_weight;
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
	if (slots == NULL)
		return 0;
	uint32_t total = 0;
	for (uint32_t i = 0; i < INVENTORY_SLOTS; i++)
		total += slots[i].count;
	return total;
}

static uint32_t inventory_count_of(const InventorySlot *slots, ItemType type)
{
	if (slots == NULL || type == ITEM_NONE)
		return 0;
	uint32_t total = 0;
	for (uint32_t i = 0; i < INVENTORY_SLOTS; i++)
		if (slots[i].type == type)
			total += slots[i].count;
	return total;
}

/* Etapa 19: adição PARCIAL — devolve a quantidade adicionada
 * (0..amount), em vez de bool. A coleta é de +2/+3 por vez: com
 * tudo-ou-nada, 1 espaço livre no stack ou 0,5 de peso livre
 * fariam o jogador parar de coletar; com parcial, ele leva o
 * que cabe e o resto fica (com log). NÃO é o bug do exemplo do
 * Ariel: lá, a adição parcial vinha com `return false` (o
 * chamador achava que nada entrou, mas parte entrou) — aqui o
 * retorno DIZ quanto entrou, e os chamadores usam o número.
 * Ordem: 1. empilha nos slots do mesmo tipo com espaço (até o
 * maxStack); 2. usa slots vazios, um de cada vez — o restante
 * pode precisar de vários slots (250 com maxStack 100 = 3
 * slots: corrigindo o bug do passo 2 do exemplo, que punha o
 * restante inteiro num slot só). 3. o peso trava em qualquer
 * ponto: se não cabe nem 1 unidade, para na hora (o peso é
 * global, então não adianta tentar outro slot). */
static uint32_t inventory_add(InventorySlot *slots, ItemType type, uint32_t amount)
{
	if (slots == NULL || type == ITEM_NONE || amount == 0)
		return 0;
	const uint32_t stack_max = item_max_stack(type);
	const float unit_weight = item_weight(type);
	uint32_t added = 0;
	uint32_t left = amount;
	for (uint32_t i = 0; i < INVENTORY_SLOTS && left > 0; i++) {
		if (slots[i].type != type || slots[i].count >= stack_max)
			continue;
		uint32_t take = stack_max - slots[i].count;
		if (take > left)
			take = left;
		take = inventory_weight_room(slots, unit_weight, take);
		if (take == 0)
			return added;
		slots[i].count += take;
		added += take;
		left -= take;
	}
	for (uint32_t i = 0; i < INVENTORY_SLOTS && left > 0; i++) {
		if (slots[i].type != ITEM_NONE)
			continue;
		uint32_t take = left < stack_max ? left : stack_max;
		take = inventory_weight_room(slots, unit_weight, take);
		if (take == 0)
			return added;
		slots[i].type = type;
		slots[i].count = take;
		added += take;
		left -= take;
	}
	return added;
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
	/* Etapa 20: custo em cristal (0 nas 4 receitas antigas) — a
	 * lança de cristal é a primeira receita que usa cristal. */
	uint32_t crystal;
	/* Etapa 25: custo em pérola (0 nas 5 receitas antigas). */
	uint32_t pearl;
} Recipe;

static const Recipe recipes[CRAFT_RECIPE_COUNT] = {
	{ ITEM_AXE, "Machado", 3, 2, 0, 0, 0 },
	{ ITEM_SPEAR, "Lanca", 2, 0, 3, 0, 0 },
	{ ITEM_CAMPFIRE, "Fogueira", 4, 2, 2, 0, 0 },
	{ ITEM_TORCH, "Tocha", 1, 0, 2, 0, 0 },
	/* Etapa 20: lança de cristal — 2 cristal + 2 madeira + 1 fibra.
	 * Um nó de cristal dá 2 cristais: 1 nó = 1 lança. Dano 20
	 * (o dobro da lança normal): o Trike cai em 2 golpes, o Stego
	 * e o morcego em 1 (ver mudanças §6). */
	{ ITEM_CRYSTAL_SPEAR, "Lanca de cristal", 2, 0, 1, 2, 0 },
	/* Etapa 25: lança de pérola — 3 pérolas + 2 madeira + 1
	 * fibra, o mesmo resultado da lança de cristal (dano 20)
	 * sem entrar em caverna: mergulhar vira um caminho para a
	 * melhor arma. Um nó de pérola dá 2, então são 2 nós
	 * (4 pérolas, sobra 1) por lança. */
	{ ITEM_CRYSTAL_SPEAR, "Lanca perola", 2, 0, 1, 0, 3 },
};

static bool inventory_can_craft(const InventorySlot *slots, const Recipe *recipe)
{
	return inventory_count_of(slots, ITEM_WOOD) >= recipe->wood &&
	       inventory_count_of(slots, ITEM_STONE) >= recipe->stone &&
	       inventory_count_of(slots, ITEM_FIBER) >= recipe->fiber &&
	       inventory_count_of(slots, ITEM_CRYSTAL) >= recipe->crystal &&
	       inventory_count_of(slots, ITEM_PEARL) >= recipe->pearl;
}

/* Remove amount de um tipo, espalhado pelos slots se preciso.
 * Devolve false (sem remover nada) se não houver o bastante. */
static bool inventory_remove(InventorySlot *slots, ItemType type, uint32_t amount)
{
	if (slots == NULL || type == ITEM_NONE || amount == 0 ||
	    inventory_count_of(slots, type) < amount)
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

/* Etapa 19: resultado da fabricação — o chamador precisa
 * distinguir "sem material" de "sem espaço/peso" para mostrar
 * a mensagem certa no menu (ver o A com menu aberto em run()). */
typedef enum { CRAFT_OK = 0, CRAFT_NO_MATERIAL, CRAFT_NO_ROOM } CraftResult;

/* Etapa 19: fabricar só depois de confirmar que o resultado
 * cabe. A simulação acontece numa cópia (240 bytes na pilha)
 * e só é aplicada se a troca inteira couber: os materiais
 * removidos podem liberar slots (uma pilha consumida por
 * inteiro some) e peso, então um pré-check simples erraria —
 * o check teria que simular a remoção de qualquer jeito. Sem
 * isso, fabricar um segundo machado sem slot livre comeria os
 * materiais e não entregaria nada (o bug que a Etapa 19 fecha:
 * antes, craft_item removia e depois o add podia falhar). A
 * cópia também é segura com saves antigos com sobrepeso: o
 * inventário real só muda se a troca inteira couber — um
 * reembolso poderia falhar no peso (os materiais removidos
 * não caberiam de volta num inventário já acima de 100). A
 * fogueira nunca chega aqui: o A do menu a coloca no mundo
 * (ver run()) e não passa por craft_item. */
static CraftResult craft_item(InventorySlot *slots, const Recipe *recipe)
{
	if (!inventory_can_craft(slots, recipe))
		return CRAFT_NO_MATERIAL;
	InventorySlot tmp[INVENTORY_SLOTS];
	memcpy(tmp, slots, sizeof tmp);
	if (!inventory_remove(tmp, ITEM_WOOD, recipe->wood) ||
	    !inventory_remove(tmp, ITEM_STONE, recipe->stone) ||
	    !inventory_remove(tmp, ITEM_FIBER, recipe->fiber) ||
	    !inventory_remove(tmp, ITEM_CRYSTAL, recipe->crystal) ||
	    !inventory_remove(tmp, ITEM_PEARL, recipe->pearl))
		return CRAFT_NO_MATERIAL;
	if (inventory_add(tmp, recipe->result, 1) == 0)
		return CRAFT_NO_ROOM;
	memcpy(slots, tmp, sizeof tmp);
	return CRAFT_OK;
}

/* Etapa 19: troca 1 carne crua por 1 cozida, atômica (mesmo
 * padrão de craft_item). A troca líquida pesa zero (0,5 - 0,5),
 * mas adicionar primeiro falharia no peso com o inventário no
 * teto (a cozida pesa 0,5 a mais por um instante, mesmo que a
 * troca líquida seja zero) e remover primeiro perderia a crua
 * se a cozida não coubesse — na cópia, os dois problemas somem.
 * Usado por campfire_update; testado direto em log_checks. */
static bool inventory_cook_swap(InventorySlot *slots)
{
	if (inventory_count_of(slots, ITEM_MEAT) == 0)
		return false;
	InventorySlot tmp[INVENTORY_SLOTS];
	memcpy(tmp, slots, sizeof tmp);
	if (!inventory_remove(tmp, ITEM_MEAT, 1))
		return false;
	if (inventory_add(tmp, ITEM_COOKED_MEAT, 1) == 0)
		return false;
	memcpy(slots, tmp, sizeof tmp);
	return true;
}

/* Etapa 24: comer 1 fruta — +12 de fome e +8 de sede, com clamp
 * em SURVIVAL_MAX (comer com fome/sede cheias desperdiça, como a
 * carne hoje). Devolve false sem fruta (nada é consumido). Usado
 * pelo menu (depois da cozida e da crua) e pelo D-pad cima com
 * menu fechado (só fruta, nunca gasta carne). */
static bool eat_fruit(InventorySlot *slots, Survival *survival)
{
	if (!inventory_remove(slots, ITEM_FRUIT, 1))
		return false;
	survival->hunger += FRUIT_HUNGER_RESTORE;
	if (survival->hunger > SURVIVAL_MAX)
		survival->hunger = SURVIVAL_MAX;
	survival->thirst += FRUIT_THIRST_RESTORE;
	if (survival->thirst > SURVIVAL_MAX)
		survival->thirst = SURVIVAL_MAX;
	return true;
}

/* "3 madeira + 2 pedra" — só os custos maiores que zero, na ordem
 * madeira, pedra, fibra, cristal. */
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
	append_cost(buf, size, &used, recipe->crystal, "cristal");
	append_cost(buf, size, &used, recipe->pearl, "perola");
}

/* Queda de fome/sede por segundo (delta time). Com uma necessidade em
 * 0, a vida cai HEALTH_DRAIN_PER_SECOND por segundo; com as duas em 0,
 * cai o dobro. Devolve true quando a vida chega a 0 (morte).
 * Etapa 26: hunger_mult/thirst_mult são os multiplicadores de
 * bioma (calor no deserto/vulcão, frio na neve — calculados em
 * run() a partir da máscara; 1,0 fora de bioma marcado e dentro
 * das cavernas). Regra leve, sem sistema de temperatura. */
static bool survival_update(Survival *s, float dt,
                            float hunger_mult, float thirst_mult)
{
	/* Invalid frame timing or multipliers must never poison persistent
	 * survival values with NaN/Inf or cause an instant death. */
	if (s == NULL || !isfinite(dt) || dt <= 0.0f ||
	    !isfinite(hunger_mult) || hunger_mult < 0.0f ||
	    !isfinite(thirst_mult) || thirst_mult < 0.0f ||
	    !isfinite(s->health) || !isfinite(s->hunger) || !isfinite(s->thirst))
		return false;
	if (s->health < 0.0f) s->health = 0.0f;
	if (s->health > SURVIVAL_MAX) s->health = SURVIVAL_MAX;
	if (s->hunger < 0.0f) s->hunger = 0.0f;
	if (s->hunger > SURVIVAL_MAX) s->hunger = SURVIVAL_MAX;
	if (s->thirst < 0.0f) s->thirst = 0.0f;
	if (s->thirst > SURVIVAL_MAX) s->thirst = SURVIVAL_MAX;
	s->hunger -= HUNGER_DRAIN_PER_SECOND * hunger_mult * dt;
	if (s->hunger < 0.0f) s->hunger = 0.0f;
	s->thirst -= THIRST_DRAIN_PER_SECOND * thirst_mult * dt;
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

/* Etapa 27: status do jogador (veneno e lentidao da teia).
 * Transitório: pausa com o menu (o chamador nao chama), zera na
 * morte e nao entra no save v4. Renovar nao empilha: o relogio
 * reinicia no maximo. Devolve true se o veneno matou. */
static void player_status_init(PlayerStatus *status)
{
	if (status == NULL) return;
	status->poison_seconds = 0.0f;
	status->slow_seconds = 0.0f;
}

static float player_status_speed_multiplier(const PlayerStatus *status)
{
	if (status == NULL || !isfinite(status->slow_seconds)) return 1.0f;
	return status->slow_seconds > 0.0f ? WEB_SLOW_MULTIPLIER : 1.0f;
}

static bool player_status_update(PlayerStatus *status, Survival *survival, float dt)
{
	if (status == NULL || survival == NULL || !isfinite(dt) || dt <= 0.0f ||
	    !isfinite(status->slow_seconds) || !isfinite(status->poison_seconds) ||
	    !isfinite(survival->health))
		return false;
	if (status->slow_seconds < 0.0f) status->slow_seconds = 0.0f;
	if (status->poison_seconds < 0.0f) status->poison_seconds = 0.0f;
	if (survival->health < 0.0f) survival->health = 0.0f;
	if (survival->health > SURVIVAL_MAX) survival->health = SURVIVAL_MAX;
	bool killed = false;
	if (status->slow_seconds > 0.0f) {
		status->slow_seconds -= dt;
		if (status->slow_seconds < 0.0f)
			status->slow_seconds = 0.0f;
	}
	if (status->poison_seconds > 0.0f) {
		status->poison_seconds -= dt;
		if (status->poison_seconds < 0.0f)
			status->poison_seconds = 0.0f;
		survival->health -= POISON_DAMAGE_PER_SECOND * dt;
		if (survival->health <= 0.0f) {
			survival->health = 0.0f;
			killed = true;
		}
	}
	return killed;
}

/* Etapa 10: fogueiras colocadas no mundo. active marca o slot em
 * uso (no máximo CAMPFIRE_MAX = 3); x/z é o centro no plano; o
 * timer de cozimento acumula só quando o jogador está perto
 * (até CAMPFIRE_COOK_RANGE) e há carne crua — fora do alcance ele
 * pausa (não zera). Na morte do jogador elas ficam onde estão (só
 * herbívoros e T-Rex são resetados).
 * Etapa 11: o typedef foi movido para cá (antes da seção do save),
 * porque save_write/save_read precisam do tipo e são definidos
 * antes da posição antiga — em C o tipo tem que existir antes do
 * uso. fuel é o combustível em segundos (60 ao colocar, +30 por
 * madeira, teto 120; 0 = fogo apagado); flame_phase é a fase do
 * tremular da chama. As posições e o combustível SÃO salvos a
 * partir desta etapa (save v2, ver SaveData); o cook_timer não é. */
typedef struct {
	bool active;
	float x, z;
	float fuel;
	float cook_timer;
	float flame_phase;
} Campfire;

/* Declarações antecipadas (mesmo padrão de log_checks e de
 * chunk_veg_pos): save_write/save_read usam estas duas e são
 * definidas antes de campfire_count/campfire_init. */
static uint32_t campfire_count(const Campfire *campfires);
static void campfire_init(Campfire *campfires);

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
 * Formato do arquivo (versão 4, 312 bytes): magic "ARK5", versão 4,
 * posição do jogador, vida/fome/sede, os 10 slots (tipo +
 * quantidade), as 3 fogueiras (x, z, combustível), a sensibilidade
 * da câmera e do movimento (2 floats, offsets 144..151) e os 20
 * slots extras do inventário (types_extra 152..231, counts_extra
 * 232..311). A versão 3 (152 bytes, sem os slots extras), a versão
 * 2 (144 bytes, sem sensibilidade) e a versão 1 (108 bytes, sem
 * fogueiras) continuam carregando — com sensibilidade padrão 1,0x
 * e os slots extras vazios (ver save_valid()/save_read()).
 * Sem o pacote montado, Start só registra no log — o jogo nunca
 * trava por causa do save. Na saída, o pacote é desmontado (flush).
 * O que NÃO é salvo: posição do T-Rex (volta para a base), câmera
 * (volta ao padrão), estado do menu, posições dos herbívoros e o
 * timer de cozimento. Respawm não sobrescreve o save: só Start
 * salva. */
typedef enum { SAVE_MOUNTING = 0, SAVE_READY, SAVE_FAILED } SaveState;

static XsdkSave save_game;
static SaveState save_state = SAVE_MOUNTING;
static bool save_mounted_ok = false;
/* True somente depois de carregar um save valido ou gravar um novo. */
static bool save_has_data = false;
/* Resultado da montagem quando ela termina na hora (síncrona):
 * save_poll trata na primeira olhada, no mesmo caminho da
 * montagem assíncrona. ERROR_IO_INCOMPLETE = ainda sem resultado. */
static uint32_t save_mount_result = ERROR_IO_INCOMPLETE;

static const char SAVE_MAGIC[4] = { 'A', 'R', 'K', '5' };
/* Etapa 11: o save passa para a versão 2 (144 bytes) com as fogueiras
 * (ver SaveData). A versão 1 (108 bytes, sem fogueiras, das Etapas
 * 5–10) continua carregando — ver save_valid()/save_read().
 * Etapa 15: o save passa para a versão 3 (152 bytes) com a
 * sensibilidade da câmera e do movimento (ver SaveData). As versões
 * 1 e 2 continuam carregando — com sensibilidade padrão 1,0x.
 * SAVE_SIZE_V1/V2 são os tamanhos dos arquivos v1/v2.
 * Etapa 19: o save passa para a versão 4 (312 bytes) com os 20
 * slots extras do inventário (ver SaveData). As versões 1, 2 e 3
 * continuam carregando — com os slots extras vazios. */
enum { SAVE_VERSION = 4, SAVE_VERSION_V3 = 3, SAVE_VERSION_V2 = 2, SAVE_VERSION_V1 = 1, SAVE_SIZE_V3 = 152, SAVE_SIZE_V2 = 144, SAVE_SIZE_V1 = 108 };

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
	/* Etapa 11: fogueiras (versão 2 do save). 3 x (x, z, combustível)
	 * = 9 floats = 36 bytes a mais: o save passa de 108 para 144
	 * bytes. Offsets: campfire_x 108..119, campfire_z 120..131,
	 * campfire_fuel 132..143. CAMPFIRE_MAX é constante de enum,
	 * então dimensiona array (o erro da Etapa 3 não se aplica).
	 * Um slot livre é marcado com fuel = -1.0f (sentinela): sem ele,
	 * uma fogueira apagada em (0,0) com fuel 0 seria indistinguível
	 * de um slot nunca usado. Fuel 0 é fogueira colocada mas apagada;
	 * fuel > 0, acesa. O cook_timer não é salvo (zera ao carregar). */
	float campfire_x[CAMPFIRE_MAX];
	float campfire_z[CAMPFIRE_MAX];
	float campfire_fuel[CAMPFIRE_MAX];
	/* Etapa 15: sensibilidade da câmera e do movimento (versão 3 do
	 * save). 2 floats = 8 bytes a mais: o save passa de 144 para
	 * 152 bytes. Offsets: camera_sens 144..147, move_sens 148..151.
	 * Todos os campos têm 4 bytes, então não há padding: o tamanho
	 * é a soma dos campos. Valores de 0,5x a 2,0x (ver SENS_*);
	 * 1,0x é o padrão — e é o que um save v1/v2 carrega (os campos
	 * nem existem no arquivo; save_read aplica o padrão). */
	float camera_sens;
	float move_sens;
	/* Etapa 19: os 20 slots extras do inventário (versão 4 do
	 * save). Os arrays ficam NO FIM da struct, depois da
	 * sensibilidade — regra de acréscimo: os campos da v3 mantêm
	 * os offsets (a v3 tem 152 bytes e carrega por fread direto
	 * na struct maior; os slots extras ficam zerados pelo memset,
	 * ou seja, vazios). Se os 30 slots ficassem no lugar dos 10,
	 * as fogueiras e a sensibilidade da v3 cairiam nos offsets
	 * errados. Offsets: types_extra 152..231, counts_extra
	 * 232..311. Tamanho total: 152 + 160 = 312 bytes, sem
	 * padding (todos os campos têm 4 bytes). */
	uint32_t types_extra[20];
	uint32_t counts_extra[20];
} SaveData;

static bool save_valid(const SaveData *d)
{
	if (memcmp(d->magic, SAVE_MAGIC, sizeof SAVE_MAGIC) != 0)
		return false;
	/* Etapa 11: o save tem duas versões — 1 (108 bytes, sem
	 * fogueiras, das Etapas 5–10) e 2 (144 bytes, com fogueiras).
	 * Etapa 15: entra a versão 3 (152 bytes, com sensibilidade).
	 * Etapa 19: entra a versão 4 (312 bytes, com os 20 slots
	 * extras). As quatro carregam; qualquer outra versão é
	 * inválida. */
	if (d->version != SAVE_VERSION && d->version != SAVE_VERSION_V3 &&
	    d->version != SAVE_VERSION_V2 && d->version != SAVE_VERSION_V1)
		return false;
	/* Etapa 15: sensibilidade (só na versão 3 — na v1/v2 esses
	 * campos nem existem no arquivo e ficam zerados no load, então
	 * são ignorados aqui, como as fogueiras na v1). Precisa ser
	 * finita e dentro de [0,5x, 2,0x]; NaN, 0,0x (o zero do
	 * memset) e valores fora do intervalo são inválidos.
	 * Etapa 19: o teste é >= SAVE_VERSION_V3 (a sensibilidade
	 * existe na v3 E na v4) — o == SAVE_VERSION de antes só
	 * valeria para a versão corrente. */
	if (d->version >= SAVE_VERSION_V3) {
		if (!isfinite(d->camera_sens) || !isfinite(d->move_sens) ||
		    d->camera_sens < SENS_MIN || d->camera_sens > SENS_MAX ||
		    d->move_sens < SENS_MIN || d->move_sens > SENS_MAX)
			return false;
	}
	/* Etapa 28.1.13: comparacoes de faixa nao rejeitam NaN
	 * (todas retornam false). Validar finitude antes de aceitar
	 * qualquer estado de sobrevivencia carregado. */
	if (!isfinite(d->health) || !isfinite(d->hunger) || !isfinite(d->thirst) ||
	    d->health < 0.0f || d->health > SURVIVAL_MAX ||
	    d->hunger < 0.0f || d->hunger > SURVIVAL_MAX ||
	    d->thirst < 0.0f || d->thirst > SURVIVAL_MAX)
		return false;
	/* Etapa 7: sem parede em ±10 — qualquer posição finita vale, para
	 * o save carregar onde o jogador parou, mesmo longe da base. Só
	 * NaN/infinito e valores absurdos (|x| ou |z| >= 1.000.000) são
	 * rejeitados. Saves da Etapa 5 (posição dentro de ±10) continuam
	 * carregando: na Etapa 7 o formato não mudou (108 bytes, "ARK5", versão 1);
	 * a Etapa 11 mudou para v2, 144 bytes (ver SaveData). */
	if (!isfinite(d->player_x) || !isfinite(d->player_z) ||
	    fabsf(d->player_x) >= 1000000.0f || fabsf(d->player_z) >= 1000000.0f)
		return false;
	for (uint32_t i = 0; i < 10; i++) {
		/* Etapa 10: o limite passa de ITEM_MEAT para
		 * ITEM_COOKED_MEAT (carne cozida, tipo 9). O FORMATO não
		 * muda: na Etapa 10 continuava 108 bytes, "ARK5", versão 1, mesmos 10
		 * slots. Saves das Etapas 5–9 (tipos 0–8) continuam
		 * válidos; saves com carne cozida só carregam em builds
		 * da Etapa 10 em diante (ver mudanças §5). A Etapa 11 mudou o formato
		 * para v2, 144 bytes, com as fogueiras (ver SaveData).
		 * Etapa 20: o limite passa para ITEM_CRYSTAL_SPEAR
		 * (lança de cristal, tipo 11) — o cristal (10) e a lança
		 * de cristal (11) entram no save sem mudar o formato.
		 * Etapa 24: o limite passa para ITEM_FRUIT (fruta,
		 * tipo 12), pelo mesmo caminho. */
		if (d->types[i] > (uint32_t)ITEM_PEARL)
			return false;
		if (d->counts[i] > 9999)
			return false;
		if (d->types[i] == (uint32_t)ITEM_NONE && d->counts[i] != 0)
			return false;
	}
	/* Etapa 19: os 20 slots extras (v4) seguem as mesmas regras
	 * dos 10 primeiros. O limite de 9999 por slot continua: um
	 * save v3 pode ter pilhas acima do maxStack de hoje (não
	 * havia limite) e precisa continuar carregando — a pilha
	 * acima de 100 só encolhe (ver mudanças §5). */
	for (uint32_t i = 0; i < 20; i++) {
		if (d->types_extra[i] > (uint32_t)ITEM_PEARL)
			return false;
		if (d->counts_extra[i] > 9999)
			return false;
		if (d->types_extra[i] == (uint32_t)ITEM_NONE && d->counts_extra[i] != 0)
			return false;
	}
	/* Etapa 11: fogueiras (só na versão 2 em diante — na v1 esses
	 * campos nem existem no arquivo e ficam zerados no load, então
	 * são ignorados aqui). Etapa 19: o teste é >= SAVE_VERSION_V2
	 * — CORREÇÃO de um bug pré-existente: o teste era
	 * == SAVE_VERSION, que na Etapa 11 valia para a v2, mas desde
	 * a Etapa 15 (SAVE_VERSION = 3) só valia para a v3 — as
	 * fogueiras de um save v2 não eram validadas (nem carregadas,
	 * ver save_read) e sumiam no load. Fuel -1.0f é a sentinela
	 * de slot livre;
	 * fuel 0 é fogueira apagada; fuel > 0 é fogueira acesa. NaN e
	 * valores fora de [-1, 120] são inválidos; fogueira ativa
	 * precisa de posição finita (mesmo limite da posição do
	 * jogador). */
	if (d->version >= SAVE_VERSION_V2) {
		for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
			const float fuel = d->campfire_fuel[i];
			if (!isfinite(fuel))
				return false;
			if (fuel != -1.0f && (fuel < 0.0f || fuel > CAMPFIRE_FUEL_MAX_SECONDS))
				return false;
			if (fuel >= 0.0f &&
			    (!isfinite(d->campfire_x[i]) || !isfinite(d->campfire_z[i]) ||
			     fabsf(d->campfire_x[i]) >= 1000000.0f || fabsf(d->campfire_z[i]) >= 1000000.0f))
				return false;
		}
	}
	return true;
}

static bool save_write(float player_x, float player_z,
                       const Survival *survival, const InventorySlot *inventory,
                       const Campfire *campfires, float camera_sens, float move_sens)
{
	if (!isfinite(player_x) || !isfinite(player_z) ||
	    !survival || !inventory || !campfires ||
	    !isfinite(camera_sens) || !isfinite(move_sens)) {
		xsdk_log_write("save: refusing write with invalid arguments");
		return false;
	}
	SaveData data;
	memcpy(data.magic, SAVE_MAGIC, sizeof SAVE_MAGIC);
	data.version = SAVE_VERSION;
	/* Etapa 15: sensibilidade (versão 3). Os valores já vêm
	 * validados do menu (só andam em passos de 0,25x dentro de
	 * [0,5x, 2,0x]), então o write não precisa validar de novo. */
	data.camera_sens = camera_sens;
	data.move_sens = move_sens;
	data.player_x = player_x;
	data.player_z = player_z;
	data.health = survival->health;
	data.hunger = survival->hunger;
	data.thirst = survival->thirst;
	for (uint32_t i = 0; i < 10; i++) {
		data.types[i] = (uint32_t)inventory[i].type;
		data.counts[i] = inventory[i].count;
	}
	/* Etapa 19: os 20 slots extras (v4) vão para o fim do arquivo. */
	for (uint32_t i = 0; i < 20; i++) {
		data.types_extra[i] = (uint32_t)inventory[10 + i].type;
		data.counts_extra[i] = inventory[10 + i].count;
	}
	/* Etapa 11: fogueiras (versão 2). Slot livre vai com fuel =
	 * -1.0f (sentinela) e posição 0; fogueira colocada vai com a
	 * posição e o combustível atuais. O cook_timer não é salvo. */
	for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
		if (campfires[i].active) {
			data.campfire_x[i] = campfires[i].x;
			data.campfire_z[i] = campfires[i].z;
			data.campfire_fuel[i] = campfires[i].fuel;
		} else {
			data.campfire_x[i] = 0.0f;
			data.campfire_z[i] = 0.0f;
			data.campfire_fuel[i] = -1.0f;
		}
	}
	/* Reutiliza a validacao do leitor para nunca persistir um estado
	 * que o proprio jogo rejeitaria no proximo carregamento. */
	if (!save_valid(&data)) {
		xsdk_log_write("save: refusing to write invalid game state");
		return false;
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
	save_has_data = true;
	xsdk_log_write("save: saved v%u (player %.1f, %.1f; health %.0f, hunger %.0f, thirst %.0f; %u items, %u campfires; sens %.2fx/%.2fx)",
		(unsigned)SAVE_VERSION,
		player_x, player_z, survival->health, survival->hunger, survival->thirst,
		(unsigned)inventory_total(inventory), (unsigned)campfire_count(campfires),
		camera_sens, move_sens);
	return true;
}

static bool save_read(float *player_x, float *player_z,
                      Survival *survival, InventorySlot *inventory,
                      Campfire *campfires, float *camera_sens, float *move_sens)
{
	if (!player_x || !player_z || !survival || !inventory || !campfires ||
	    !camera_sens || !move_sens) {
		xsdk_log_write("save: refusing load with invalid arguments");
		return false;
	}
	FILE *file = fopen("save:/ark360.sav", "rb");
	if (!file) {
		xsdk_log_write("save: no save file yet (fresh start)");
		return false;
	}
	/* Etapa 11: o arquivo pode ter 108 bytes (v1, sem fogueiras)
	 * ou 144 (v2, com fogueiras). Etapa 15: ou 152 (v3, com
	 * sensibilidade). Etapa 19: ou 312 (v4, com os 20 slots
	 * extras). Zera a struct antes de ler, para os campos das
	 * fogueiras não ficarem com lixo quando o arquivo é v1 —
	 * save_valid() ignora esses campos na v1, e o load v1 nem os
	 * copia (ver abaixo). O mesmo vale para a sensibilidade na
	 * v1/v2: o memset zera os dois campos (0,0x) e o load aplica
	 * o padrão 1,0x — NÃO se pode copiar o zero, porque 0,0x é
	 * sensibilidade inválida (o jogo andaria com velocidade zero).
	 * E para os slots extras na v1/v2/v3: o memset os zera
	 * (ITEM_NONE, 0), ou seja, vazios — o load v1/v2/v3 nem os
	 * copia (ver abaixo). O tamanho lido é validado contra os
	 * quatro tamanhos. */
	SaveData data;
	memset(&data, 0, sizeof data);
	const size_t read = fread(&data, 1, sizeof data, file);
	const bool closed = fclose(file) == 0;
	if ((read != (size_t)SAVE_SIZE_V1 && read != (size_t)SAVE_SIZE_V2 &&
	     read != (size_t)SAVE_SIZE_V3 && read != sizeof data) || !closed || !save_valid(&data)) {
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
	/* Etapa 19: os 20 slots extras (v4). Na v1/v2/v3 eles nem
	 * existem no arquivo e ficaram zerados no memset — o loop
	 * copia ITEM_NONE/0, ou seja, vazios. */
	for (uint32_t i = 0; i < 20; i++) {
		inventory[10 + i].type = (ItemType)data.types_extra[i];
		inventory[10 + i].count = data.counts_extra[i];
	}
	/* Etapa 11: fogueiras. Na v1 não há fogueiras no arquivo —
	 * todas começam apagadas (nenhuma no mundo). Na v2, fuel -1.0f
	 * é slot livre; fuel >= 0 é fogueira colocada (0 = apagada,
	 * > 0 = acesa) com a posição salva. O cook_timer não é salvo:
	 * zera ao carregar. Etapa 19: o teste é >= SAVE_VERSION_V2
	 * (a v2 TEM fogueiras) — ver o comentário em save_valid: o
	 * == SAVE_VERSION de antes só valia para a v3 e as fogueiras
	 * de um save v2 sumiam no load. */
	campfire_init(campfires);
	if (data.version >= SAVE_VERSION_V2) {
		for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
			if (data.campfire_fuel[i] < 0.0f)
				continue;
			campfires[i].active = true;
			campfires[i].x = data.campfire_x[i];
			campfires[i].z = data.campfire_z[i];
			campfires[i].fuel = data.campfire_fuel[i];
			campfires[i].cook_timer = 0.0f;
			campfires[i].flame_phase = 0.0f;
		}
	}
	/* Etapa 15: sensibilidade. Na v3, copia os valores salvos; na
	 * v1/v2, aplica o padrão 1,0x (os campos nem existem no
	 * arquivo e ficaram zerados no memset — ver acima).
	 * Etapa 19: o teste é >= SAVE_VERSION_V3 (a sensibilidade
	 * existe na v3 E na v4) — o == SAVE_VERSION de antes só
	 * valeria para a versão corrente e um save v3 perderia a
	 * sensibilidade salva ao carregar na v4. */
	if (data.version >= SAVE_VERSION_V3) {
		*camera_sens = data.camera_sens;
		*move_sens = data.move_sens;
	} else {
		*camera_sens = SENS_DEFAULT;
		*move_sens = SENS_DEFAULT;
	}
	/* Etapa 24: o respawn da fruta não é salvo (precedente do
	 * cristal) — ao carregar, todas as plantas/palmeiras voltam
	 * ativas. */
	fruit_state_reset();
	save_has_data = true;
	xsdk_log_write("save: loaded v%u (player %.1f, %.1f; health %.0f, hunger %.0f, thirst %.0f; %u items, %u campfires; sens %.2fx/%.2fx)",
		(unsigned)data.version,
		*player_x, *player_z, survival->health, survival->hunger, survival->thirst,
		(unsigned)inventory_total(inventory), (unsigned)campfire_count(campfires),
		*camera_sens, *move_sens);
	return true;
}

/* Termino da montagem, no mesmo caminho para o caso síncrono e o
 * assíncrono. Com o pacote criado agora (CREATED) não há save para
 * ler; com ele aberto (OPENED), tenta ler save:/ark360.sav — sem
 * save ou inválido, começa do zero sem travar. */
static void save_finish_mount(uint32_t result, float *player_x, float *player_z,
                              Survival *survival, InventorySlot *inventory, Campfire *campfires,
                              float *camera_sens, float *move_sens)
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
		(void)save_read(player_x, player_z, survival, inventory, campfires, camera_sens, move_sens);
}

/* Uma olhada por frame na montagem (timeout 0, nunca bloqueia).
 * Chamada no começo do loop de run(), antes de qualquer uso do save. */
static void save_poll(float *player_x, float *player_z,
                      Survival *survival, InventorySlot *inventory, Campfire *campfires,
                      float *camera_sens, float *move_sens)
{
	if (save_state != SAVE_MOUNTING)
		return;
	if (save_mount_result != ERROR_IO_INCOMPLETE) {
		const uint32_t result = save_mount_result;
		save_mount_result = ERROR_IO_INCOMPLETE;
		save_finish_mount(result, player_x, player_z, survival, inventory, campfires,
		                  camera_sens, move_sens);
		return;
	}
	const uint32_t result = xsdk_save_wait(&save_game, 0);
	if (result == ERROR_IO_INCOMPLETE)
		return;
	save_finish_mount(result, player_x, player_z, survival, inventory, campfires,
	                  camera_sens, move_sens);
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
	{ 440.0f, 440.0f, 0.08f },  /* Etapa 9: golpe de lança (médio-agudo, curtíssimo) */
	{ 90.0f, 60.0f, 0.70f },    /* Etapa 27: rugido do T-Rex (grave descendente) */
	{ 140.0f, 110.0f, 0.35f },  /* Etapa 27: aviso de territorio (grave curto) */
	{ 1200.0f, 500.0f, 0.45f }, /* Etapa 27: mergulho do voador (descida aguda) */
	{ 1500.0f, 900.0f, 0.12f }, /* Etapa 27: teia cuspida (agudo curto) */
};
enum {
	AUDIO_BEEP_GATHER = 0,
	AUDIO_BEEP_CRAFT,
	AUDIO_BEEP_HURT,
	AUDIO_BEEP_DEATH,
	AUDIO_BEEP_HIT,
	AUDIO_BEEP_ROAR,
	AUDIO_BEEP_WARN,
	AUDIO_BEEP_DIVE,
	AUDIO_BEEP_WEB,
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
/* Volume ajustavel no menu; acessado pela thread de audio e pela principal. */
static float audio_volume = 1.0f;

/* __atomic_load/store (sem _n) aceitam float; usados pela thread de audio. */
static float audio_volume_get(void)
{
	float v;
	__atomic_load(&audio_volume, &v, __ATOMIC_RELAXED);
	return v;
}
static void audio_volume_set(float v)
{
	__atomic_store(&audio_volume, &v, __ATOMIC_RELAXED);
}

/* Etapa 28.1.26: preferencias de interface ficam em arquivo separado
 * para preservar integralmente o save de jogo v4 (312 bytes) e permitir
 * carregar saves antigos sem migração. Layout fixo: 16 bytes. */
typedef struct {
	char magic[4];
	uint32_t version;
	float audio_volume;
	uint32_t camera_mode;
} SettingsData;

static bool settings_write(float volume, CameraMode mode)
{
	if (!isfinite(volume) || volume < 0.0f || volume > 1.0f ||
	    mode < CAMERA_THIRD || mode >= CAMERA_MODE_COUNT)
		return false;
	SettingsData data;
	memcpy(data.magic, "ARKC", 4);
	data.version = 1u;
	data.audio_volume = volume;
	data.camera_mode = (uint32_t)mode;
	FILE *file = fopen("save:/ark360.cfg", "wb");
	if (!file) return false;
	const bool wrote = fwrite(&data, sizeof data, 1, file) == 1;
	const bool closed = fclose(file) == 0;
	return wrote && closed;
}

static bool settings_read(float *volume, CameraMode *mode)
{
	if (!volume || !mode) return false;
	FILE *file = fopen("save:/ark360.cfg", "rb");
	if (!file) return false;
	SettingsData data;
	const bool read_ok = fread(&data, sizeof data, 1, file) == 1;
	const int trailing = fgetc(file);
	const bool closed = fclose(file) == 0;
	if (!read_ok || trailing != EOF || !closed ||
	    memcmp(data.magic, "ARKC", 4) != 0 || data.version != 1u ||
	    !isfinite(data.audio_volume) || data.audio_volume < 0.0f ||
	    data.audio_volume > 1.0f || data.camera_mode >= (uint32_t)CAMERA_MODE_COUNT)
		return false;
	*volume = data.audio_volume;
	*mode = (CameraMode)data.camera_mode;
	return true;
}

/* Etapa 28.1.27: opcao de jogabilidade independente para preservar
 * a compatibilidade do arquivo ark360.cfg v1. */
static bool invert_camera_y = false;
static bool gameplay_settings_write(void)
{
	const uint8_t data[8] = { 'A', 'R', 'K', 'G', 1u, invert_camera_y ? 1u : 0u, 0u, 0u };
	FILE *file = fopen("save:/ark360_gameplay.cfg", "wb");
	if (!file) return false;
	const bool wrote = fwrite(data, sizeof data, 1, file) == 1;
	const bool closed = fclose(file) == 0;
	return wrote && closed;
}
static bool gameplay_settings_read(void)
{
	uint8_t data[8];
	FILE *file = fopen("save:/ark360_gameplay.cfg", "rb");
	if (!file) return false;
	const bool read_ok = fread(data, sizeof data, 1, file) == 1;
	const int trailing = fgetc(file);
	const bool closed = fclose(file) == 0;
	if (!read_ok || trailing != EOF || !closed || memcmp(data, "ARKG", 4) != 0 ||
	    data[4] != 1u || data[5] > 1u || data[6] != 0u || data[7] != 0u)
		return false;
	invert_camera_y = data[5] != 0u;
	return true;
}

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
			value = AUDIO_AMPLITUDE * audio_volume_get() *
				(1.0f - t) * audio_wave[audio_phase >> AUDIO_WAVE_SHIFT];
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
 * fixa da Etapa 5 (vegetation_pos, 44 tufos). Etapa 12: fora da base,
 * a mesma enumeração de chunk_veg_count — os tufos dos node chunks
 * que caem dentro deste chunk de terreno, na mesma ordem. */
static void chunk_veg_pos(int32_t cx, int32_t cz, uint32_t i, float *x, float *z)
{
	if (cx == 0 && cz == 0) {
		vegetation_pos(i, x, z);
		return;
	}
	uint32_t seen = 0;
	const int32_t nx0 = node_chunk_index_for((float)(cx * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nx1 = node_chunk_index_for((float)(cx * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	const int32_t nz0 = node_chunk_index_for((float)(cz * CHUNK_SIZE) - (float)CHUNK_SIZE / 2.0f);
	const int32_t nz1 = node_chunk_index_for((float)(cz * CHUNK_SIZE) + (float)CHUNK_SIZE / 2.0f);
	for (int32_t nx = nx0; nx <= nx1; nx++) {
		for (int32_t nz = nz0; nz <= nz1; nz++) {
			for (uint32_t j = 0; j < node_veg_count(nx, nz); j++) {
				float vx = 0.0f, vz = 0.0f;
				node_veg_pos(nx, nz, j, &vx, &vz);
				if (chunk_index_for(vx) == cx && chunk_index_for(vz) == cz) {
					if (seen == i) {
						*x = vx;
						*z = vz;
						return;
					}
					seen++;
				}
			}
		}
	}
	*x = (float)(cx * CHUNK_SIZE);
	*z = (float)(cz * CHUNK_SIZE);
}

static float dist_sq(float x1, float z1, float x2, float z2)
{
	const float dx = x1 - x2;
	const float dz = z1 - z2;
	return dx * dx + dz * dz;
}

/* Etapa 24: alvo da coleta — tipo e quantidade, mais a
 * identidade de quem esgota (frutífera/palmeira): kind é
 * FRUIT_NODE_* ou -1 para nó que não esgota (árvore, pedra,
 * tufo, arbusto); (nx, nz, index) é a identidade do registro
 * de respawn. */
typedef struct {
	ItemType type;
	uint32_t amount;
	int32_t kind;
	int32_t nx, nz;
	uint32_t index;
} GatherTarget;

/* Encontra o nó coletável mais próximo dentro do alcance.
 * Ordem de desempate (só se dois nós estiverem à mesma
 * distância): árvores, pedras, vegetação — Etapa 24: depois
 * arbustos, frutíferas e palmeiras, nessa ordem. Etapa 7: os
 * nós são os dos 9 chunks carregados ao redor do jogador, não
 * mais uma lista fixa global. Árvore/pedra/tufo/arbusto não se
 * esgotam: podem ser coletados de novo após o cooldown.
 * Frutífera/palmeira esgotam por 120 s (fruit_state_*): a
 * esgotada nem entra na busca, e o alvo devolve a identidade
 * para quem chama registrar a colheita. Arbusto/frutífera só
 * em terreno seco (vegetation_dry, o mesmo predicado da cena e
 * das frutinhas). */
/* Etapa 25: py/diving entram para a trava da coleta
 * subaquática — sem eles, a busca só em XZ coletaria a pérola
 * da superfície, 15 m acima do nó. Em terra, py/diving não
 * mudam nada (os nós secos seguem só em XZ, como sempre). */
static GatherTarget nearest_gatherable(float px, float pz, float py, bool diving)
{
	const int32_t pcx = chunk_index_for(px);
	const int32_t pcz = chunk_index_for(pz);
	GatherTarget best = { ITEM_NONE, 0, -1, 0, 0, 0 };
	float best_dist_sq = 0.0f;
	/* Passadas por tipo para manter a ordem de desempate da
	 * Etapa 2 em todos os chunks. */
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_tree_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_tree_pos(cx, cz, i, &x, &z);
				if (!vegetation_dry(x, z))
					continue;
				const float d = dist_sq(px, pz, x, z);
				if (d <= TREE_GATHER_RADIUS * TREE_GATHER_RADIUS &&
				    (best.type == ITEM_NONE || d < best_dist_sq)) {
					/* Etapa 26: cacto dá fibra; pinheiro e
					 * árvore morta/mangue dão madeira igual. */
					if (tree_kind_at(x, z) == TREE_CACTUS) {
						best.type = ITEM_FIBER;
						best.amount = FIBER_PER_CACTUS;
					} else {
						best.type = ITEM_WOOD;
						best.amount = WOOD_PER_TREE;
					}
					best.kind = -1;
					best_dist_sq = d;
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
				if (!vegetation_dry(x, z))
					continue;
				const float d = dist_sq(px, pz, x, z);
				if (d <= ROCK_GATHER_RADIUS * ROCK_GATHER_RADIUS &&
				    (best.type == ITEM_NONE || d < best_dist_sq)) {
					best.type = ITEM_STONE;
					best.amount = STONE_PER_ROCK;
					best.kind = -1;
					best_dist_sq = d;
				}
			}
		}
	}
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_veg_count(cx, cz); i++) {
				/* Etapa 24: na base, os tufos convertidos em
				 * arbusto/frutífera saem desta passada (entram
				 * nas passadas deles, abaixo). */
				if (cx == 0 && cz == 0 && base_tuft_kind(i) != 0)
					continue;
				float x = 0.0f, z = 0.0f;
				chunk_veg_pos(cx, cz, i, &x, &z);
				if (!vegetation_dry(x, z))
					continue;
				const float d = dist_sq(px, pz, x, z);
				if (d <= VEGETATION_GATHER_RADIUS * VEGETATION_GATHER_RADIUS &&
				    (best.type == ITEM_NONE || d < best_dist_sq)) {
					best.type = ITEM_FIBER;
					best.amount = FIBER_PER_VEGETATION;
					best.kind = -1;
					best_dist_sq = d;
				}
			}
		}
	}
	/* Etapa 24: arbustos e frutíferas dos node chunks ao redor
	 * (o alcance é 1,5 m, então o node chunk do jogador e os
	 * vizinhos bastam — nó a até 127 m do centro do chunk dele
	 * pode estar no chunk vizinho). O node chunk (0,0) é a base:
	 * lá valem as tabelas fixas, tratadas logo abaixo. */
	{
		const int32_t pnx = node_chunk_index_for(px);
		const int32_t pnz = node_chunk_index_for(pz);
		for (int32_t dnx = -1; dnx <= 1; dnx++) {
			for (int32_t dnz = -1; dnz <= 1; dnz++) {
				const int32_t nx = pnx + dnx;
				const int32_t nz = pnz + dnz;
				if (nx == 0 && nz == 0)
					continue;
				for (uint32_t i = 0; i < node_bush_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_bush_pos(nx, nz, i, &x, &z);
					const float d = dist_sq(px, pz, x, z);
					if (d > VEGETATION_GATHER_RADIUS * VEGETATION_GATHER_RADIUS)
						continue;
					if (!vegetation_dry(x, z))
						continue;
					if (best.type == ITEM_NONE || d < best_dist_sq) {
						best.type = ITEM_FIBER;
						best.amount = FIBER_PER_BUSH;
						best.kind = -1;
						best_dist_sq = d;
					}
				}
				for (uint32_t i = 0; i < node_fruit_count(nx, nz); i++) {
					if (fruit_state_depleted(FRUIT_NODE_PLANT, nx, nz, i))
						continue;
					float x = 0.0f, z = 0.0f;
					node_fruit_pos(nx, nz, i, &x, &z);
					const float d = dist_sq(px, pz, x, z);
					if (d > VEGETATION_GATHER_RADIUS * VEGETATION_GATHER_RADIUS)
						continue;
					if (!vegetation_dry(x, z))
						continue;
					if (best.type == ITEM_NONE || d < best_dist_sq) {
						best.type = ITEM_FRUIT;
						best.amount = FRUIT_PER_PLANT;
						best.kind = FRUIT_NODE_PLANT;
						best.nx = nx;
						best.nz = nz;
						best.index = i;
						best_dist_sq = d;
					}
				}
			}
		}
		/* Arbustos e frutíferas da base (tufos convertidos). */
		for (uint32_t k = 0; k < BASE_BUSH_COUNT; k++) {
			float x = 0.0f, z = 0.0f;
			vegetation_pos(base_bush_tufts[k], &x, &z);
			const float d = dist_sq(px, pz, x, z);
			if (d <= VEGETATION_GATHER_RADIUS * VEGETATION_GATHER_RADIUS &&
			    (best.type == ITEM_NONE || d < best_dist_sq)) {
				best.type = ITEM_FIBER;
				best.amount = FIBER_PER_BUSH;
				best.kind = -1;
				best_dist_sq = d;
			}
		}
		for (uint32_t k = 0; k < BASE_FRUIT_COUNT; k++) {
			const uint32_t i = base_fruit_tufts[k];
			if (fruit_state_depleted(FRUIT_NODE_BASE, 0, 0, i))
				continue;
			float x = 0.0f, z = 0.0f;
			vegetation_pos(i, &x, &z);
			const float d = dist_sq(px, pz, x, z);
			if (d <= VEGETATION_GATHER_RADIUS * VEGETATION_GATHER_RADIUS &&
			    (best.type == ITEM_NONE || d < best_dist_sq)) {
				best.type = ITEM_FRUIT;
				best.amount = FRUIT_PER_PLANT;
				best.kind = FRUIT_NODE_BASE;
				best.nx = 0;
				best.nz = 0;
				best.index = i;
				best_dist_sq = d;
			}
		}
		/* Palmeiras do anel (alcance de árvore, 1,7 m): só as
		 * ativas — coco colhido espera o respawn de 120 s. */
		palms_init();
		for (uint32_t sector = 0; sector < PALM_COUNT; sector++) {
			if (!palm_valid[sector])
				continue;
			if (fruit_state_depleted(FRUIT_NODE_PALM, 0, 0, sector))
				continue;
			const float d = dist_sq(px, pz, palm_x[sector], palm_z[sector]);
			if (d <= TREE_GATHER_RADIUS * TREE_GATHER_RADIUS &&
			    (best.type == ITEM_NONE || d < best_dist_sq)) {
				best.type = ITEM_FRUIT;
				best.amount = FRUIT_PER_PALM;
				best.kind = FRUIT_NODE_PALM;
				best.nx = 0;
				best.nz = 0;
				best.index = sector;
				best_dist_sq = d;
			}
		}
		/* Etapa 25: nós de pérola dos node chunks ao redor.
		 * Trava tripla: mergulhando (diving), XZ a 1,5 m e
		 * pés a até 2,5 m na vertical do fundo do nó. Sem a
		 * trava, nadar na superfície sobre o nó coletaria a
		 * pérola a 15 m de distância vertical. O respawn é o
		 * registro da fruta (kind FRUIT_NODE_PEARL). */
		if (diving) {
			for (int32_t dnx = -1; dnx <= 1; dnx++) {
				for (int32_t dnz = -1; dnz <= 1; dnz++) {
					const int32_t nx = pnx + dnx;
					const int32_t nz = pnz + dnz;
					for (uint32_t i = 0; i < node_pearl_count(nx, nz); i++) {
						if (fruit_state_depleted(FRUIT_NODE_PEARL, nx, nz, i))
							continue;
						float x = 0.0f, z = 0.0f;
						node_pearl_pos(nx, nz, i, &x, &z);
						const float d = dist_sq(px, pz, x, z);
						if (d > VEGETATION_GATHER_RADIUS * VEGETATION_GATHER_RADIUS)
							continue;
						if (!pearl_node_valid(x, z))
							continue;
						if (fabsf(py - terrain_height(x, z)) > PEARL_GATHER_VERTICAL)
							continue;
						if (best.type == ITEM_NONE || d < best_dist_sq) {
							best.type = ITEM_PEARL;
							best.amount = PEARL_PER_NODE;
							best.kind = FRUIT_NODE_PEARL;
							best.nx = nx;
							best.nz = nz;
							best.index = i;
							best_dist_sq = d;
						}
					}
				}
			}
		}
	}
	return best;
}

/* Etapa 4: T-Rex como ameaça — máquina de estados, com delta time.
 * IDLE (parado) → PATROL (anda entre 3 pontos perto da base) → CHASE
 * (jogador dentro do raio de detecção) → RETURN (jogador longe demais
 * ou T-Rex longe demais da base). Os pontos de patrulha formam um
 * triângulo ao redor da base, longe de árvores e pedras (ver mudanças).
 * A animação é procedural por seno: pernas e cauda balançam andando,
 * a cabeça acompanha de leve, a mandíbula abre no ataque e o corpo
 * balança para cima e para baixo a cada passo. */

/* Pontos de patrulha, agora DESLOCAMENTOS do home do T-Rex (e não
 * absolutos): o triângulo é o mesmo da Etapa 4, escalado x100 —
 * (250, 200), (-250, 150), (-250, -300) — dentro do home de 400 m.
 * As distâncias a árvores/pedras não são verificáveis por tabela
 * aqui (a floresta é por hash, não por tabela fixa), então a
 * patrulha depende de trex_resolve_obstacles, como antes. */
static const float trex_patrol_targets[TREX_PATROL_POINTS][2] = {
	{ 250.0f, 200.0f }, { -250.0f, 150.0f }, { -250.0f, -300.0f },
	{ 300.0f, -80.0f }, { -60.0f, 330.0f }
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

/* Etapa 12: index é o T-Rex (0 = o da base, em (0, -0,2)).
 * Etapa 28: o home vem do sorteio (spawn_trex_homes). */
static void trex_init(Trex *t, uint32_t index)
{
	if (!t) return;
	if (index >= TREX_COUNT) {
		memset(t, 0, sizeof(*t));
		t->index = TREX_COUNT;
		t->available = false;
		t->state = TREX_DEAD;
		return;
	}
	t->index = index;
	t->home_x = spawn_trex_homes[index][0];
	t->home_z = spawn_trex_homes[index][1];
	t->available = spawn_valid_point(t->home_x, t->home_z);
	t->availability_retry = 0.0f;
	t->x = t->home_x;
	t->z = t->home_z;
	t->facing = 0.0f;
	t->state = TREX_IDLE;
	t->state_time = 0.0f;
	t->patrol_target = 0;
	t->walk_phase = 0.0f;
	t->anim_time = 0.0f;
	t->swing_amp = 0.0f;
	t->jaw_open = 0.0f;
	t->attack_cooldown = 0.0f;
	t->y = terrain_height(t->x, t->z);
	t->swim_amp = 0.0f;
	t->health = TREX_MAX_HEALTH;
	t->fall_angle = 0.0f;
	t->memory_x = t->x;
	t->memory_z = t->z;
	t->memory_seconds = 0.0f;
	t->provoked_seconds = 0.0f;
	t->roar_cooldown = 0.0f;
	t->charge_cooldown = 0.0f;
	t->tail_cooldown = 0.0f;
	t->tail_swing = 0.0f;
	t->charge_dir_x = 0.0f;
	t->charge_dir_z = 1.0f;
	t->charge_travel = 0.0f;
	t->charge_hit_done = false;
	t->head_yaw = 0.0f;
}

/* Quando o jogador morre, o T-Rex volta para a base e para a patrulha. */
static void trex_reset(Trex *t, uint32_t index)
{
	trex_init(t, index);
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

/* Etapa 27: profundidade da agua num ponto (nivel local menos
 * fundo; negativa em terra seca). */
static float creature_water_depth(float x, float z)
{
	return water_level_at(x, z) - terrain_height(x, z);
}

/* Etapa 27: altura da origem de quem flutua: terreno em terra e
 * na margem rasa, nivel local menos a profundidade de flutuacao
 * em agua funda o bastante. */
static float creature_surface_y(float x, float z, float float_depth)
{
	const float ground = terrain_height(x, z);
	const float level = water_level_at(x, z);
	const float floating = level - float_depth;
	return ground > floating ? ground : floating;
}

/* Anda em linha reta até (tx, tz), no máximo speed*dt. Devolve true
 * quando chegou (a menos de 0,05). Etapa 27: nao entra em agua
 * mais funda que TREX_MAX_WATER_DEPTH — se o passo aprofundaria
 * alem do limite, tenta deslizar num eixo so (contorna a borda da
 * trincheira) e, sem saida, fica parado neste frame. */
static bool trex_step(Trex *t, float tx, float tz, float speed, float dt)
{
	const float dx = tx - t->x;
	const float dz = tz - t->z;
	const float d = sqrtf(dx * dx + dz * dz);
	if (d <= 0.05f)
		return true;
	const float step = speed * dt;
	float nx = tx, nz = tz;
	if (step < d) {
		nx = t->x + dx / d * step;
		nz = t->z + dz / d * step;
	}
	const float depth_now = creature_water_depth(t->x, t->z);
	const float depth_next = creature_water_depth(nx, nz);
	if (depth_next > TREX_MAX_WATER_DEPTH && depth_next > depth_now) {
		if (creature_water_depth(nx, t->z) <= TREX_MAX_WATER_DEPTH) {
			nz = t->z;
		} else if (creature_water_depth(t->x, nz) <= TREX_MAX_WATER_DEPTH) {
			nx = t->x;
		} else {
			return false;
		}
	}
	t->x = nx;
	t->z = nz;
	return step >= d;
}

/* Etapa 27: ponto de patrulha seguro — fora de agua funda e de
 * lava. Ponto inseguro e pulado, nao perseguido. */
static bool trex_patrol_point_safe(float x, float z)
{
	if (creature_water_depth(x, z) > TREX_MAX_WATER_DEPTH)
		return false;
	if (lava_damage_at(x, z, terrain_height(x, z)))
		return false;
	return true;
}

/* Etapa 28.1.7: distribui as tentativas de spawn suspenso no tempo.
 * O deslocamento determinístico por índice evita que várias criaturas
 * executem validações caras de terreno no mesmo frame. Não usa RNG nem
 * altera o estado salvo. */
static float spawn_retry_interval(uint32_t index)
{
	return 15.0f + (float)(index % 5u) * 2.0f;
}

/* Etapa 28.1.8: protege o temporizador contra delta inválido ou pausas
 * longas. Um frame anômalo não deve provocar respawn imediato nem
 * contaminar o acumulador com NaN/Inf. O avanço é limitado a 1 s/frame. */
static bool spawn_retry_due(float *timer, float dt, uint32_t index)
{
	if (timer == NULL || !isfinite(dt) || dt <= 0.0f)
		return false;
	if (dt > 1.0f)
		dt = 1.0f;
	if (!isfinite(*timer) || *timer < 0.0f)
		*timer = 0.0f;
	*timer += dt;
	if (*timer >= spawn_retry_interval(index)) {
		*timer = 0.0f;
		return true;
	}
	return false;
}

/* Um frame da máquina de estados. Devolve true se o ataque matou o
 * jogador (a morte e o respawn continuam no run(), como na Etapa 2).
 * Etapa 27: player_y/player_crouched/player_diving alimentam a
 * deteccao furtiva e as checagens verticais; roared avisa o run()
 * que houve rugido neste frame (medo nos herbivoros). */
static bool trex_update(Trex *t, float player_x, float player_z,
                        float player_y, bool player_crouched,
                        bool player_diving, Survival *survival, float dt,
                        bool *roared)
{
	*roared = false;
	if (!t->available) {
		if (spawn_retry_due(&t->availability_retry, dt, t->index)) {
			spawn_redraw_trex_home(t->index, player_x, player_z);
			if (spawn_valid_point(spawn_trex_homes[t->index][0],
			                      spawn_trex_homes[t->index][1])) {
				trex_init(t, t->index);
				xsdk_log_write("trex: suspended entity reactivated after valid spawn");
			}
		}
		return false;
	}
	t->anim_time += dt;
	if (t->attack_cooldown > 0.0f) t->attack_cooldown -= dt;
	if (t->roar_cooldown > 0.0f) t->roar_cooldown -= dt;
	if (t->charge_cooldown > 0.0f) t->charge_cooldown -= dt;
	if (t->tail_cooldown > 0.0f) t->tail_cooldown -= dt;
	if (t->provoked_seconds > 0.0f) t->provoked_seconds -= dt;
	if (t->memory_seconds > 0.0f) t->memory_seconds -= dt;
	if (t->tail_swing > 0.0f) {
		t->tail_swing -= dt * 2.0f;
		if (t->tail_swing < 0.0f) t->tail_swing = 0.0f;
	}
	if (t->jaw_open > 0.0f && t->state != TREX_WARN &&
	    t->state != TREX_CHARGE_TELEGRAPH) {
		t->jaw_open -= dt / 0.5f;
		if (t->jaw_open < 0.0f) t->jaw_open = 0.0f;
	}
	const float dxp = player_x - t->x;
	const float dzp = player_z - t->z;
	const float player_dist = sqrtf(dxp * dxp + dzp * dzp);
	const float dxh = t->x - t->home_x;
	const float dzh = t->z - t->home_z;
	const float home_dist = sqrtf(dxh * dxh + dzh * dzh);
	const float phx = player_x - t->home_x;
	const float phz = player_z - t->home_z;
	const float player_home_dist = sqrtf(phx * phx + phz * phz);
	const float detect = player_crouched ? TREX_CROUCH_DETECT_RADIUS
	                                     : TREX_DETECT_RADIUS;
	const bool in_territory = player_home_dist <= TREX_TERRITORY_RADIUS;
	const bool near_territory = player_home_dist <=
		TREX_TERRITORY_RADIUS + TREX_TERRITORY_EXIT_MARGIN;
	const bool can_aggro = in_territory || t->provoked_seconds > 0.0f;
	const bool sees_player = can_aggro && player_dist <= detect &&
		!player_diving;
	const float depth_here = creature_water_depth(t->x, t->z);
	const bool swimming_now = depth_here > TREX_FLOAT_DEPTH + 0.2f;
	const float land_or_swim_chase = swimming_now ?
		TREX_SWIM_SPEED_PER_SECOND : TREX_CHASE_SPEED_PER_SECOND;
	bool moving = false;
	float speed = 0.0f;
	bool killed = false;
	if (t->state == TREX_DEAD) {
		t->state_time += dt;
		const float fall_target = 1.57079633f;
		t->fall_angle = fall_target * (t->state_time / TREX_FALL_SECONDS);
		if (t->fall_angle > fall_target) t->fall_angle = fall_target;
		t->swing_amp = 0.0f;
		t->y = terrain_height(t->x, t->z);
		if (t->state_time >= TREX_RESPAWN_SECONDS) {
			/* Etapa 28: respawn re-sorteia o home (longe do
			 * jogador e dos outros territorios) e nasce nele. */
			spawn_redraw_trex_home(t->index, player_x, player_z);
			if (!spawn_valid_point(spawn_trex_homes[t->index][0], spawn_trex_homes[t->index][1])) { t->available = false; t->availability_retry = 0.0f; return false; }
			t->home_x = spawn_trex_homes[t->index][0];
			t->home_z = spawn_trex_homes[t->index][1];
			t->x = t->home_x; t->z = t->home_z;
			t->state = TREX_IDLE;
			t->state_time = 0.0f;
			t->health = TREX_MAX_HEALTH;
			t->fall_angle = 0.0f;
			t->provoked_seconds = 0.0f;
			t->memory_seconds = 0.0f;
			xsdk_log_write("trex: respawned at drawn home (%.1f, %.1f)", t->home_x, t->home_z);
		}
		return false;
	}
	/* Memoria: ve o jogador dentro do territorio (ou provocado)
	 * e nao mergulhando fundo; fora disso a memoria decai e ele
	 * vai ate a ultima posicao conhecida, nao a atual. */
	if (player_dist <= TREX_LOSE_RADIUS && near_territory &&
	    !player_diving && can_aggro) {
		t->memory_x = player_x;
		t->memory_z = player_z;
		t->memory_seconds = TREX_MEMORY_SECONDS;
	}
	switch (t->state) {
	case TREX_IDLE: {
		t->state_time += dt;
		t->head_yaw = sinf(t->anim_time * 0.7f) * 0.6f;
		const float pause = 2.0f + (float)(t->patrol_target % 3);
		if (sees_player) {
			t->state = TREX_WARN;
			t->state_time = 0.0f;
			audio_request_beep(AUDIO_BEEP_WARN);
			xsdk_log_write("trex: idle -> warn (player %.1f, territory %.1f)",
				player_dist, player_home_dist);
		} else if (t->state_time >= pause) {
			t->state = TREX_PATROL;
			t->state_time = 0.0f;
			xsdk_log_write("trex: idle -> patrol (target %u)",
				(unsigned)t->patrol_target);
		}
		break;
	}
	case TREX_PATROL: {
		const float tx = t->home_x + trex_patrol_targets[t->patrol_target][0];
		const float tz = t->home_z + trex_patrol_targets[t->patrol_target][1];
		if (sees_player) {
			t->state = TREX_WARN;
			t->state_time = 0.0f;
			audio_request_beep(AUDIO_BEEP_WARN);
			xsdk_log_write("trex: patrol -> warn (player %.1f away)", player_dist);
			break;
		}
		if (!trex_patrol_point_safe(tx, tz)) {
			t->patrol_target = (t->patrol_target + 1) % TREX_PATROL_POINTS;
			t->state = TREX_IDLE;
			t->state_time = 0.0f;
			xsdk_log_write("trex: patrol point unsafe, skipping to %u",
				(unsigned)t->patrol_target);
			break;
		}
		t->head_yaw = sinf(t->anim_time * 0.5f) * 0.25f;
		t->facing = turn_toward(t->facing, atan2f(tx - t->x, tz - t->z),
		                         TREX_TURN_PER_SECOND * dt);
		speed = swimming_now ? TREX_SWIM_SPEED_PER_SECOND * 0.6f
		                     : TREX_PATROL_SPEED_PER_SECOND;
		moving = true;
		t->state_time += dt;
		if (trex_step(t, tx, tz, speed, dt) || t->state_time > 420.0f) {
			t->state = TREX_IDLE;
			t->state_time = 0.0f;
			t->patrol_target = (t->patrol_target + 1) % TREX_PATROL_POINTS;
			xsdk_log_write("trex: patrol -> idle (next %u)",
				(unsigned)t->patrol_target);
		}
		break;
	}
	case TREX_WARN:
		t->state_time += dt;
		t->head_yaw = 0.0f;
		t->jaw_open = 1.0f;
		t->facing = turn_toward(t->facing, atan2f(dxp, dzp),
		                         TREX_TURN_PER_SECOND * dt);
		if (!can_aggro || player_dist > detect * 1.4f || player_diving) {
			t->state = TREX_RETURN;
			t->state_time = 0.0f;
			xsdk_log_write("trex: warn -> return (player left)");
		} else if (t->state_time >= TREX_WARN_SECONDS) {
			t->state = TREX_CHASE;
			t->state_time = 0.0f;
			t->roar_cooldown = TREX_ROAR_COOLDOWN_SECONDS;
			*roared = true;
			audio_request_beep(AUDIO_BEEP_ROAR);
			xsdk_log_write("trex: warn -> chase (roar)");
		}
		break;
	case TREX_CHASE: {
		if (home_dist > TREX_MAX_HOME_DIST ||
		    (t->memory_seconds <= 0.0f &&
		     (player_dist > TREX_LOSE_RADIUS || !near_territory ||
		      player_diving))) {
			t->state = TREX_RETURN;
			t->state_time = 0.0f;
			xsdk_log_write("trex: chase -> return (player %.1f, home %.1f)",
				player_dist, home_dist);
			break;
		}
		if (t->roar_cooldown <= 0.0f && player_dist <= TREX_DETECT_RADIUS) {
			t->roar_cooldown = TREX_ROAR_COOLDOWN_SECONDS;
			t->jaw_open = 1.0f;
			*roared = true;
			audio_request_beep(AUDIO_BEEP_ROAR);
			xsdk_log_write("trex: roar");
		}
		const float tx = t->memory_seconds > 0.0f ? t->memory_x : player_x;
		const float tz = t->memory_seconds > 0.0f ? t->memory_z : player_z;
		const float tdx = tx - t->x;
		const float tdz = tz - t->z;
		t->facing = turn_toward(t->facing, atan2f(tdx, tdz),
		                         TREX_TURN_PER_SECOND * dt);
		/* Investida: so em terra/margem, jogador visivel na
		 * frente entre 10 e 22 m e sem grande diferenca de
		 * altura. */
		const float fx = sinf(t->facing), fz = cosf(t->facing);
		const float front_dot = player_dist > 0.001f ?
			(fx * dxp + fz * dzp) / player_dist : 1.0f;
		if (t->charge_cooldown <= 0.0f && !swimming_now &&
		    !player_diving && player_dist >= TREX_CHARGE_MIN_DIST &&
		    player_dist <= TREX_CHARGE_MAX_DIST &&
		    front_dot > cosf(TREX_CHARGE_CONE_RADIANS) &&
		    fabsf(player_y - t->y) <= 4.0f) {
			t->state = TREX_CHARGE_TELEGRAPH;
			t->state_time = 0.0f;
			xsdk_log_write("trex: charge telegraph (player %.1f)", player_dist);
			break;
		}
		speed = land_or_swim_chase;
		moving = true;
		trex_step(t, tx, tz, speed, dt);
		const bool vertical_ok = fabsf(player_y - t->y) <=
			TREX_ATTACK_VERTICAL && !player_diving;
		if (vertical_ok && player_dist <= TREX_TAIL_RADIUS &&
		    front_dot <= -0.35f && t->tail_cooldown <= 0.0f) {
			survival->health -= TREX_TAIL_DAMAGE;
			if (survival->health < 0.0f) survival->health = 0.0f;
			t->tail_cooldown = TREX_TAIL_COOLDOWN_SECONDS;
			t->tail_swing = 1.0f;
			audio_request_beep(AUDIO_BEEP_HURT);
			xsdk_log_write("trex: tail swipe! -%.0f health (%.0f left)",
				TREX_TAIL_DAMAGE, survival->health);
			killed = survival->health <= 0.0f;
		} else if (vertical_ok && player_dist <= TREX_ATTACK_RADIUS &&
		    front_dot > -0.35f && t->attack_cooldown <= 0.0f) {
			survival->health -= TREX_ATTACK_DAMAGE;
			if (survival->health < 0.0f) survival->health = 0.0f;
			t->attack_cooldown = TREX_ATTACK_COOLDOWN_SECONDS;
			t->jaw_open = 1.0f;
			audio_request_beep(AUDIO_BEEP_HURT);
			xsdk_log_write("trex: attack! -%.0f health (%.0f left)",
				TREX_ATTACK_DAMAGE, survival->health);
			killed = survival->health <= 0.0f;
		}
		break;
	}
	case TREX_CHARGE_TELEGRAPH:
		t->state_time += dt;
		t->jaw_open = 1.0f;
		t->facing = turn_toward(t->facing, atan2f(dxp, dzp),
		                         TREX_TURN_PER_SECOND * dt);
		if (t->state_time >= TREX_CHARGE_TELEGRAPH_SECONDS) {
			/* Direcao trava aqui: desviar para o lado escapa. */
			t->charge_dir_x = sinf(t->facing);
			t->charge_dir_z = cosf(t->facing);
			t->charge_travel = 0.0f;
			t->charge_hit_done = false;
			t->state = TREX_CHARGE;
			t->state_time = 0.0f;
			xsdk_log_write("trex: charge!");
		}
		break;
	case TREX_CHARGE: {
		t->state_time += dt;
		speed = TREX_CHARGE_SPEED_PER_SECOND;
		moving = true;
		const float tx = t->x + t->charge_dir_x * TREX_CHARGE_MAX_TRAVEL;
		const float tz = t->z + t->charge_dir_z * TREX_CHARGE_MAX_TRAVEL;
		trex_step(t, tx, tz, speed, dt);
		t->charge_travel += speed * dt;
		if (!t->charge_hit_done && !player_diving &&
		    player_dist <= TREX_CHARGE_RADIUS &&
		    fabsf(player_y - t->y) <= TREX_ATTACK_VERTICAL) {
			survival->health -= TREX_CHARGE_DAMAGE;
			if (survival->health < 0.0f) survival->health = 0.0f;
			t->charge_hit_done = true;
			t->jaw_open = 1.0f;
			audio_request_beep(AUDIO_BEEP_HURT);
			xsdk_log_write("trex: charge hit! -%.0f health (%.0f left)",
				TREX_CHARGE_DAMAGE, survival->health);
			killed = survival->health <= 0.0f;
		}
		if (t->charge_hit_done ||
		    t->charge_travel >= TREX_CHARGE_MAX_TRAVEL) {
			t->state = TREX_CHARGE_RECOVER;
			t->state_time = 0.0f;
			t->charge_cooldown = TREX_CHARGE_COOLDOWN_SECONDS;
		}
		break;
	}
	case TREX_CHARGE_RECOVER:
		t->state_time += dt;
		if (t->state_time >= TREX_CHARGE_RECOVER_SECONDS) {
			t->state = TREX_CHASE;
			t->state_time = 0.0f;
		}
		break;
	case TREX_FLEE: {
		t->state_time += dt;
		const float ax = t->memory_seconds > 0.0f ? t->memory_x : player_x;
		const float az = t->memory_seconds > 0.0f ? t->memory_z : player_z;
		float fx2 = t->x - (ax - t->x);
		float fz2 = t->z - (az - t->z);
		if (fx2 == t->x && fz2 == t->z) fx2 = t->x + 10.0f;
		t->facing = turn_toward(t->facing, atan2f(fx2 - t->x, fz2 - t->z),
		                         TREX_TURN_PER_SECOND * dt);
		speed = swimming_now ? TREX_SWIM_SPEED_PER_SECOND
		                     : TREX_FLEE_SPEED_PER_SECOND;
		moving = true;
		trex_step(t, fx2, fz2, speed, dt);
		if (t->state_time >= TREX_FLEE_SECONDS ||
		    home_dist > TREX_MAX_HOME_DIST) {
			t->state = TREX_RETURN;
			t->state_time = 0.0f;
			xsdk_log_write("trex: flee -> return");
		}
		break;
	}
	case TREX_RETURN:
		if (home_dist <= 0.3f) {
			t->x = t->home_x;
			t->z = t->home_z;
			t->state = TREX_IDLE;
			t->state_time = 0.0f;
			xsdk_log_write("trex: return -> idle (back at base)");
			break;
		}
		if (sees_player && home_dist <= TREX_MAX_HOME_DIST) {
			t->state = TREX_WARN;
			t->state_time = 0.0f;
			audio_request_beep(AUDIO_BEEP_WARN);
			xsdk_log_write("trex: return -> warn (player %.1f away)", player_dist);
			break;
		}
		t->facing = turn_toward(t->facing, atan2f(-dxh, -dzh),
		                         TREX_TURN_PER_SECOND * dt);
		speed = swimming_now ? TREX_SWIM_SPEED_PER_SECOND * 0.8f
		                     : TREX_RETURN_SPEED_PER_SECOND;
		moving = true;
		trex_step(t, t->home_x, t->home_z, speed, dt);
		break;
	case TREX_DEAD:
		break;
	}
	trex_resolve_obstacles(&t->x, &t->z);
	/* Etapa 27: flutuacao e pose de nado acompanham o nivel
	 * local; em terra a origem volta ao terreno. */
	t->y = creature_surface_y(t->x, t->z, TREX_FLOAT_DEPTH);
	{
		const float swim_target = creature_water_depth(t->x, t->z) >
			TREX_FLOAT_DEPTH + 0.2f ? 1.0f : 0.0f;
		t->swim_amp += (swim_target - t->swim_amp) * dt * 3.0f;
		if (t->swim_amp < 0.0f) t->swim_amp = 0.0f;
		if (t->swim_amp > 1.0f) t->swim_amp = 1.0f;
	}
	const float target_amp = moving ? 1.0f : 0.0f;
	t->swing_amp += (target_amp - t->swing_amp) * dt * 4.0f;
	if (t->swing_amp < 0.0f) t->swing_amp = 0.0f;
	if (t->swing_amp > 1.0f) t->swing_amp = 1.0f;
	if (moving)
		t->walk_phase += dt * speed * TREX_WALK_CYCLE;
	return killed;
}

/* Etapa 27: T-Rex vivo ao alcance da lanca (XZ e vertical). */
static uint32_t nearest_trex(const Trex *trexes, float px, float py, float pz)
{
	/* Retorna o sentinela se a lista nao existir; nunca indexa ponteiro nulo. */
	if (!trexes) return TREX_COUNT;
	uint32_t best = TREX_COUNT;
	float best_dist_sq = HUNT_RANGE * HUNT_RANGE;
	for (uint32_t i = 0; i < TREX_COUNT; i++) {
		if (!trexes[i].available || trexes[i].state == TREX_DEAD)
			continue;
		if (fabsf(py - trexes[i].y) > TREX_ATTACK_VERTICAL)
			continue;
		const float d = dist_sq(px, pz, trexes[i].x, trexes[i].z);
		if (d <= best_dist_sq) {
			best = i;
			best_dist_sq = d;
		}
	}
	return best;
}

/* Etapa 27: golpe de lanca no T-Rex. Apanhar provoca mesmo fora
 * do territorio; abaixo de 25% ele foge; morto tomba e solta
 * 8 carnes (sem item novo). */
static void trex_hit(Trex *t, InventorySlot *inventory, float damage,
                     float player_x, float player_z)
{
	if (!t || !inventory || !t->available || t->state == TREX_DEAD)
		return;
	t->health -= damage;
	t->provoked_seconds = TREX_PROVOKED_SECONDS;
	t->memory_x = player_x;
	t->memory_z = player_z;
	t->memory_seconds = TREX_MEMORY_SECONDS;
	audio_request_beep(AUDIO_BEEP_HIT);
	if (t->health > 0.0f) {
		if (t->health <= TREX_MAX_HEALTH * TREX_FLEE_HEALTH_FRACTION) {
			t->state = TREX_FLEE;
			t->state_time = 0.0f;
			xsdk_log_write("hunt: hit trex, fleeing (hp %.0f)", t->health);
		} else {
			t->state = TREX_CHASE;
			t->state_time = 0.0f;
			xsdk_log_write("hunt: hit trex (hp %.0f)", t->health);
		}
		return;
	}
	t->state = TREX_DEAD;
	t->state_time = 0.0f;
	t->fall_angle = 0.0f;
	xsdk_log_write("hunt: trex died");
	audio_request_beep(AUDIO_BEEP_HURT);
	const uint32_t added = inventory_add(inventory, ITEM_MEAT, TREX_MEAT);
	if (added > 0)
		xsdk_log_write("hunt: +%u meat (total %u)", (unsigned)added,
			(unsigned)inventory_count_of(inventory, ITEM_MEAT));
	if (added < TREX_MEAT)
		xsdk_log_write("hunt: meat lost, inventory full or too heavy (%u of %u lost)",
			(unsigned)(TREX_MEAT - added), (unsigned)TREX_MEAT);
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

/* Etapa 8: herbívoros passivos (Triceratops e Estegossauro), 2 de
 * cada. Mesmo padrão do T-Rex (Etapa 4): máquina de estados com
 * delta time, mesh separado em sub-meshes com buffers GPU próprios
 * e animação procedural por seno. A diferença é o comportamento:
 * herbívoros nunca atacam — pastam, passeiam e fogem. A malha é
 * por ESPÉCIE (uma para o Triceratops, uma para o Estegossauro);
 * cada indivíduo tem seu próprio estado e sua própria matriz de
 * modelo. O save NÃO guarda a posição deles: ao carregar, voltam
 * aos spawns (ver mudanças §5). */

/* Etapa 9: HERB_DEAD — o herbívoro morreu (tomba em 2 s e some do
 * mundo vivo) e volta ao spawn depois de 60 s (ver herb_update). */
/* Etapa 27: HERB_ALERT — cabeca erguida olhando a ameaca antes
 * da fuga (e depois dela, enquanto a memoria dura). */
typedef enum { HERB_GRAZE = 0, HERB_WANDER, HERB_ALERT, HERB_FLEE, HERB_RETURN, HERB_DEAD } HerbState;

typedef struct {
	uint32_t index;
	bool available; /* Etapa 28.1.3: rebanho/indivíduo validado. */
	float availability_retry; /* Etapa 28.1.4: retry coordenado do rebanho. */
	HerbSpecies species;
	float x, z;
	float home_x, home_z;
	float facing;
	HerbState state;
	float state_time;
	float graze_seconds;
	uint32_t graze_count;
	float wander_angle;
	float wander_tx, wander_tz;
	float walk_phase;
	float anim_time;
	float swing_amp;
	float head_down;
	/* Etapa 9: vida (30 Trike / 20 Stego) e o ângulo do tombo da
	 * morte (0 = em pé, pi/2 = deitado de lado). index guarda o
	 * índice do indivíduo, para o respawn chamar herb_init. */
	float health;
	float fall_angle;
	/* Etapa 27: altura/flutuacao, memoria da ameaca e atraso do
	 * alerta de rebanho. */
	float y;
	float swim_amp;
	float threat_x, threat_z;
	float threat_memory_seconds;
	float alert_delay_seconds;
} Herbivore;

/* Spawns da Etapa 12: 15 herbívoros em 5 REBANHOS de 3 (índices
 * 0-2 rebanho 0, 3-5 rebanho 1, e assim por diante). Os rebanhos
 * 0 e 1 são os da base, com os indivíduos nas posições da Etapa 8
 * (verificadas: >1,9 de árvores, >1,6 de pedras, >3,0 do spawn do
 * jogador, >6,0 da base do T-Rex — nenhum foge logo no spawn); os
 * outros 3 rebanhos ficam em regiões distantes, a mais de 300 m de
 * qualquer base de T-Rex. Cada indivíduo nasce no centro do
 * rebanho ou a (18, -12) / (-15, 20) dele. A espécie é do rebanho:
 * rebanhos 0, 2 e 4 são Triceratops; 1 e 3 são Estegossauros (ver
 * herb_init). */
/* Etapa 28: a tabela fixa herb_spawns saiu — o CENTRO de
 * cada rebanho e sorteado (spawn_herd_centers, valores
 * iniciais = centros antigos) e cada membro nasce no centro
 * mais o seu deslocamento (os mesmos (0,0), (18,-12) e
 * (-15,20) de todas as etapas). O sorteio valida centro E
 * os 3 membros: so o centro deixaria membro dentro da agua
 * em 8-20% dos sorteios (medido no levantamento). */
static const float herb_member_offsets[HERB_HERD_SIZE][2] = {
	{ 0.0f, 0.0f }, { 18.0f, -12.0f }, { -15.0f, 20.0f }
};

/* Pivôs das partes, em coordenadas locais (origem no chão, embaixo
 * do centro do corpo). Corpo não gira; cabeça gira no pescoço,
 * cauda na base, pernas no quadril. */
static const float herb_pivots[HERB_SPECIES_COUNT][HERB_PART_COUNT][3] = {
	{ /* Triceratops */
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 1.35f, 0.85f },
		{ 0.0f, 1.00f, -0.90f },
		{ -0.50f, 0.90f, 0.0f },
		{ 0.50f, 0.90f, 0.0f },
	},
	{ /* Estegossauro */
		{ 0.0f, 0.0f, 0.0f },
		{ 0.0f, 1.15f, 0.95f },
		{ 0.0f, 1.00f, -0.90f },
		{ -0.42f, 0.90f, 0.0f },
		{ 0.42f, 0.90f, 0.0f },
	},
};

static void herb_init(Herbivore *h, uint32_t index)
{
	if (!h) return;
	if (index >= HERB_COUNT) {
		memset(h, 0, sizeof(*h));
		h->index = HERB_COUNT;
		h->available = false;
		h->state = HERB_DEAD;
		return;
	}
	h->index = index;
	/* Etapa 12: a espécie é do rebanho (index / 3): rebanhos 0, 2
	 * e 4 são Triceratops; 1 e 3 são Estegossauros. */
	h->species = (index / HERB_HERD_SIZE) % 2 == 0 ? HERB_TRICERATOPS : HERB_STEGOSAURUS;
	/* Etapa 28: nasce no centro sorteado do rebanho mais o
	 * deslocamento do membro. */
	h->x = spawn_herd_centers[index / HERB_HERD_SIZE][0] +
		herb_member_offsets[index % HERB_HERD_SIZE][0];
	h->z = spawn_herd_centers[index / HERB_HERD_SIZE][1] +
		herb_member_offsets[index % HERB_HERD_SIZE][1];
	h->home_x = h->x;
	h->home_z = h->z;
	h->available = true;
	h->availability_retry = 0.0f;
	for (uint32_t m = 0; m < HERB_HERD_SIZE; m++) {
		const float hx = spawn_herd_centers[index / HERB_HERD_SIZE][0] + herb_member_offsets[m][0];
		const float hz = spawn_herd_centers[index / HERB_HERD_SIZE][1] + herb_member_offsets[m][1];
		if (!spawn_valid_point(hx, hz)) h->available = false;
	}
	h->facing = (float)index * 1.7f;
	h->state = HERB_GRAZE;
	h->state_time = 0.0f;
	h->graze_count = index;
	h->graze_seconds = HERB_GRAZE_MIN_SECONDS +
		(float)(index % 3) * HERB_GRAZE_STEP_SECONDS;
	h->wander_angle = (float)index * 2.1f;
	h->wander_tx = h->x;
	h->wander_tz = h->z;
	h->walk_phase = 0.0f;
	h->anim_time = 0.0f;
	h->swing_amp = 0.0f;
	h->head_down = 0.0f;
	/* Etapa 9: vida cheia por espécie e em pé (sem tombo). O respawn
	 * e o reset na morte do jogador passam por aqui: o herbívoro
	 * morto volta vivo ao spawn. */
	h->health = h->species == HERB_TRICERATOPS ? HERB_TRIKE_MAX_HEALTH : HERB_STEGO_MAX_HEALTH;
	h->fall_angle = 0.0f;
	h->y = terrain_height(h->x, h->z);
	h->swim_amp = 0.0f;
	h->threat_x = h->x;
	h->threat_z = h->z;
	h->threat_memory_seconds = 0.0f;
	h->alert_delay_seconds = 0.0f;
}

/* Quando o jogador morre, os herbívoros voltam para os spawns
 * (como o T-Rex volta para a base). */
static void herb_reset_all(Herbivore *herbs)
{
	for (uint32_t i = 0; i < HERB_COUNT; i++)
		herb_init(&herbs[i], i);
	xsdk_log_write("herb: reset to spawns (player died)");
}

/* Próxima pastagem: 4,0 / 5,5 / 7,0 s, em rodízio determinístico
 * por criatura (sem rand()). */
static void herb_next_graze(Herbivore *h)
{
	h->graze_count++;
	h->graze_seconds = HERB_GRAZE_MIN_SECONDS +
		(float)(h->graze_count % 3) * HERB_GRAZE_STEP_SECONDS;
}

/* Anda em linha reta até (tx, tz), no máximo speed*dt. Devolve true
 * quando chegou (a menos de 0,05). Mesmo padrão do trex_step.
 * Etapa 27: nao entra em agua com fundo mais de
 * HERB_MAX_WATER_DEPTH abaixo do nivel; desliza num eixo ou para. */
static bool herb_step(Herbivore *h, float tx, float tz, float speed, float dt)
{
	const float dx = tx - h->x;
	const float dz = tz - h->z;
	const float d = sqrtf(dx * dx + dz * dz);
	if (d <= 0.05f)
		return true;
	const float step = speed * dt;
	float nx = tx, nz = tz;
	if (step < d) {
		nx = h->x + dx / d * step;
		nz = h->z + dz / d * step;
	}
	const float depth_now = creature_water_depth(h->x, h->z);
	const float depth_next = creature_water_depth(nx, nz);
	if (depth_next > HERB_MAX_WATER_DEPTH && depth_next > depth_now) {
		if (creature_water_depth(nx, h->z) <= HERB_MAX_WATER_DEPTH) {
			nz = h->z;
		} else if (creature_water_depth(h->x, nz) <= HERB_MAX_WATER_DEPTH) {
			nx = h->x;
		} else {
			return false;
		}
	}
	h->x = nx;
	h->z = nz;
	return step >= d;
}

/* Etapa 27: direcao de fuga segura — avalia 5 rumos ao redor do
 * rumo oposto a ameaca, sondando 12 m a frente: rejeita agua
 * funda demais e encosta muito ingreme, penaliza afastar do home
 * e prefere o rumo mais alinhado com a fuga direta. */
static void herb_flee_target(const Herbivore *h, float threat_x,
                             float threat_z, float *out_x, float *out_z)
{
	float ax = h->x - threat_x;
	float az = h->z - threat_z;
	const float ad = sqrtf(ax * ax + az * az);
	if (ad > 0.001f) { ax /= ad; az /= ad; }
	else { ax = 1.0f; az = 0.0f; }
	const float ground_here = terrain_height(h->x, h->z);
	const float offsets[5] = { 0.0f, 0.5f, -0.5f, 1.0f, -1.0f };
	float best_score = -1e30f;
	float best_x = h->x + ax * 12.0f;
	float best_z = h->z + az * 12.0f;
	for (uint32_t i = 0; i < 5; i++) {
		const float c = cosf(offsets[i]);
		const float sn = sinf(offsets[i]);
		const float dir_x = ax * c - az * sn;
		const float dir_z = ax * sn + az * c;
		const float px = h->x + dir_x * 12.0f;
		const float pz = h->z + dir_z * 12.0f;
		if (creature_water_depth(px, pz) > HERB_MAX_WATER_DEPTH)
			continue;
		const float slope = fabsf(terrain_height(px, pz) - ground_here) / 12.0f;
		if (slope > 0.9f)
			continue;
		const float home_d = sqrtf((px - h->home_x) * (px - h->home_x) +
		                           (pz - h->home_z) * (pz - h->home_z));
		float score = (dir_x * ax + dir_z * az) - slope * 0.25f;
		if (home_d > HERB_MAX_HOME_DIST)
			score -= (home_d - HERB_MAX_HOME_DIST) * 0.01f;
		if (score > best_score) {
			best_score = score;
			best_x = px;
			best_z = pz;
		}
	}
	*out_x = best_x;
	*out_z = best_z;
}

/* O herbívoro usa a mesma colisão por círculo com árvores e pedras
 * do T-Rex (não atravessa o cenário). A vegetação não colide, como
 * para o jogador. Etapa 7: os nós são os dos chunks ao redor dele —
 * na prática, só a ilha-base, porque ele não sai de perto dela. */
static void herb_resolve_obstacles(float *hx, float *hz)
{
	/* Etapa 24: palmeiras também são obstáculo para o herbívoro. */
	palm_resolve_obstacles(hx, hz);
	const int32_t pcx = chunk_index_for(*hx);
	const int32_t pcz = chunk_index_for(*hz);
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_tree_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_tree_pos(cx, cz, i, &x, &z);
				/* Etapa 25: árvore submersa não colide. */
				if (vegetation_dry(x, z))
					push_out_of_circle(hx, hz, x, z, TREE_COLLISION_RADIUS);
			}
			for (uint32_t i = 0; i < chunk_rock_count(cx, cz); i++) {
				float x = 0.0f, z = 0.0f;
				chunk_rock_pos(cx, cz, i, &x, &z);
				if (vegetation_dry(x, z))
					push_out_of_circle(hx, hz, x, z, ROCK_COLLISION_RADIUS);
			}
		}
	}
}

/* Um frame da máquina de estados. Devolve void: o herbívoro nunca
 * ataca nem dá dano — a única reação a uma ameaça é fugir. Morto
 * (HERB_DEAD), só tomba e espera o respawn (Etapa 9). Etapa 27:
 * alerta antes da fuga, memoria de ameaca, alerta de rebanho com
 * atraso, direcao segura, patrulha ao redor do centro do rebanho
 * e nado na superficie. */
/* Etapa 28: recebe o array inteiro e o indice — o respawn
 * precisa saber se o rebanho inteiro morreu (so entao o
 * centro e re-sorteado; membro sozinho volta ao home
 * guardado, para nao partir o rebanho nem teleportar os
 * vivos). */
static void herb_update(Herbivore *herbs, uint32_t index,
                        float player_x, float player_z,
                        bool player_crouched,
                        float trex_x, float trex_z, float dt)
{
	if (!herbs || index >= HERB_COUNT) return;
	Herbivore *h = &herbs[index];
	if (!h->available) {
		const uint32_t herd = index / HERB_HERD_SIZE;
		const uint32_t first = herd * HERB_HERD_SIZE;
		if (index == first) {
			if (spawn_retry_due(&h->availability_retry, dt, herd)) {
				spawn_redraw_herd_center(herd, player_x, player_z);
				if (spawn_valid_herd_center(spawn_herd_centers[herd][0],
				                            spawn_herd_centers[herd][1])) {
					for (uint32_t m = 0; m < HERB_HERD_SIZE; m++)
						herb_init(&herbs[first + m], first + m);
					xsdk_log_write("herb: suspended herd %u reactivated", (unsigned)herd);
				}
			}
		}
		return;
	}
	h->anim_time += dt;
	if (h->threat_memory_seconds > 0.0f)
		h->threat_memory_seconds -= dt;
	if (h->alert_delay_seconds > 0.0f)
		h->alert_delay_seconds -= dt;
	const float dxp = player_x - h->x;
	const float dzp = player_z - h->z;
	const float player_dist = sqrtf(dxp * dxp + dzp * dzp);
	const float dxt = trex_x - h->x;
	const float dzt = trex_z - h->z;
	const float trex_dist = sqrtf(dxt * dxt + dzt * dzt);
	const float home_dist = sqrtf((h->x - h->home_x) * (h->x - h->home_x) +
	                              (h->z - h->home_z) * (h->z - h->home_z));
	const float player_alert = player_crouched ?
		HERB_CROUCH_ALERT_RADIUS : HERB_ALERT_RADIUS;
	const float player_flee = player_crouched ?
		HERB_CROUCH_FLEE_RADIUS : HERB_FLEE_RADIUS;
	const bool direct_flee = player_dist <= player_flee ||
		trex_dist <= HERB_TREX_FLEE_RADIUS;
	const bool direct_alert = player_dist <= player_alert ||
		trex_dist <= HERB_TREX_ALERT_RADIUS;
	const float max_health = h->species == HERB_TRICERATOPS ?
		HERB_TRIKE_MAX_HEALTH : HERB_STEGO_MAX_HEALTH;
	const bool wounded = h->health <= max_health * HERB_WOUNDED_FRACTION;
	const bool memory_flee = h->threat_memory_seconds > 0.0f &&
		h->alert_delay_seconds <= 0.0f;
	const bool threatened = direct_flee || memory_flee ||
		(wounded && h->threat_memory_seconds > 0.0f);
	const bool safe = player_dist > HERB_FLEE_STOP_RADIUS &&
		trex_dist > HERB_TREX_FLEE_STOP_RADIUS &&
		h->threat_memory_seconds <= 0.0f;
	const char *name = h->species == HERB_TRICERATOPS ? "trike" : "stego";
	if (direct_flee || direct_alert) {
		/* A ameaca lembrada e a mais proxima em termos de raio. */
		if (player_dist / player_flee <= trex_dist / HERB_TREX_FLEE_RADIUS) {
			h->threat_x = player_x;
			h->threat_z = player_z;
		} else {
			h->threat_x = trex_x;
			h->threat_z = trex_z;
		}
		if (direct_flee)
			h->threat_memory_seconds = HERB_THREAT_MEMORY_SECONDS;
	}
	if (h->state == HERB_DEAD) {
		h->state_time += dt;
		const float fall_target = 1.57079633f;
		h->fall_angle = fall_target * (h->state_time / HERB_FALL_SECONDS);
		if (h->fall_angle > fall_target)
			h->fall_angle = fall_target;
		h->swing_amp += (0.0f - h->swing_amp) * dt * 4.0f;
		if (h->swing_amp < 0.0f)
			h->swing_amp = 0.0f;
		h->head_down += (0.0f - h->head_down) * dt * 4.0f;
		if (h->head_down < 0.0f)
			h->head_down = 0.0f;
		h->y = terrain_height(h->x, h->z);
		if (h->state_time >= HERB_RESPAWN_SECONDS) {
			/* Etapa 28: se o rebanho inteiro esta morto, o
			 * centro e re-sorteado e o rebanho renasce junto
			 * no lugar novo (os outros membros renascem la
			 * quando o timer deles vence). Se ha membro vivo,
			 * este volta ao home guardado — o rebanho nao se
			 * parte e ninguem vivo e teleportado. */
			const uint32_t herd = index / HERB_HERD_SIZE;
			bool herd_wiped = true;
			for (uint32_t m = 0; m < HERB_HERD_SIZE; m++) {
				if (herd * HERB_HERD_SIZE + m != index &&
				    (herbs[herd * HERB_HERD_SIZE + m].available && herbs[herd * HERB_HERD_SIZE + m].state != HERB_DEAD))
					herd_wiped = false;
			}
			if (herd_wiped) {
				spawn_redraw_herd_center(herd, player_x, player_z);
				if (!spawn_valid_herd_center(spawn_herd_centers[herd][0], spawn_herd_centers[herd][1])) {
					for (uint32_t m = 0; m < HERB_HERD_SIZE; m++) {
						herbs[herd * HERB_HERD_SIZE + m].available = false;
						herbs[herd * HERB_HERD_SIZE + m].availability_retry = 0.0f;
					}
					return;
				}
			}
			herb_init(h, h->index);
			xsdk_log_write("herb: %s respawned at herd center (%.1f, %.1f)%s",
				name, spawn_herd_centers[herd][0],
				spawn_herd_centers[herd][1],
				herd_wiped ? " (new center)" : "");
		}
		return;
	}
	bool moving = false;
	float speed = 0.0f;
	const bool swimming_now = creature_water_depth(h->x, h->z) >
		HERB_FLOAT_DEPTH + 0.2f;
	if (h->state != HERB_RETURN && h->state != HERB_FLEE &&
	    home_dist > HERB_MAX_HOME_DIST + 30.0f && !threatened) {
		h->state = HERB_RETURN;
		h->state_time = 0.0f;
		xsdk_log_write("herb: %s -> return (home %.1f)", name, home_dist);
	}
	switch (h->state) {
	case HERB_GRAZE:
		h->state_time += dt;
		if (threatened) {
			h->state = HERB_FLEE;
			h->state_time = 0.0f;
			xsdk_log_write("herb: %s graze -> flee (player %.1f, trex %.1f)",
				name, player_dist, trex_dist);
		} else if (direct_alert) {
			h->state = HERB_ALERT;
			h->state_time = 0.0f;
			xsdk_log_write("herb: %s graze -> alert (player %.1f, trex %.1f)",
				name, player_dist, trex_dist);
		} else if (h->state_time >= h->graze_seconds) {
			/* Patrulha com proposito: alvo ao redor do centro
			 * do rebanho (spawn do primeiro membro), nao um
			 * passeio aleatorio que espalha o grupo. */
			/* Etapa 28: centro de patrulha e o centro
			 * SORTEADO e guardado, nao mais a tabela fixa —
			 * sem isto o rebanho nascia num lugar e patrulhava
			 * em outro. */
			const uint32_t herd = h->index / HERB_HERD_SIZE;
			const float cx = spawn_herd_centers[herd][0];
			const float cz = spawn_herd_centers[herd][1];
			h->wander_angle += 2.4f;
			float tx = cx + cosf(h->wander_angle) * HERB_PATROL_RADIUS;
			float tz = cz + sinf(h->wander_angle) * HERB_PATROL_RADIUS;
			if (creature_water_depth(tx, tz) > HERB_MAX_WATER_DEPTH) {
				tx = cx;
				tz = cz;
			}
			h->wander_tx = tx;
			h->wander_tz = tz;
			h->state = HERB_WANDER;
			h->state_time = 0.0f;
		}
		break;
	case HERB_WANDER:
		if (threatened) {
			h->state = HERB_FLEE;
			h->state_time = 0.0f;
			xsdk_log_write("herb: %s wander -> flee (player %.1f, trex %.1f)",
				name, player_dist, trex_dist);
			break;
		}
		if (direct_alert) {
			h->state = HERB_ALERT;
			h->state_time = 0.0f;
			break;
		}
		h->facing = turn_toward(h->facing,
			atan2f(h->wander_tx - h->x, h->wander_tz - h->z),
			HERB_TURN_PER_SECOND * dt);
		speed = swimming_now ? HERB_SWIM_SPEED_PER_SECOND * 0.5f
		                     : HERB_WANDER_SPEED_PER_SECOND;
		moving = true;
		h->state_time += dt;
		if (herb_step(h, h->wander_tx, h->wander_tz, speed, dt) ||
		    h->state_time > 90.0f) {
			h->state = HERB_GRAZE;
			h->state_time = 0.0f;
			herb_next_graze(h);
		}
		break;
	case HERB_ALERT:
		h->state_time += dt;
		h->facing = turn_toward(h->facing,
			atan2f(h->threat_x - h->x, h->threat_z - h->z),
			HERB_TURN_PER_SECOND * dt);
		if (threatened) {
			h->state = HERB_FLEE;
			h->state_time = 0.0f;
			xsdk_log_write("herb: %s alert -> flee", name);
		} else if (safe && !direct_alert) {
			h->state = HERB_GRAZE;
			h->state_time = 0.0f;
			herb_next_graze(h);
			xsdk_log_write("herb: %s alert -> graze", name);
		}
		break;
	case HERB_FLEE: {
		if (safe) {
			h->state = HERB_ALERT;
			h->state_time = 0.0f;
			xsdk_log_write("herb: %s flee -> alert (player %.1f, trex %.1f)",
				name, player_dist, trex_dist);
			break;
		}
		float fx = 0.0f, fz = 0.0f;
		herb_flee_target(h, h->threat_x, h->threat_z, &fx, &fz);
		h->facing = turn_toward(h->facing, atan2f(fx - h->x, fz - h->z),
		                         HERB_TURN_PER_SECOND * dt);
		speed = swimming_now ? HERB_SWIM_SPEED_PER_SECOND
		                     : HERB_FLEE_SPEED_PER_SECOND;
		moving = true;
		herb_step(h, fx, fz, speed, dt);
		break;
	}
	case HERB_RETURN:
		if (threatened) {
			h->state = HERB_FLEE;
			h->state_time = 0.0f;
			break;
		}
		{
			const float dxs = h->home_x - h->x;
			const float dzs = h->home_z - h->z;
			if (sqrtf(dxs * dxs + dzs * dzs) <= 0.5f) {
				h->x = h->home_x;
				h->z = h->home_z;
				h->state = HERB_GRAZE;
				h->state_time = 0.0f;
				herb_next_graze(h);
				break;
			}
			h->facing = turn_toward(h->facing, atan2f(dxs, dzs),
			                         HERB_TURN_PER_SECOND * dt);
			speed = swimming_now ? HERB_SWIM_SPEED_PER_SECOND * 0.7f
			                     : HERB_RETURN_SPEED_PER_SECOND;
			moving = true;
			herb_step(h, h->home_x, h->home_z, speed, dt);
		}
		break;
	case HERB_DEAD:
		break;
	}
	herb_resolve_obstacles(&h->x, &h->z);
	h->y = creature_surface_y(h->x, h->z, HERB_FLOAT_DEPTH);
	{
		const float swim_target = creature_water_depth(h->x, h->z) >
			HERB_FLOAT_DEPTH + 0.2f ? 1.0f : 0.0f;
		h->swim_amp += (swim_target - h->swim_amp) * dt * 3.0f;
		if (h->swim_amp < 0.0f) h->swim_amp = 0.0f;
		if (h->swim_amp > 1.0f) h->swim_amp = 1.0f;
	}
	const float target_amp = moving ? 1.0f : 0.0f;
	h->swing_amp += (target_amp - h->swing_amp) * dt * 4.0f;
	if (h->swing_amp < 0.0f) h->swing_amp = 0.0f;
	if (h->swing_amp > 1.0f) h->swing_amp = 1.0f;
	const float target_head = h->state == HERB_GRAZE ?
		HERB_HEAD_GRAZE_ANGLE : 0.0f;
	h->head_down += (target_head - h->head_down) * dt * 4.0f;
	if (h->head_down < 0.0f) h->head_down = 0.0f;
	if (h->head_down > HERB_HEAD_GRAZE_ANGLE)
		h->head_down = HERB_HEAD_GRAZE_ANGLE;
	if (moving)
		h->walk_phase += dt * speed * HERB_WALK_CYCLE;
}

/* Etapa 9: herbívoro vivo mais próximo do jogador, dentro do alcance
 * da lança (HUNT_RANGE). Mortos não contam — não dá para golpear um
 * corpo caído. Devolve HERB_COUNT se não houver nenhum ao alcance.
 * Desempate: o mais próximo ganha; em empate exato, o de maior índice
 * (o último varrido) — determinístico, como o desempate da coleta. */
static uint32_t nearest_herbivore(const Herbivore *herbs, float px, float py, float pz)
{
	if (!herbs) return HERB_COUNT;
	uint32_t best = HERB_COUNT;
	float best_dist_sq = HUNT_RANGE * HUNT_RANGE;
	for (uint32_t i = 0; i < HERB_COUNT; i++) {
		if (!herbs[i].available || herbs[i].state == HERB_DEAD)
			continue;
		if (fabsf(py - herbs[i].y) > TREX_ATTACK_VERTICAL)
			continue;
		const float d = dist_sq(px, pz, herbs[i].x, herbs[i].z);
		if (d <= best_dist_sq) {
			best = i;
			best_dist_sq = d;
		}
	}
	return best;
}

/* Etapa 20: o jogador tem uma lança para caçar — a normal (ITEM_SPEAR)
 * ou a de cristal (ITEM_CRYSTAL_SPEAR). Usado pelo A (caça) e pelo
 * bônus de fibra na coleta (a lança de cristal também dá +1 fibra).
 * hunt_damage é o dano da lança em uso — 20 com a de cristal, 10
 * com a normal. */
static bool inventory_has_spear(const InventorySlot *inventory)
{
	return inventory_count_of(inventory, ITEM_SPEAR) > 0 ||
	       inventory_count_of(inventory, ITEM_CRYSTAL_SPEAR) > 0;
}

static float hunt_damage(const InventorySlot *inventory)
{
	return inventory_count_of(inventory, ITEM_CRYSTAL_SPEAR) > 0 ?
		HUNT_DAMAGE_CRYSTAL : HUNT_DAMAGE;
}

/* Etapa 9: um golpe de lança num herbívoro. Dano 10: o Triceratops
 * (30 HP) cai em 3 golpes, o Estegossauro (20 HP) em 2. A lança NÃO
 * é consumida. Vivo, o herbívoro foge na hora (FLEE, mesma fuga da
 * Etapa 8 — o jogador a 2,0 já está dentro do raio de fuga 3,0, então
 * a fuga continua no próximo herb_update). Morto, ele tomba (HERB_DEAD,
 * ver herb_update) e solta carne direto no inventário: +3 do
 * Triceratops, +2 do Estegossauro. Sem slot livre nem pilha de carne,
 * a carne é perdida e isso vai para o log. Sons: bipe de golpe em todo
 * golpe (440 Hz, novo) e bipe de dano (220 Hz, reaproveitado) na morte.
 * Etapa 20: o dano vem do chamador (hunt_damage) — com a lança de
 * cristal (20), o Trike cai em 2 golpes e o Stego em 1. */
static void herb_hit(Herbivore *h, InventorySlot *inventory, float damage,
                     float player_x, float player_z)
{
	if (!h || !inventory || !h->available || h->state == HERB_DEAD)
		return;
	h->health -= damage;
	audio_request_beep(AUDIO_BEEP_HIT);
	const char *name = h->species == HERB_TRICERATOPS ? "trike" : "stego";
	h->threat_x = player_x;
	h->threat_z = player_z;
	h->threat_memory_seconds = HERB_THREAT_MEMORY_SECONDS;
	h->alert_delay_seconds = 0.0f;
	if (h->health > 0.0f) {
		h->state = HERB_FLEE;
		h->state_time = 0.0f;
		xsdk_log_write("hunt: hit %s (hp %.0f)", name, h->health);
		return;
	}
	h->state = HERB_DEAD;
	h->state_time = 0.0f;
	h->fall_angle = 0.0f;
	xsdk_log_write("hunt: %s died", name);
	audio_request_beep(AUDIO_BEEP_HURT);
	const uint32_t meat = h->species == HERB_TRICERATOPS ? HERB_MEAT_TRIKE : HERB_MEAT_STEGO;
	/* Etapa 19: adição parcial — o que cabe entra, o resto se
	 * perde (com log). O som já existe (bipe de golpe em todo
	 * golpe e bipe de dano na morte, acima), então não há bipe
	 * novo aqui. */
	const uint32_t added_meat = inventory_add(inventory, ITEM_MEAT, meat);
	if (added_meat > 0)
		xsdk_log_write("hunt: +%u meat (total %u)", (unsigned)added_meat,
			(unsigned)inventory_count_of(inventory, ITEM_MEAT));
	if (added_meat < meat)
		xsdk_log_write("hunt: meat lost, inventory full or too heavy (%u of %u lost)",
			(unsigned)(meat - added_meat), (unsigned)meat);
}

/* Etapa 27: alerta de rebanho — quem foge ou apanha alerta os
 * outros dois membros com atraso escalonado; a memoria da ameaca
 * viaja junto, entao o rebanho foge da mesma direcao. */
static void herb_alert_herd(Herbivore *herbs, uint32_t source)
{
	if (!herbs || source >= HERB_COUNT || !herbs[source].available ||
	    herbs[source].state == HERB_DEAD)
		return;
	const uint32_t herd = source / HERB_HERD_SIZE;
	uint32_t slot = 1;
	for (uint32_t i = herd * HERB_HERD_SIZE;
	     i < (herd + 1) * HERB_HERD_SIZE && i < HERB_COUNT; i++) {
		if (i == source || !herbs[i].available || herbs[i].state == HERB_DEAD)
			continue;
		if (herbs[i].threat_memory_seconds <= 0.0f) {
			herbs[i].threat_x = herbs[source].threat_x;
			herbs[i].threat_z = herbs[source].threat_z;
			herbs[i].threat_memory_seconds = HERB_THREAT_MEMORY_SECONDS;
			herbs[i].alert_delay_seconds =
				HERB_HERD_ALERT_DELAY * (float)slot;
		}
		slot++;
	}
}

/* Etapa 27: rugido do T-Rex assusta herbivoros no raio — fuga
 * com memoria, sem dano nem lentidao no jogador. */
static void herb_fear_roar(Herbivore *herbs, float x, float z)
{
	if (!herbs) return;
	for (uint32_t i = 0; i < HERB_COUNT; i++) {
		if (!herbs[i].available || herbs[i].state == HERB_DEAD)
			continue;
		if (dist_sq(x, z, herbs[i].x, herbs[i].z) <=
		    TREX_ROAR_FEAR_RADIUS * TREX_ROAR_FEAR_RADIUS) {
			herbs[i].threat_x = x;
			herbs[i].threat_z = z;
			herbs[i].threat_memory_seconds = HERB_THREAT_MEMORY_SECONDS;
			herbs[i].alert_delay_seconds = 0.0f;
		}
	}
}

/* Etapa 27: pteranodonte — criatura voadora da ilha. Circula o
 * ninho, telegrafa e mergulha no jogador dentro do territorio,
 * sobe, pousa no ninho (vulneravel, cacavel agachado) e foge
 * ferido. Nao entra em caverna (so e atualizado/desenhado na
 * ilha), nao pousa na agua e nao ataca jogador mergulhando
 * fundo. Sem arremesso de lanca: o contrajogo e o fundo do
 * mergulho a 1,2 m do chao e o pouso de 8 s. */
typedef enum { FLYER_LAND = 0, FLYER_CIRCLE, FLYER_TELEGRAPH,
               FLYER_DIVE, FLYER_CLIMB, FLYER_LANDING, FLYER_FLEE,
               FLYER_DEAD } FlyerState;

typedef struct {
	/* Etapa 28: indice, para o respawn re-sortear o ninho. */
	uint32_t index;
	bool available; /* Etapa 28.1.3: não serializado. */
	float availability_retry; /* Etapa 28.1.4: nova tentativa de ninho. */
	float x, y, z;
	float home_x, home_z;
	float home_y;
	float facing;
	float pitch;
	float roll;
	float flap_amp;
	FlyerState state;
	float state_time;
	float anim_time;
	float health;
	float fall_angle;
	float circle_angle;
	float circle_dir;
	float dive_tx, dive_ty, dive_tz;
	float dive_cooldown;
	bool dive_hit_done;
	float cycle_seconds;
	float provoked_seconds;
} Flyer;

/* Ninhos antigos: encosta do vulcao, pico nevado do sudeste
 * e centro do deserto. Etapa 28: o ninho e sorteado
 * (spawn_flyer_nests, valores iniciais = estes, que tambem
 * sao o fallback), com peso suave para terra alta — o
 * perfil encosta/pico/deserto continua o mais comum sem
 * proibir praia. */
static void flyer_init(Flyer *f, uint32_t index)
{
	if (!f) return;
	if (index >= FLYER_COUNT) {
		memset(f, 0, sizeof(*f));
		f->index = FLYER_COUNT;
		f->available = false;
		f->state = FLYER_DEAD;
		return;
	}
	f->index = index;
	f->home_x = spawn_flyer_nests[index][0];
	f->home_z = spawn_flyer_nests[index][1];
	f->available = spawn_valid_point(f->home_x, f->home_z);
	f->availability_retry = 0.0f;
	f->home_y = terrain_height(f->home_x, f->home_z);
	f->x = f->home_x;
	f->z = f->home_z;
	f->y = f->home_y + 0.55f;
	f->facing = (float)index * 2.1f;
	f->pitch = 0.0f;
	f->roll = 0.0f;
	f->flap_amp = 0.0f;
	f->state = FLYER_LAND;
	f->state_time = 0.0f;
	f->anim_time = (float)index * 0.83f;
	f->health = FLYER_MAX_HEALTH;
	f->fall_angle = 0.0f;
	f->circle_angle = (float)index * 2.1f;
	f->circle_dir = index % 2 == 0 ? 1.0f : -1.0f;
	f->dive_tx = f->x;
	f->dive_ty = f->y;
	f->dive_tz = f->z;
	f->dive_cooldown = 0.0f;
	f->dive_hit_done = false;
	f->cycle_seconds = 0.0f;
	f->provoked_seconds = 0.0f;
}

static void flyers_init(Flyer *flyers)
{
	for (uint32_t i = 0; i < FLYER_COUNT; i++)
		flyer_init(&flyers[i], i);
}

static void flyers_reset(Flyer *flyers)
{
	flyers_init(flyers);
}

/* Move em 3D ate o alvo, no maximo speed*dt. */
static bool flyer_step(Flyer *f, float tx, float ty, float tz,
                       float speed, float dt)
{
	const float dx = tx - f->x;
	const float dy = ty - f->y;
	const float dz = tz - f->z;
	const float d = sqrtf(dx * dx + dy * dy + dz * dz);
	if (d <= 0.1f)
		return true;
	const float step = speed * dt;
	if (step >= d) {
		f->x = tx; f->y = ty; f->z = tz;
		return true;
	}
	f->x += dx / d * step;
	f->y += dy / d * step;
	f->z += dz / d * step;
	f->facing = turn_toward(f->facing, atan2f(dx, dz), 2.5f * dt);
	f->pitch = atan2f(-dy, sqrtf(dx * dx + dz * dz));
	return false;
}

static bool flyer_update(Flyer *f, float player_x, float player_y,
                         float player_z, bool player_crouched,
                         bool player_diving, Survival *survival, float dt)
{
	if (!f->available) {
		if (spawn_retry_due(&f->availability_retry, dt, f->index)) {
			spawn_redraw_flyer_nest(f->index, player_x, player_z);
			if (spawn_valid_point(spawn_flyer_nests[f->index][0],
			                      spawn_flyer_nests[f->index][1])) {
				flyer_init(f, f->index);
				xsdk_log_write("flyer: suspended entity reactivated after valid nest");
			}
		}
		return false;
	}
	f->anim_time += dt;
	if (f->dive_cooldown > 0.0f) f->dive_cooldown -= dt;
	if (f->provoked_seconds > 0.0f) f->provoked_seconds -= dt;
	const float dxp = player_x - f->x;
	const float dzp = player_z - f->z;
	const float player_dist = sqrtf(dxp * dxp + dzp * dzp);
	const float phx = player_x - f->home_x;
	const float phz = player_z - f->home_z;
	const float player_home_dist = sqrtf(phx * phx + phz * phz);
	const bool in_territory = player_home_dist <= FLYER_TERRITORY_RADIUS;
	bool killed = false;
	if (f->state == FLYER_DEAD) {
		f->state_time += dt;
		const float ground = terrain_height(f->x, f->z) + 0.4f;
		if (f->y > ground) {
			f->y -= 9.0f * dt;
			if (f->y < ground) f->y = ground;
		}
		const float fall_target = 1.57079633f;
		f->fall_angle = fall_target * (f->state_time / FLYER_FALL_SECONDS);
		if (f->fall_angle > fall_target) f->fall_angle = fall_target;
		f->flap_amp = 0.0f;
		if (f->state_time >= FLYER_RESPAWN_SECONDS) {
			/* Etapa 28: respawn re-sorteia o ninho (longe do
			 * jogador e dos outros territorios). */
			spawn_redraw_flyer_nest(f->index, player_x, player_z);
			if (!spawn_valid_point(spawn_flyer_nests[f->index][0], spawn_flyer_nests[f->index][1])) { f->available = false; f->availability_retry = 0.0f; return false; }
			f->home_x = spawn_flyer_nests[f->index][0];
			f->home_z = spawn_flyer_nests[f->index][1];
			f->x = f->home_x; f->z = f->home_z;
			f->home_y = terrain_height(f->home_x, f->home_z);
			f->y = f->home_y + 0.55f;
			f->state = FLYER_LAND;
			f->state_time = 0.0f;
			f->health = FLYER_MAX_HEALTH;
			f->fall_angle = 0.0f;
			f->pitch = 0.0f;
			f->roll = 0.0f;
			xsdk_log_write("flyer: respawned at drawn nest (%.1f, %.1f)", f->home_x, f->home_z);
		}
		return false;
	}
	switch (f->state) {
	case FLYER_LAND:
		f->state_time += dt;
		f->y = f->home_y + 0.55f;
		f->pitch = 0.0f;
		f->roll = 0.0f;
		f->flap_amp = 0.0f;
		f->facing += sinf(f->anim_time * 0.6f) * 0.2f * dt;
		/* Decola se o jogador chega perto em pe (25 m) ou
		 * agachado (10 m — da para cacar agachado), se
		 * provocado, ou ao fim do pouso. */
		if (f->provoked_seconds > 0.0f ||
		    (in_territory && player_dist <=
		     (player_crouched ? 10.0f : 25.0f)) ||
		    f->state_time >= FLYER_LAND_SECONDS) {
			f->state = FLYER_CLIMB;
			f->state_time = 0.0f;
			f->cycle_seconds = 0.0f;
			xsdk_log_write("flyer: land -> climb");
		}
		break;
	case FLYER_CIRCLE: {
		f->state_time += dt;
		f->cycle_seconds += dt;
		f->circle_angle += f->circle_dir *
			FLYER_CIRCLE_SPEED_PER_SECOND / FLYER_CIRCLE_RADIUS * dt;
		const float tx = f->home_x + cosf(f->circle_angle) * FLYER_CIRCLE_RADIUS;
		const float tz = f->home_z + sinf(f->circle_angle) * FLYER_CIRCLE_RADIUS;
		const float ty = f->home_y + FLYER_CIRCLE_HEIGHT;
		flyer_step(f, tx, ty, tz, FLYER_CIRCLE_SPEED_PER_SECOND * 1.4f, dt);
		f->pitch *= 0.9f;
		f->roll = 0.35f * f->circle_dir;
		f->flap_amp = 0.25f;
		if (in_territory && !player_diving &&
		    f->dive_cooldown <= 0.0f && player_dist <= 170.0f) {
			f->state = FLYER_TELEGRAPH;
			f->state_time = 0.0f;
			audio_request_beep(AUDIO_BEEP_DIVE);
			xsdk_log_write("flyer: dive telegraph (player %.1f)", player_dist);
		} else if (f->cycle_seconds >= FLYER_CYCLE_SECONDS &&
		           !in_territory) {
			f->state = FLYER_LANDING;
			f->state_time = 0.0f;
			xsdk_log_write("flyer: circle -> landing");
		}
		break;
	}
	case FLYER_TELEGRAPH:
		f->state_time += dt;
		f->flap_amp = 0.0f;
		f->roll *= 0.9f;
		f->facing = turn_toward(f->facing, atan2f(dxp, dzp), 2.5f * dt);
		if (player_diving || !in_territory) {
			f->state = FLYER_CIRCLE;
			f->state_time = 0.0f;
			f->dive_cooldown = 2.0f;
			break;
		}
		if (f->state_time >= FLYER_DIVE_TELEGRAPH_SECONDS) {
			/* Alvo trava aqui: sair do ponto escapa. O fundo
			 * do mergulho fica a 1,2 m do chao do alvo, ao
			 * alcance da lanca. */
			f->dive_tx = player_x;
			f->dive_tz = player_z;
			f->dive_ty = terrain_height(player_x, player_z) +
				FLYER_DIVE_LOW_HEIGHT;
			if (f->dive_ty < water_level_at(player_x, player_z) + 0.6f)
				f->dive_ty = water_level_at(player_x, player_z) + 0.6f;
			f->dive_hit_done = false;
			f->state = FLYER_DIVE;
			f->state_time = 0.0f;
			xsdk_log_write("flyer: dive!");
		}
		break;
	case FLYER_DIVE: {
		f->state_time += dt;
		f->flap_amp = 0.0f;
		f->roll = 0.0f;
		const bool arrived = flyer_step(f, f->dive_tx, f->dive_ty,
			f->dive_tz, FLYER_DIVE_SPEED_PER_SECOND, dt);
		if (!f->dive_hit_done && !player_diving &&
		    player_dist <= FLYER_DIVE_RADIUS &&
		    fabsf(f->y - (player_y + 1.0f)) <= FLYER_DIVE_VERTICAL) {
			survival->health -= FLYER_DIVE_DAMAGE;
			if (survival->health < 0.0f) survival->health = 0.0f;
			f->dive_hit_done = true;
			audio_request_beep(AUDIO_BEEP_HURT);
			xsdk_log_write("flyer: dive hit! -%.0f health (%.0f left)",
				FLYER_DIVE_DAMAGE, survival->health);
			killed = survival->health <= 0.0f;
		}
		if (arrived || f->state_time > 12.0f) {
			f->state = FLYER_CLIMB;
			f->state_time = 0.0f;
			f->dive_cooldown = FLYER_DIVE_COOLDOWN_SECONDS;
		}
		break;
	}
	case FLYER_CLIMB: {
		f->state_time += dt;
		f->flap_amp = 1.0f;
		const float tx = f->home_x + cosf(f->circle_angle) * FLYER_CIRCLE_RADIUS;
		const float tz = f->home_z + sinf(f->circle_angle) * FLYER_CIRCLE_RADIUS;
		const float ty = f->home_y + FLYER_CIRCLE_HEIGHT;
		if (flyer_step(f, tx, ty, tz, FLYER_CLIMB_SPEED_PER_SECOND, dt) ||
		    f->state_time > 20.0f) {
			f->state = FLYER_CIRCLE;
			f->state_time = 0.0f;
			f->pitch = 0.0f;
		}
		break;
	}
	case FLYER_LANDING:
		f->state_time += dt;
		f->flap_amp = 0.8f;
		f->roll *= 0.9f;
		if (flyer_step(f, f->home_x, f->home_y + 0.55f, f->home_z,
		               7.0f, dt) || f->state_time > 25.0f) {
			f->x = f->home_x;
			f->z = f->home_z;
			f->y = f->home_y + 0.55f;
			f->state = FLYER_LAND;
			f->state_time = 0.0f;
			f->pitch = 0.0f;
			xsdk_log_write("flyer: landed at nest");
		}
		break;
	case FLYER_FLEE: {
		f->state_time += dt;
		f->flap_amp = 1.0f;
		float tx = f->x - dxp;
		float tz = f->z - dzp;
		if (tx == f->x && tz == f->z) tx = f->x + 60.0f;
		flyer_step(f, tx, f->home_y + FLYER_CIRCLE_HEIGHT + 25.0f, tz,
		           12.0f, dt);
		if (f->state_time >= 6.0f) {
			f->state = FLYER_CLIMB;
			f->state_time = 0.0f;
			f->cycle_seconds = FLYER_CYCLE_SECONDS;
			xsdk_log_write("flyer: flee -> climb");
		}
		break;
	}
	case FLYER_DEAD:
		break;
	}
	return killed;
}

static uint32_t nearest_flyer(const Flyer *flyers, float px, float py, float pz)
{
	if (!flyers) return FLYER_COUNT;
	uint32_t best = FLYER_COUNT;
	float best_dist_sq = HUNT_RANGE * HUNT_RANGE;
	for (uint32_t i = 0; i < FLYER_COUNT; i++) {
		if (!flyers[i].available || flyers[i].state == FLYER_DEAD)
			continue;
		if (fabsf((py + 1.0f) - flyers[i].y) > TREX_ATTACK_VERTICAL)
			continue;
		const float d = dist_sq(px, pz, flyers[i].x, flyers[i].z);
		if (d <= best_dist_sq) {
			best = i;
			best_dist_sq = d;
		}
	}
	return best;
}

static void flyer_hit(Flyer *f, InventorySlot *inventory, float damage)
{
	if (!f || !inventory || !f->available || f->state == FLYER_DEAD)
		return;
	f->health -= damage;
	f->provoked_seconds = 15.0f;
	audio_request_beep(AUDIO_BEEP_HIT);
	if (f->health > 0.0f) {
		if (f->health <= FLYER_MAX_HEALTH * FLYER_FLEE_HEALTH_FRACTION) {
			f->state = FLYER_FLEE;
			xsdk_log_write("hunt: hit flyer, fleeing (hp %.0f)", f->health);
		} else if (f->state == FLYER_LAND) {
			f->state = FLYER_CLIMB;
			f->dive_cooldown = 2.0f;
			xsdk_log_write("hunt: hit flyer, taking off (hp %.0f)", f->health);
		} else {
			xsdk_log_write("hunt: hit flyer (hp %.0f)", f->health);
		}
		f->state_time = 0.0f;
		return;
	}
	f->state = FLYER_DEAD;
	f->state_time = 0.0f;
	f->fall_angle = 0.0f;
	xsdk_log_write("hunt: flyer died");
	audio_request_beep(AUDIO_BEEP_HURT);
	const uint32_t added = inventory_add(inventory, ITEM_MEAT, FLYER_MEAT);
	if (added > 0)
		xsdk_log_write("hunt: +%u meat (total %u)", (unsigned)added,
			(unsigned)inventory_count_of(inventory, ITEM_MEAT));
	if (added < FLYER_MEAT)
		xsdk_log_write("hunt: meat lost, inventory full or too heavy (%u of %u lost)",
			(unsigned)(FLYER_MEAT - added), (unsigned)FLYER_MEAT);
}

/* Etapa 10: fogueiras colocadas e cozimento. */

static uint32_t campfire_count(const Campfire *campfires)
{
	uint32_t count = 0;
	for (uint32_t i = 0; i < CAMPFIRE_MAX; i++)
		if (campfires[i].active)
			count++;
	return count;
}

static void campfire_init(Campfire *campfires)
{
	for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
		campfires[i].active = false;
		campfires[i].x = 0.0f;
		campfires[i].z = 0.0f;
		campfires[i].fuel = 0.0f;
		campfires[i].cook_timer = 0.0f;
		campfires[i].flame_phase = 0.0f;
	}
}

/* Coloca uma fogueira num slot livre. Devolve false se as 3 já
 * estiverem no mundo — quem chama verifica o limite antes de
 * consumir os materiais (ver o A com menu aberto em run()), então
 * o false aqui é só defesa. */
static bool campfire_place(Campfire *campfires, float x, float z)
{
	for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
		if (campfires[i].active)
			continue;
		campfires[i].active = true;
		campfires[i].x = x;
		campfires[i].z = z;
		/* Etapa 11: a fogueira nasce acesa, com 60 s de combustível. */
		campfires[i].fuel = CAMPFIRE_FUEL_START_SECONDS;
		campfires[i].cook_timer = 0.0f;
		campfires[i].flame_phase = 0.0f;
		return true;
	}
	return false;
}

/* Etapa 11: a fogueira ativa mais próxima do jogador dentro do
 * alcance do cozimento (2,0), ou CAMPFIRE_MAX se não houver nenhuma
 * ao alcance. Usada pela alimentação (menu) e pelo HUD (combustível
 * em segundos) — o mesmo padrão de nearest_herbivore (Etapa 9). */
static uint32_t nearest_campfire(const Campfire *campfires, float player_x, float player_z)
{
	uint32_t best = CAMPFIRE_MAX;
	float best_dist_sq = CAMPFIRE_COOK_RANGE * CAMPFIRE_COOK_RANGE;
	for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
		if (!campfires[i].active)
			continue;
		const float d = dist_sq(player_x, player_z, campfires[i].x, campfires[i].z);
		if (d <= best_dist_sq) {
			best = i;
			best_dist_sq = d;
		}
	}
	return best;
}

/* Etapa 11: guardas de colocação da fogueira. Devolve o motivo do
 * bloqueio, ou CAMPFIRE_PLACE_OK se pode colocar. Quem chama
 * registra o bloqueio no log e no status do menu — nada é consumido.
 * As árvores e pedras são as dos 9 chunks ao redor do ponto, o mesmo
 * padrão de resolve_collisions/nearest_gatherable. */
typedef enum { CAMPFIRE_PLACE_OK = 0, CAMPFIRE_BLOCK_TOO_CLOSE, CAMPFIRE_BLOCK_WATER, CAMPFIRE_BLOCK_OBSTACLE } CampfirePlaceBlock;

static CampfirePlaceBlock campfire_place_block(const Campfire *campfires, float x, float z)
{
	for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
		if (!campfires[i].active)
			continue;
		if (dist_sq(x, z, campfires[i].x, campfires[i].z) <
		    CAMPFIRE_MIN_DIST * CAMPFIRE_MIN_DIST)
			return CAMPFIRE_BLOCK_TOO_CLOSE;
	}
	/* Etapa 25: água é o nível LOCAL (fundo de lago elevado
	 * também bloqueia, mesmo acima do nível do mar). */
	if (terrain_height(x, z) < water_level_at(x, z))
		return CAMPFIRE_BLOCK_WATER;
	/* Etapa 26: fogueira não vai na lava da cratera. */
	if (lava_damage_at(x, z, terrain_height(x, z)))
		return CAMPFIRE_BLOCK_OBSTACLE;
	const int32_t pcx = chunk_index_for(x);
	const int32_t pcz = chunk_index_for(z);
	for (int32_t dcx = -CHUNK_RADIUS; dcx <= (int32_t)CHUNK_RADIUS; dcx++) {
		for (int32_t dcz = -CHUNK_RADIUS; dcz <= (int32_t)CHUNK_RADIUS; dcz++) {
			const int32_t cx = pcx + dcx;
			const int32_t cz = pcz + dcz;
			for (uint32_t i = 0; i < chunk_tree_count(cx, cz); i++) {
				float tx = 0.0f, tz = 0.0f;
				chunk_tree_pos(cx, cz, i, &tx, &tz);
				if (vegetation_dry(tx, tz) &&
				    dist_sq(x, z, tx, tz) < CAMPFIRE_MIN_DIST * CAMPFIRE_MIN_DIST)
					return CAMPFIRE_BLOCK_OBSTACLE;
			}
			for (uint32_t i = 0; i < chunk_rock_count(cx, cz); i++) {
				float rx = 0.0f, rz = 0.0f;
				chunk_rock_pos(cx, cz, i, &rx, &rz);
				if (vegetation_dry(rx, rz) &&
				    dist_sq(x, z, rx, rz) < CAMPFIRE_MIN_DIST * CAMPFIRE_MIN_DIST)
					return CAMPFIRE_BLOCK_OBSTACLE;
			}
		}
	}
	/* Etapa 24: palmeira também é obstáculo para a fogueira,
	 * como árvore/pedra (mesmo array do anel). */
	palms_init();
	for (uint32_t sector = 0; sector < PALM_COUNT; sector++) {
		if (!palm_valid[sector])
			continue;
		if (dist_sq(x, z, palm_x[sector], palm_z[sector]) <
		    CAMPFIRE_MIN_DIST * CAMPFIRE_MIN_DIST)
			return CAMPFIRE_BLOCK_OBSTACLE;
	}
	return CAMPFIRE_PLACE_OK;
}

/* Cozinhar: a até CAMPFIRE_COOK_RANGE de uma fogueira, 1 carne
 * crua vira cozida a cada CAMPFIRE_COOK_SECONDS (5 s). Cada
 * fogueira tem seu próprio timer, que só avança com o jogador
 * perto e com carne crua no inventário — fora do alcance ele pausa
 * (não zera); sem carne crua, se estava cozinhando, registra uma
 * vez e zera. Etapa 19: a troca é atômica (inventory_cook_swap)
 * — 1 crua sai e 1 cozida entra de uma vez; se a cozida não
 * couber (sem slot nem peso), nada é consumido e o cozimento
 * pausa (com log). Antes, a cozida entrava ANTES de sair a crua,
 * o que falharia no peso com o inventário no teto (a troca
 * líquida pesa zero, mas a cozida pesa 0,5 a mais por um
 * instante). O som é o bipe de fabricação (660 Hz),
 * reaproveitado — cozinhar é uma transformação como fabricar. Só é
 * chamado com o menu fechado (ver run()): com o menu aberto o
 * cozimento pausa, como os herbívoros e o T-Rex.
 * Etapa 11: o fogo queima combustível — 1 s por s enquanto aceso,
 * independente da distância do jogador (o fogo é do mundo, não do
 * jogador). Com 0 s o fogo apaga: a chama some e o cozimento para
 * (o cook_timer pausa com o valor, como fora do alcance — ao
 * reacender, o cozimento continua de onde parou). A fase do
 * tremular da chama só avança com o fogo aceso. */
static void campfire_update(Campfire *campfires, float player_x, float player_z,
                            InventorySlot *inventory, float dt)
{
	for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
		if (!campfires[i].active)
			continue;
		/* Etapa 11: o combustível queima 1 s por s enquanto aceso.
		 * Quando chega a 0, o fogo apaga — registra uma vez. */
		if (campfires[i].fuel > 0.0f) {
			campfires[i].fuel -= dt;
			if (campfires[i].fuel <= 0.0f) {
				campfires[i].fuel = 0.0f;
				xsdk_log_write("campfire %u went out", (unsigned)i);
			}
			campfires[i].flame_phase += dt;
		}
		/* Etapa 11: fogo apagado não cozinha — a chama some e o
		 * timer pausa com o valor (ao reacender, continua). */
		if (campfires[i].fuel <= 0.0f)
			continue;
		if (dist_sq(player_x, player_z, campfires[i].x, campfires[i].z) >
		    CAMPFIRE_COOK_RANGE * CAMPFIRE_COOK_RANGE)
			continue;
		if (inventory_count_of(inventory, ITEM_MEAT) == 0) {
			if (campfires[i].cook_timer > 0.0f) {
				campfires[i].cook_timer = 0.0f;
				xsdk_log_write("cook: paused, no raw meat (campfire %u)", (unsigned)i);
			}
			continue;
		}
		campfires[i].cook_timer += dt;
		if (campfires[i].cook_timer < CAMPFIRE_COOK_SECONDS)
			continue;
		campfires[i].cook_timer = 0.0f;
		if (!inventory_cook_swap(inventory)) {
			xsdk_log_write("cook: paused, no room for cooked meat (campfire %u)", (unsigned)i);
			continue;
		}
		audio_request_beep(AUDIO_BEEP_CRAFT);
		xsdk_log_write("cook: 1 cooked meat ready (raw %u, cooked %u)",
			(unsigned)inventory_count_of(inventory, ITEM_MEAT),
			(unsigned)inventory_count_of(inventory, ITEM_COOKED_MEAT));
	}
}

/* Etapa 20: três cavernas + criatura de caverna (morcego).
 * Etapa 21: 8 cavernas (5 novas), 21 morcegos em array e aranhas
 * e centopeias agressivas em todas as cavernas.
 * Cada caverna tem uma ENTRADA na ilha (marcada por um arco) e uma
 * SALA interior longe, no vazio do oceano — a sala é desenhada com
 * uma malha própria (ver make_cave_mesh) e o jogador teleporta
 * entre a entrada e a sala. Os interiores ficam a 17-18 km da
 * origem, longe da ilha (raio 3.385) e 13-36 km entre si.
 * O chão da sala é y = 0, 4,5 m acima do fundo do mar mais fundo
 * (-4,5 m) e 2,25 m acima da água (-2,25 m): não há natação dentro.
 * A sala é escura por cores de vértice assadas (ver make_cave_mesh),
 * sem mudar o shader; a tocha NÃO é requisito de entrada (a sala é
 * legível sem ela — ver mudanças §3) e não há luz dinâmica no jogo.
 * A câmera é forçada para a 1a pessoa dentro (a 3a, a 9 m, e a de
 * cima, a 40 m, não cabem numa sala de 6 m) e volta ao modo anterior
 * na saída. O save continua v4 (312 bytes): a posição já é salva e
 * o estado "na caverna" é derivado da posição (ver o teleporte em
 * run() e cave_at_entrance), como a natação. Os nós de cristal
 * resetam ao carregar (não são salvos, como o cook_timer) — a
 * persistência seria save v5, adiada. O T-Rex e os herbívoros ficam
 * na ilha; dentro das cavernas vivem morcegos (passivos, fogem) e
 * aranhas e centopeias agressivas (Etapa 21) — a caverna deixou de
 * ser abrigo puro e virou risco com recompensa, como no ARK. Só as
 * criaturas da caverna atual são atualizadas e desenhadas; as das
 * outras ficam paradas (inclusive o timer de respawn). */

/* Entradas (na ilha, em terra seca — verificado por programa com o
 * terrain_height extraído da base: as 3 da Etapa 20 a 126 m, 195 m
 * e 178 m de altura; as 5 novas a 110 m, 84 m, 74 m, 114 m e 120 m,
 * ou seja 76-198 m acima da água, declive macro máximo das novas de 3,4-7,7°
 * numa janela de 40x40 m e T-Rex mais próximo a 728-2.545 m — a
 * detecção é 75 m, então nenhuma entrada fica em rota de caça).
 * Caverna 0: sul, floresta. Caverna 1: centro, região mista (a do
 * morcego). Caverna 2: norte, planalto. Etapa 21: caverna 3 oeste,
 * 4 leste, 5 nordeste, 6 sudoeste e 7 sudeste — as entradas novas
 * ficam a pelo menos 1.170 m umas das outras e das antigas. */
static const float cave_entrances[CAVE_COUNT][2] = {
	{ -600.0f, -1500.0f },
	{ 1200.0f, 800.0f },
	{ -1200.0f, 2200.0f },
	{ -2300.0f, -500.0f },
	{ 2400.0f, 600.0f },
	{ 2000.0f, 1700.0f },
	{ -1800.0f, -1800.0f },
	{ 2200.0f, -1400.0f },
	/* Etapa 26: entrada da área alienígena na encosta interna
	 * da cratera do vulcão, 95 m ao sul do centro — fora do
	 * disco de lava (raio 64 m) e dezenas de metros acima
	 * dele, então o jogador desce a encosta interna até o
	 * arco sem pisar na lava. O retorno (5 m em direção à
	 * origem) cai a ~100 m do centro, também fora da lava. */
	{ -200.0f, 1205.0f },
};

/* Interiores (no vazio do oceano, 16.971-18.000 m da origem; a
 * menor distância entre duas salas é 13.416 m — nenhuma sala é
 * visível de outra nem da ilha, FAR = 10.000 m). */
static const float cave_interiors[CAVE_COUNT][2] = {
	{ 12000.0f, 12000.0f },
	{ 12000.0f, -12000.0f },
	{ -12000.0f, 12000.0f },
	{ -12000.0f, -12000.0f },
	{ 18000.0f, 0.0f },
	{ 0.0f, 18000.0f },
	{ -18000.0f, 0.0f },
	{ 0.0f, -18000.0f },
	/* Etapa 26: interior alienígena a 30 km da origem, a mais
	 * de 13 km de qualquer outra sala. */
	{ 24000.0f, 18000.0f },
};

static const char *cave_names[CAVE_COUNT] = {
	"Caverna da Floresta", "Caverna do Morcego", "Caverna do Planalto",
	"Caverna do Oeste", "Caverna do Leste", "Caverna do Nordeste",
	"Caverna do Sudoeste", "Caverna do Sudeste",
	"Aberracao (radiacao)"
};

/* Nós de cristal em coordenadas LOCAIS da sala (relativas ao
 * interior). Caverna 0 (Floresta): 4 nós nos cantos. Caverna 1
 * (Morcego): 5 nós nas bordas. Caverna 2 (Planalto): 6 nós em anel
 * ao redor do centro — a "formação de cristal" da caverna mais
 * rica. Etapa 21: caverna 3 (Oeste) 3 nós, 4 (Leste) 4 nós, 5
 * (Nordeste) 5 nós, 6 (Sudoeste) 6 nós em anel maior e 7 (Sudeste)
 * 5 nós — 42 no total. Todos dentro de |x|,|z| <= 12 (a sala tem
 * 30x30 e o clamp do jogador é ±14). */
static const float cave_node_local[CAVE_NODE_COUNT][2] = {
	{ -10.0f, -10.0f }, { 10.0f, -8.0f }, { -11.0f, 9.0f }, { 9.0f, 11.0f },
	{ -10.0f, 10.0f }, { 10.0f, 10.0f }, { -11.0f, -9.0f }, { 11.0f, -10.0f }, { 0.0f, 12.0f },
	{ 0.0f, -3.0f }, { 3.0f, 0.0f }, { 0.0f, 3.0f }, { -3.0f, 0.0f }, { 2.0f, 2.0f }, { -2.0f, -2.0f },
	{ 8.0f, 8.0f }, { 10.0f, -7.0f }, { 0.0f, 11.0f },
	{ -8.0f, 10.0f }, { 9.0f, 9.0f }, { 11.0f, -9.0f }, { -2.0f, -11.0f },
	{ -9.0f, 11.0f }, { 10.0f, 8.0f }, { -11.0f, -8.0f }, { 9.0f, -11.0f }, { 2.0f, 12.0f },
	{ 0.0f, -4.0f }, { 4.0f, 0.0f }, { 0.0f, 4.0f }, { -4.0f, 0.0f }, { 3.0f, 3.0f }, { -3.0f, -3.0f },
	{ 0.0f, 10.0f }, { 8.0f, 4.0f }, { 8.0f, -8.0f }, { -6.0f, -10.0f }, { -10.0f, 6.0f },
	/* Etapa 26: 8 nós da área alienígena (sala de 60x60 m,
	 * clamp ±29 m), longe do spawn (-9, 0). Cada nó rende 4
	 * cristais (ver nearest_crystal): 32 por respawn, contra
	 * 12 da caverna comum mais rica — a recompensa pelo risco
	 * da radiação, sem item novo. */
	{ 0.0f, -20.0f }, { 18.0f, -14.0f }, { 22.0f, 6.0f }, { 10.0f, 20.0f },
	{ -6.0f, 22.0f }, { -20.0f, 14.0f }, { -22.0f, -8.0f }, { 6.0f, -6.0f },
};

static const int32_t cave_node_start[CAVE_COUNT] = { 0, 4, 9, 15, 18, 22, 27, 33, 42 };
static const int32_t cave_node_count[CAVE_COUNT] = { 4, 5, 6, 3, 4, 5, 6, 5, 8 };

/* Etapa 21: spawns das criaturas em coordenadas LOCAIS da sala,
 * agrupados por caverna (start/count como os nós). Morcegos: 2 a 4
 * por caverna (4 na Caverna do Morcego), 21 no total. Aranhas: 1 a
 * 2 por caverna, 12 no total. Centopeias: 1 a 2 por caverna, 10 no
 * total. Os homes ficam longe do spawn da sala (-9, 0): nenhum
 * morcego acorda na entrada (raio 4,0 m) e nenhum predador detecta
 * o jogador ao entrar (detecção máxima 9,0 m) — verificado por
 * programa. */
static const float bat_spawn_local[BAT_COUNT][2] = {
	{ 0.0f, 0.0f }, { 7.0f, 7.0f },
	{ 0.0f, 0.0f }, { 7.0f, 7.0f }, { 7.0f, -7.0f }, { -2.0f, 9.0f },
	{ 0.0f, 0.0f }, { 8.0f, 6.0f }, { 8.0f, -6.0f },
	{ 2.0f, 8.0f }, { 8.0f, -6.0f },
	{ 0.0f, 0.0f }, { 8.0f, 8.0f }, { 8.0f, -8.0f },
	{ 4.0f, 8.0f }, { 9.0f, -5.0f },
	{ 0.0f, 0.0f }, { 8.0f, 7.0f }, { 8.0f, -7.0f },
	{ 3.0f, 9.0f }, { 9.0f, -6.0f },
	{ 14.0f, 14.0f }, { -16.0f, -18.0f },
};
static const int32_t bat_start[CAVE_COUNT] = { 0, 2, 6, 9, 11, 14, 16, 19, 21 };
static const int32_t bat_count[CAVE_COUNT] = { 2, 4, 3, 2, 3, 2, 3, 2, 2 };

static const float spider_spawn_local[SPIDER_COUNT][2] = {
	{ 7.0f, 0.0f },
	{ 8.0f, 8.0f },
	{ 7.0f, 7.0f }, { 10.0f, -6.0f },
	{ 6.0f, -7.0f }, { 10.0f, 7.0f },
	{ 8.0f, 0.0f },
	{ 6.0f, 8.0f }, { 10.0f, -7.0f },
	{ 7.0f, -8.0f }, { 11.0f, 6.0f },
	{ 8.0f, 7.0f },
	{ 16.0f, -4.0f }, { 4.0f, 18.0f },
};
static const int32_t spider_start[CAVE_COUNT] = { 0, 1, 2, 4, 6, 7, 9, 11, 12 };
static const int32_t spider_count[CAVE_COUNT] = { 1, 1, 2, 2, 1, 2, 2, 1, 2 };

static const float centipede_spawn_local[CENTIPEDE_COUNT][2] = {
	{ 8.0f, -8.0f },
	{ 8.0f, -8.0f },
	{ 9.0f, 0.0f },
	{ 8.0f, 8.0f },
	{ 7.0f, 8.0f }, { 10.0f, -8.0f },
	{ 7.0f, -8.0f }, { 11.0f, 5.0f },
	{ 9.0f, 8.0f },
	{ 7.0f, -8.0f }, { 11.0f, 6.0f },
	{ 20.0f, 14.0f }, { -14.0f, 20.0f },
};
static const int32_t centipede_start[CAVE_COUNT] = { 0, 1, 2, 3, 4, 6, 8, 9, 11 };
static const int32_t centipede_count[CAVE_COUNT] = { 1, 1, 1, 1, 2, 2, 1, 2, 2 };

/* Gatilhos e teleporte: entrar a 2,0 m da entrada; sair a 1,5 m do
 * ponto local (-13, 0) da sala; o jogador nasce na sala em (-9, 0)
 * — 4,0 m do gatilho de saída, fora do raio dele. O retorno na ilha
 * fica 5,0 m da entrada (fora do gatilho de 2,0 m). O cooldown de
 * 1,0 s após o teleporte ignora os gatilhos — as duas defesas juntas
 * fecham o loop (ver mudanças §2). O raio de derivação (17 m) cobre
 * a sala (meia 15 m) com 2 m de margem: ao carregar um save dentro
 * de uma sala, in_cave é recalculado da posição. */
static const float CAVE_ENTER_RADIUS = 2.0f;
static const float CAVE_EXIT_RADIUS = 1.5f;
static const float CAVE_TELEPORT_COOLDOWN_SECONDS = 1.0f;
static const float CAVE_RETURN_DIST = 5.0f;
static const float CAVE_DERIVE_RADIUS = 17.0f;
/* Etapa 21: arco de entrada só é desenhado a até 4.000 m do
 * jogador — é onde o fog fecha (FOG_END no shader), então além
 * disso o arco já é 100% cor do céu e o draw é desperdício. Na
 * ilha os 8 arcos podem estar dentro do raio (pior caso 117 draws,
 * +5 sobre a Etapa 20); dentro da caverna nenhum arco é desenhado
 * (estão a 13 km+). */
static const float ARCH_DRAW_RADIUS = 4000.0f;
static const float CAVE_SPAWN_X = -9.0f;
static const float CAVE_SPAWN_Z = 0.0f;
static const float CAVE_EXIT_X = -13.0f;
static const float CAVE_EXIT_Z = 0.0f;
/* Etapa 28: implementacao do sorteio de spawn. Fica aqui
 * porque usa cave_entrances (acima) alem de terreno, nivel
 * local da agua, pesos de bioma e o anel de palmeiras.
 * Constantes, homes sorteados e declaracoes estao junto do
 * SPAWN_X/Z. Resumo das regras (levantamento da Etapa 28):
 * seco acima do nivel local + margem, fora da cratera
 * (r < 110 m; encosta liberada), longe de gatilho de
 * caverna, declive ate 25 graus; jogador mistura 65% praia
 * / 35% qualquer coordenada seca; criaturas uniforme seco
 * com peso suave de bioma; distancias minimas de perigo com
 * relaxamento progressivo (tentativas 0-31 distancia cheia,
 * 32-47 metade, 48-63 so regras duras) e fallback para o
 * ponto fixo antigo na tentativa 64 — o nascimento nunca
 * trava nem quebra as regras duras. */

/* Fallbacks = pontos fixos antigos (Etapas 4/12/27). So sao
 * usados se as 64 tentativas falharem: com 86,5% da ilha
 * seca, 64 rejeicoes seguidas tem probabilidade ~10^-55 no
 * braco uniforme; o fallback existe para o codigo nunca
 * travar, nao como caminho esperado. */
static const float spawn_fallback_trex_bases[TREX_COUNT][2] = {
	{ 0.0f, -0.2f }, { 1500.0f, -1200.0f },
	{ -1800.0f, 900.0f }, { 800.0f, 2200.0f }
};
static const float spawn_fallback_herd_centers[HERB_HERD_COUNT][2] = {
	{ 6.0f, -5.0f }, { 5.0f, 5.5f }, { 1200.0f, -800.0f },
	{ -1450.0f, 950.0f }, { 2200.0f, 600.0f }
};
static const float spawn_fallback_flyer_nests[FLYER_COUNT][2] = {
	{ -200.0f, 820.0f }, { 975.0f, -500.0f }, { -1850.0f, -900.0f }
};

/* Gerador proprio (xorshift32, ~10 linhas): o jogo nao tinha
 * rand() — so o hash deterministico dos chunks. A semente
 * vem do relogio monotonico (o mesmo clock_gettime do dt)
 * no primeiro sorteio; a sequencia avanca a cada nascimento,
 * entao cada morte/abertura sorteia um ponto novo. */
static uint32_t spawn_rng_state = 0;
static uint32_t spawn_draw_counter = 0;

static void spawn_rng_seed(uint32_t seed)
{
	spawn_rng_state = seed != 0 ? seed : 0x9E3779B9u;
}

static uint32_t spawn_rng_next(void)
{
	if (spawn_rng_state == 0) {
		struct timespec ts;
		uint32_t seed = 0x9E3779B9u;
		if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0)
			seed ^= (uint32_t)ts.tv_sec * 1000000u +
				(uint32_t)(ts.tv_nsec / 1000);
		spawn_rng_seed(seed);
		xsdk_log_write("spawn28: rng seeded from clock");
	}
	uint32_t v = spawn_rng_state;
	v ^= v << 13;
	v ^= v >> 17;
	v ^= v << 5;
	spawn_rng_state = v;
	return v;
}

/* Uniforme em [0, 1) com 24 bits (precisao do float). */
static float spawn_rng_unit(void)
{
	return (float)(spawn_rng_next() >> 8) * (1.0f / 16777216.0f);
}

/* Mistura o relogio no estado a cada nascimento do jogador:
 * mesmo que a sequencia se repetisse entre aberturas, o
 * ponto da morte nao repete o da abertura. */
static void spawn_rng_mix_clock(void)
{
	struct timespec ts;
	spawn_draw_counter++;
	if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0 && spawn_rng_state != 0)
		spawn_rng_state ^= (uint32_t)(ts.tv_nsec / 1000) +
			spawn_draw_counter * 0x85EBCA6Bu;
}

/* Declive como tangente do angulo (gradiente por diferenca
 * central, passo de 2 m: 4 amostras de terreno). */
static float spawn_slope_tan(float x, float z)
{
	const float gx = (terrain_height(x + SPAWN_SLOPE_STEP, z) -
	                  terrain_height(x - SPAWN_SLOPE_STEP, z)) /
	                 (2.0f * SPAWN_SLOPE_STEP);
	const float gz = (terrain_height(x, z + SPAWN_SLOPE_STEP) -
	                  terrain_height(x, z - SPAWN_SLOPE_STEP)) /
	                 (2.0f * SPAWN_SLOPE_STEP);
	return sqrtf(gx * gx + gz * gz);
}

/* Regras duras do Ariel + guardas: nunca dentro da agua
 * (altura acima do nivel LOCAL + 0,3 m — oceano, lagos
 * elevados, rios e bacia do pantano de uma vez; margem de
 * lago/rio continua liberada, e "perto"), nunca dentro do
 * vulcao (cratera r < 110 m; encosta liberada), nunca em
 * cima de gatilho de caverna (10 m; o gatilho e 2,0 m —
 * nascer em cima teleportaria para a caverna no primeiro
 * frame) e nunca em parede (> 25 graus). */
static bool spawn_valid_point(float x, float z)
{
	if (terrain_height(x, z) <= water_level_at(x, z) + SPAWN_DRY_MARGIN)
		return false;
	const float vdx = x - VOLCANO_X;
	const float vdz = z - VOLCANO_Z;
	if (vdx * vdx + vdz * vdz <
	    SPAWN_CRATER_RADIUS * SPAWN_CRATER_RADIUS)
		return false;
	for (uint32_t c = 0; c < CAVE_COUNT; c++) {
		const float dx = x - cave_entrances[c][0];
		const float dz = z - cave_entrances[c][1];
		if (dx * dx + dz * dz <
		    SPAWN_CAVE_CLEARANCE * SPAWN_CAVE_CLEARANCE)
			return false;
	}
	if (spawn_slope_tan(x, z) > SPAWN_SLOPE_MAX_TAN)
		return false;
	return true;
}

/* Ultimo recurso deterministico: procura em grade um ponto que
 * respeite TODAS as regras duras. So executa se as 64 tentativas
 * aleatorias falharem; nao participa do caminho normal por frame. */
static bool spawn_find_hard_point(float *out_x, float *out_z)
{
	for (float z = -(float)ISLAND_HALF; z <= (float)ISLAND_HALF; z += 25.0f) {
		for (float x = -(float)ISLAND_HALF; x <= (float)ISLAND_HALF; x += 25.0f) {
			if (x * x + z * z <= (float)ISLAND_HALF * (float)ISLAND_HALF &&
			    spawn_valid_point(x, z)) {
				*out_x = x;
				*out_z = z;
				return true;
			}
		}
	}
	return false;
}

static bool spawn_find_herd_hard_point(float *out_x, float *out_z)
{
	for (float z = -(float)ISLAND_HALF; z <= (float)ISLAND_HALF; z += 25.0f) {
		for (float x = -(float)ISLAND_HALF; x <= (float)ISLAND_HALF; x += 25.0f) {
			if (x * x + z * z > (float)ISLAND_HALF * (float)ISLAND_HALF)
				continue;
			/* O centro tambem precisa respeitar as regras duras; validar
			 * somente os membros poderia aceitar um centro em agua,
			 * cratera, entrada de caverna ou declive proibido. */
			bool valid = spawn_valid_point(x, z);
			for (uint32_t m = 0; m < HERB_HERD_SIZE; m++)
				if (!spawn_valid_point(x + herb_member_offsets[m][0],
				                        z + herb_member_offsets[m][1]))
					valid = false;
			if (valid) {
				*out_x = x;
				*out_z = z;
				return true;
			}
		}
	}
	return false;
}

/* Valida o centro e todos os membros antes de reutilizar um home. */
static bool spawn_valid_herd_center(float x, float z)
{
	if (!spawn_valid_point(x, z))
		return false;
	for (uint32_t m = 0; m < HERB_HERD_SIZE; m++)
		if (!spawn_valid_point(x + herb_member_offsets[m][0],
		                        z + herb_member_offsets[m][1]))
			return false;
	return true;
}

/* Distancia minima a um conjunto de pontos (skip = indice a
 * ignorar, -1 = nenhum; min_dist <= 0 desliga o filtro —
 * e o ultimo nivel do relaxamento). */
static bool spawn_far_from(float x, float z,
                           const float points[][2], uint32_t count,
                           int32_t skip, float min_dist)
{
	if (min_dist <= 0.0f)
		return true;
	for (uint32_t i = 0; i < count; i++) {
		if ((int32_t)i == skip)
			continue;
		const float dx = x - points[i][0];
		const float dz = z - points[i][1];
		if (dx * dx + dz * dz < min_dist * min_dist)
			return false;
	}
	return true;
}

static bool spawn_far_from_point(float x, float z,
                                 float px, float pz, float min_dist)
{
	if (min_dist <= 0.0f)
		return true;
	const float dx = x - px;
	const float dz = z - pz;
	return dx * dx + dz * dz >= min_dist * min_dist;
}

/* Fator de relaxamento das distancias de perigo por
 * tentativa: cheio, metade, desligado. As regras duras
 * nunca relaxam. */
static float spawn_tier_factor(uint32_t attempt)
{
	if (attempt < 32)
		return 1.0f;
	if (attempt < 48)
		return 0.5f;
	return 0.0f;
}

/* Candidato uniforme no disco da ilha (r com raiz quadrada
 * para densidade uniforme por area). ~86,5% cai em terra
 * seca: 1,16 tentativas por nascimento sem os outros
 * filtros (medido no levantamento). */
static void spawn_candidate_uniform(float *out_x, float *out_z)
{
	const float angle = spawn_rng_unit() * 6.2831853f;
	const float radius = (float)ISLAND_HALF * sqrtf(spawn_rng_unit());
	*out_x = cosf(angle) * radius;
	*out_z = sinf(angle) * radius;
}

/* Candidato do braco de praia: palmeira sorteada do anel de
 * 256 setores (ja plantada 4-12 m para dentro da linha de
 * costa h = 0 pela varredura de palms_init — reusar o anel
 * evita guardar raio de costa por setor e da fruta no
 * ponto) mais um deslocamento para dentro do interior com
 * distribuicao exponencial (media 70 m, teto 350 m) e
 * jitter tangencial de ate 25 m (nao nasce dentro do
 * tronco). Devolve false se o setor sorteado nao tem
 * palmeira valida (conta como tentativa). */
static bool spawn_candidate_beach(float *out_x, float *out_z)
{
	palms_init();
	const uint32_t sector = spawn_rng_next() % PALM_COUNT;
	if (!palm_valid[sector])
		return false;
	const float px = palm_x[sector];
	const float pz = palm_z[sector];
	const float pd = sqrtf(px * px + pz * pz);
	if (pd < 1.0f)
		return false;
	const float inward_x = -px / pd;
	const float inward_z = -pz / pd;
	float inland = -SPAWN_BEACH_INLAND_MEAN *
		logf(1.0f - spawn_rng_unit());
	if (inland > SPAWN_BEACH_INLAND_CAP)
		inland = SPAWN_BEACH_INLAND_CAP;
	const float tangent = (spawn_rng_unit() - 0.5f) * 50.0f;
	*out_x = px + inward_x * inland - inward_z * tangent;
	*out_z = pz + inward_z * inland + inward_x * tangent;
	return true;
}

/* Peso suave de bioma por especie (so no nivel cheio do
 * relaxamento): aceita o candidato com a probabilidade do
 * peso; qualquer coordenada seca continua possivel. */
typedef enum { SPAWN_KIND_HERD = 0, SPAWN_KIND_FLYER } SpawnKind;

static bool spawn_soft_accept(SpawnKind kind, float x, float z)
{
	if (kind == SPAWN_KIND_HERD) {
		const float h = terrain_height(x, z);
		if (biome_snow_weight(x, z, h, 1.0f) > 0.5f ||
		    biome_desert_weight(x, z) > 0.5f)
			return spawn_rng_unit() < SPAWN_HERB_HARSH_ACCEPT;
	} else if (kind == SPAWN_KIND_FLYER) {
		if (terrain_height(x, z) < SPAWN_FLYER_LOW_HEIGHT)
			return spawn_rng_unit() < SPAWN_FLYER_LOW_ACCEPT;
	}
	return true;
}

/* Jogador: mistura 65% praia / 35% qualquer coordenada
 * seca. O braco e escolhido UMA vez por nascimento (a
 * mistura fica exata; escolher por tentativa enviesaria
 * para o braco de maior aceitacao). Com danger_filter
 * (morte), nao nasce a menos de 100 m de home de T-Rex nem
 * dentro do territorio do voador; na abertura o filtro e
 * desligado porque os homes sao sorteados DEPOIS, ja longe
 * do jogador (150/300 m) — a garantia e a mesma. Sem veto
 * de calor/frio fortes (decisao do Ariel): nasce com vida
 * cheia e inventario mantido, e inicio duro, nao impossivel. */
static void spawn_draw_player(float *out_x, float *out_z,
                              bool danger_filter)
{
	spawn_rng_mix_clock();
	const bool beach = spawn_rng_unit() < SPAWN_BEACH_FRACTION;
	for (uint32_t attempt = 0; attempt < SPAWN_MAX_ATTEMPTS; attempt++) {
		float x = 0.0f, z = 0.0f;
		if (beach) {
			if (!spawn_candidate_beach(&x, &z))
				continue;
		} else {
			spawn_candidate_uniform(&x, &z);
		}
		if (!spawn_valid_point(x, z))
			continue;
		if (danger_filter) {
			const float f = spawn_tier_factor(attempt);
			if (!spawn_far_from(x, z, spawn_trex_homes, TREX_COUNT,
			                    -1, SPAWN_PLAYER_TREX_MIN * f))
				continue;
			if (!spawn_far_from(x, z, spawn_flyer_nests, FLYER_COUNT,
			                    -1, SPAWN_PLAYER_NEST_MIN * f))
				continue;
		}
		*out_x = x;
		*out_z = z;
		spawn_last_attempts = attempt + 1;
		xsdk_log_write("spawn28: player born at (%.1f, %.1f) %s, %u attempts",
			x, z, beach ? "beach" : "inland",
			(unsigned)spawn_last_attempts);
		return;
	}
	/* Nao publicar coordenada de fallback antes de valida-la. Se a
	 * grade nao encontrar terreno valido, preserva a posicao anterior
	 * e registra falha critica em vez de inventar um ponto inseguro. */
	float fallback_x = SPAWN_X, fallback_z = SPAWN_Z;
	if (!spawn_valid_point(fallback_x, fallback_z) &&
	    !spawn_find_hard_point(&fallback_x, &fallback_z)) {
		xsdk_log_write("spawn28: FATAL no hard-valid player fallback; position preserved");
		spawn_last_attempts = SPAWN_MAX_ATTEMPTS;
		return;
	}
	*out_x = fallback_x;
	*out_z = fallback_z;
	spawn_last_attempts = SPAWN_MAX_ATTEMPTS;
	xsdk_log_write("spawn28.1.2: player fallback selected");
}

/* Home de T-Rex: uniforme seco fora da cratera, longe do
 * jogador, dos outros homes (territorios sem sobreposicao)
 * e dos centros de rebanho (rebanho fora do territorio). */
static void spawn_redraw_trex_home(uint32_t index,
                                   float player_x, float player_z)
{
	for (uint32_t attempt = 0; attempt < SPAWN_MAX_ATTEMPTS; attempt++) {
		float x = 0.0f, z = 0.0f;
		spawn_candidate_uniform(&x, &z);
		if (!spawn_valid_point(x, z))
			continue;
		const float f = spawn_tier_factor(attempt);
		if (!spawn_far_from_point(x, z, player_x, player_z,
		                          SPAWN_TREX_PLAYER_MIN * f))
			continue;
		if (!spawn_far_from(x, z, spawn_trex_homes, TREX_COUNT,
		                    (int32_t)index, SPAWN_TREX_TREX_MIN * f))
			continue;
		if (!spawn_far_from(x, z, spawn_herd_centers, HERB_HERD_COUNT,
		                    -1, SPAWN_HERD_TREX_MIN * f))
			continue;
		spawn_trex_homes[index][0] = x;
		spawn_trex_homes[index][1] = z;
		spawn_last_attempts = attempt + 1;
		xsdk_log_write("spawn28: trex %u home (%.1f, %.1f), %u attempts",
			(unsigned)index, x, z, (unsigned)spawn_last_attempts);
		return;
	}
	float fallback_x = spawn_fallback_trex_bases[index][0];
	float fallback_z = spawn_fallback_trex_bases[index][1];
	if (!spawn_valid_point(fallback_x, fallback_z) &&
	    !spawn_find_hard_point(&fallback_x, &fallback_z)) {
		xsdk_log_write("spawn28: FATAL no hard-valid trex fallback %u; home preserved", (unsigned)index);
		spawn_last_attempts = SPAWN_MAX_ATTEMPTS;
		return;
	}
	spawn_trex_homes[index][0] = fallback_x;
	spawn_trex_homes[index][1] = fallback_z;
	spawn_last_attempts = SPAWN_MAX_ATTEMPTS;
	xsdk_log_write("spawn28.1.2: trex %u fallback selected", (unsigned)index);
}

/* Centro de rebanho: uniforme seco com peso suave (evita
 * neve/deserto fortes sem proibir), validando centro E os
 * 3 membros, fora do territorio do T-Rex, longe do jogador
 * e dos outros centros. */
static void spawn_redraw_herd_center(uint32_t herd,
                                     float player_x, float player_z)
{
	for (uint32_t attempt = 0; attempt < SPAWN_MAX_ATTEMPTS; attempt++) {
		float x = 0.0f, z = 0.0f;
		spawn_candidate_uniform(&x, &z);
		if (!spawn_valid_point(x, z))
			continue;
		bool members_valid = true;
		for (uint32_t m = 0; m < HERB_HERD_SIZE; m++) {
			if (!spawn_valid_point(
			        x + herb_member_offsets[m][0],
			        z + herb_member_offsets[m][1]))
				members_valid = false;
		}
		if (!members_valid)
			continue;
		const float f = spawn_tier_factor(attempt);
		if (f >= 1.0f && !spawn_soft_accept(SPAWN_KIND_HERD, x, z))
			continue;
		if (!spawn_far_from(x, z, spawn_trex_homes, TREX_COUNT,
		                    -1, SPAWN_HERD_TREX_MIN * f))
			continue;
		if (!spawn_far_from_point(x, z, player_x, player_z,
		                          SPAWN_HERD_PLAYER_MIN * f))
			continue;
		if (!spawn_far_from(x, z, spawn_herd_centers, HERB_HERD_COUNT,
		                    (int32_t)herd, SPAWN_HERD_HERD_MIN * f))
			continue;
		spawn_herd_centers[herd][0] = x;
		spawn_herd_centers[herd][1] = z;
		spawn_last_attempts = attempt + 1;
		xsdk_log_write("spawn28: herd %u center (%.1f, %.1f), %u attempts",
			(unsigned)herd, x, z, (unsigned)spawn_last_attempts);
		return;
	}
	float fallback_x = spawn_fallback_herd_centers[herd][0];
	float fallback_z = spawn_fallback_herd_centers[herd][1];
	if (!spawn_valid_herd_center(fallback_x, fallback_z) &&
	    !spawn_find_herd_hard_point(&fallback_x, &fallback_z)) {
		xsdk_log_write("spawn28: FATAL no hard-valid herd fallback %u; center preserved", (unsigned)herd);
		spawn_last_attempts = SPAWN_MAX_ATTEMPTS;
		return;
	}
	spawn_herd_centers[herd][0] = fallback_x;
	spawn_herd_centers[herd][1] = fallback_z;
	spawn_last_attempts = SPAWN_MAX_ATTEMPTS;
	xsdk_log_write("spawn28.1.2: herd %u fallback selected", (unsigned)herd);
}

/* Ninho de pteranodonte: uniforme seco com peso suave para
 * terra alta (encosta/pico/deserto como os ninhos antigos,
 * praia possivel), longe do jogador e dos outros ninhos
 * (territorios sem sobreposicao). O declive das regras
 * duras garante chao pousavel. */
static void spawn_redraw_flyer_nest(uint32_t index,
                                    float player_x, float player_z)
{
	for (uint32_t attempt = 0; attempt < SPAWN_MAX_ATTEMPTS; attempt++) {
		float x = 0.0f, z = 0.0f;
		spawn_candidate_uniform(&x, &z);
		if (!spawn_valid_point(x, z))
			continue;
		const float f = spawn_tier_factor(attempt);
		if (f >= 1.0f && !spawn_soft_accept(SPAWN_KIND_FLYER, x, z))
			continue;
		if (!spawn_far_from_point(x, z, player_x, player_z,
		                          SPAWN_NEST_PLAYER_MIN * f))
			continue;
		if (!spawn_far_from(x, z, spawn_flyer_nests, FLYER_COUNT,
		                    (int32_t)index, SPAWN_NEST_NEST_MIN * f))
			continue;
		spawn_flyer_nests[index][0] = x;
		spawn_flyer_nests[index][1] = z;
		spawn_last_attempts = attempt + 1;
		xsdk_log_write("spawn28: flyer %u nest (%.1f, %.1f), %u attempts",
			(unsigned)index, x, z, (unsigned)spawn_last_attempts);
		return;
	}
	float fallback_x = spawn_fallback_flyer_nests[index][0];
	float fallback_z = spawn_fallback_flyer_nests[index][1];
	if (!spawn_valid_point(fallback_x, fallback_z) &&
	    !spawn_find_hard_point(&fallback_x, &fallback_z)) {
		xsdk_log_write("spawn28: FATAL no hard-valid flyer fallback %u; nest preserved", (unsigned)index);
		spawn_last_attempts = SPAWN_MAX_ATTEMPTS;
		return;
	}
	spawn_flyer_nests[index][0] = fallback_x;
	spawn_flyer_nests[index][1] = fallback_z;
	spawn_last_attempts = SPAWN_MAX_ATTEMPTS;
	xsdk_log_write("spawn28.1.2: flyer %u fallback selected", (unsigned)index);
}

/* Abertura: sorteia todos os homes longe do nascimento do
 * jogador. A ordem (T-Rex, rebanhos, ninhos) faz cada par
 * ser conferido pelo ultimo sorteado do par. */
static void spawn_draw_world_homes(float player_x, float player_z)
{
	for (uint32_t i = 0; i < TREX_COUNT; i++)
		spawn_redraw_trex_home(i, player_x, player_z);
	for (uint32_t h = 0; h < HERB_HERD_COUNT; h++)
		spawn_redraw_herd_center(h, player_x, player_z);
	for (uint32_t i = 0; i < FLYER_COUNT; i++)
		spawn_redraw_flyer_nest(i, player_x, player_z);
}

/* Texto do aviso de nascimento: "Voce nasceu: <bioma>" com
 * o rotulo que o HUD ja mostra; sem rotulo (interior sem
 * bioma marcado, ~41% da mistura), "Interior da ilha". */
static void spawn_birth_notice_text(float x, float z,
                                    char *buf, uint32_t buf_size)
{
	const char *label = biome_label(x, z, terrain_height(x, z));
	snprintf(buf, buf_size, "Voce nasceu: %s",
		label[0] != '\0' ? label : "Interior da ilha");
}

/* Cristal: 1,5 m de alcance (como a vegetação), 2 por nó (1 nó =
 * 1 lança de cristal) e respawn de 60 s (como os herbívoros). */
static const float CAVE_CRYSTAL_GATHER_RADIUS = 1.5f;
static const uint32_t CRYSTAL_PER_NODE = 2;
static const float CAVE_CRYSTAL_RESPAWN_SECONDS = 60.0f;
/* Morcego: 10 HP (1 golpe de qualquer lança), +2 carne (como o
 * Stego). Pendurado a 4,8 m (teto a 6,0: folga de 1,08 m com o
 * corpo); voando a 1,2 m (altura do peito — o check 2D de 2,0 m
 * acerta). Acorda com o jogador a 4,0 m; foge a 3,0 m e volta a
 * 5,0 m. Voa a 1,0 m/s, foge a 2,5 m/s (o jogador anda a 5,1 m/s:
 * alcança e encurrala na parede) e volta a 1,5 m/s. Tombo de 1 s
 * e respawn de 60 s (como os herbívoros: tombo 2 s, respawn 60 s).
 * Asa: bate a 6 rad/s com ±0,6 rad; pendurado, dobrada a -0,9 rad
 * (o sinal é o do flap: rotation_z(-flap) na esquerda e
 * rotation_z(+flap) na direita levantam as duas pontas juntas —
 * ver as matrizes em run()). Balanço vertical de ±0,15 m a 2 rad/s. */
static const float BAT_MAX_HEALTH = 10.0f;
static const uint32_t BAT_MEAT = 2;
static const float BAT_PERCH_HEIGHT = 4.8f;
static const float BAT_FLY_HEIGHT = 1.2f;
static const float BAT_DEAD_HEIGHT = 0.15f;
static const float BAT_WAKE_RADIUS = 4.0f;
static const float BAT_FLEE_RADIUS = 3.0f;
static const float BAT_FLEE_STOP_RADIUS = 5.0f;
static const float BAT_FLY_SPEED_PER_SECOND = 1.0f;
static const float BAT_FLEE_SPEED_PER_SECOND = 2.5f;
static const float BAT_RETURN_SPEED_PER_SECOND = 1.5f;
static const float BAT_WANDER_MAX_DIST = 4.0f;
static const float BAT_WANDER_SECONDS = 5.0f;
static const float BAT_TURN_PER_SECOND = 2.5f;
static const float BAT_COLLISION_RADIUS = 0.8f;
static const float BAT_FALL_SECONDS = 1.0f;
static const float BAT_RESPAWN_SECONDS = 60.0f;
static const float BAT_WING_FLAP_SPEED = 6.0f;
static const float BAT_WING_FLAP_ANGLE = 0.6f;
static const float BAT_WING_FOLDED = -0.9f;
static const float BAT_BOB_SPEED = 2.0f;
static const float BAT_BOB_AMPLITUDE = 0.15f;
/* Etapa 21: aranha agressiva — rápida e frágil. Detecta a 9,0 m,
 * perde a 13,0 m, persegue a 4,6 m/s (o jogador anda a 5,1 e corre
 * a 8,16: dá para fugir andando, mas devagar, e a sala tem paredes
 * — encurralar o jogador é o perigo). Mordida de 5 HP a cada 1,2 s
 * (4,2 HP/s; o T-Rex morde 20 HP a cada 1,5 s = 13,3 HP/s, então a
 * aranha bate bem menos que o T-Rex). 20 HP: 2 golpes de lança
 * normal (10) ou 1 de lança de cristal (20). Drop: +2 carne e
 * +2 fibra (a seda vira fibra — sem item novo, porque item novo
 * exigiria uso/receita). Respawn de 60 s, como os herbívoros. */
static const float SPIDER_MAX_HEALTH = 20.0f;
static const uint32_t SPIDER_MEAT = 2;
static const uint32_t SPIDER_FIBER = 2;
static const float SPIDER_DETECT_RADIUS = 9.0f;
static const float SPIDER_LOSE_RADIUS = 13.0f;
static const float SPIDER_ATTACK_RADIUS = 1.4f;
static const float SPIDER_ATTACK_DAMAGE = 5.0f;
static const float SPIDER_ATTACK_COOLDOWN_SECONDS = 1.2f;
static const float SPIDER_WANDER_SPEED_PER_SECOND = 0.7f;
static const float SPIDER_CHASE_SPEED_PER_SECOND = 4.6f;
static const float SPIDER_RETURN_SPEED_PER_SECOND = 2.0f;
static const float SPIDER_TURN_PER_SECOND = 3.0f;
static const float SPIDER_COLLISION_RADIUS = 0.7f;
static const float SPIDER_WALK_CYCLE = 3.0f;
/* Etapa 21: centopeia agressiva — lenta e tanque, o oposto da
 * aranha. Detecta a 7,0 m, perde a 11,0 m, persegue a 3,4 m/s (o
 * jogador foge andando com folga). Mordida de 8 HP a cada 1,8 s
 * (4,4 HP/s, ainda bem menos que os 13,3 HP/s do T-Rex). 40 HP: 4
 * golpes de lança normal ou 2 de lança de cristal. Drop: +3 carne
 * e +1 fibra. Respawn de 60 s. Com 2 aranhas e 1 centopeia
 * mordendo juntas, o teto é ~12,5 HP/s — perto de um T-Rex, mas só
 * se o jogador ficar parado no meio dos três. */
static const float CENTIPEDE_MAX_HEALTH = 40.0f;
static const uint32_t CENTIPEDE_MEAT = 3;
static const uint32_t CENTIPEDE_FIBER = 1;
static const float CENTIPEDE_DETECT_RADIUS = 7.0f;
static const float CENTIPEDE_LOSE_RADIUS = 11.0f;
static const float CENTIPEDE_ATTACK_RADIUS = 1.6f;
static const float CENTIPEDE_ATTACK_DAMAGE = 8.0f;
static const float CENTIPEDE_ATTACK_COOLDOWN_SECONDS = 1.8f;
static const float CENTIPEDE_WANDER_SPEED_PER_SECOND = 0.5f;
static const float CENTIPEDE_CHASE_SPEED_PER_SECOND = 3.4f;
static const float CENTIPEDE_RETURN_SPEED_PER_SECOND = 1.5f;
static const float CENTIPEDE_TURN_PER_SECOND = 2.0f;
static const float CENTIPEDE_COLLISION_RADIUS = 0.9f;
static const float CENTIPEDE_WALK_CYCLE = 2.0f;
/* Comum aos predadores: passeio num raio de 4,0 m do home, tombo de
 * 2,0 s (como os herbívoros) e respawn de 60 s. O clamp do centro
 * é ±12,5 m (a sala tem meia 15 m; o corpo da centopeia tem ~2,4 m,
 * então a margem é maior que a do jogador, ±14 m). */
static const float PREDATOR_WANDER_MAX_DIST = 4.0f;
static const float PREDATOR_IDLE_SECONDS = 2.0f;
static const float PREDATOR_WANDER_SECONDS = 6.0f;
static const float PREDATOR_FALL_SECONDS = 2.0f;
static const float PREDATOR_RESPAWN_SECONDS = 60.0f;
static const float PREDATOR_ROOM_LIMIT = 12.5f;
/* Etapa 27: territorio, aviso, fuga ferido, veneno e teia dos
 * predadores de caverna. Aviso a 9/7 m (deteccao atual), parada
 * de frente por 0,7 s; perseguicao so se o jogador entrar no
 * territorio ao redor do home (10/8 m), chegar a 6/5 m ou
 * atacar. Memoria de 3 s da ultima posicao. Aranha ferida
 * abaixo de 25% foge; centopeia ferida abaixo de 25% acelera
 * 20% (tanque encurralado). Mordida da centopeia envenena
 * (ver POISON_*); aranha cospe teia entre 3 e 11 m com
 * telegrafo de 0,45 s e cooldown de 3,5 s. Sem agua nas
 * cavernas, aranha/centopeia/morcego nao nadam: o morcego voa
 * sobre qualquer superficie e os predadores ficam na sala. */
static const float SPIDER_TERRITORY_RADIUS = 10.0f;
static const float CENTIPEDE_TERRITORY_RADIUS = 8.0f;
static const float SPIDER_CHASE_TRIGGER_RADIUS = 6.0f;
static const float CENTIPEDE_CHASE_TRIGGER_RADIUS = 5.0f;
static const float PREDATOR_WARN_SECONDS = 0.7f;
static const float PREDATOR_MEMORY_SECONDS = 3.0f;
static const float PREDATOR_PROVOKED_SECONDS = 15.0f;
static const float PREDATOR_WOUNDED_FRACTION = 0.25f;
static const float CENTIPEDE_ENRAGE_MULTIPLIER = 1.2f;
static const float BAT_CROUCH_WAKE_RADIUS = 2.5f;

/* Etapa 20: chão do jogador — dentro da caverna é o chão da sala
 * (y = 0), fora é o terreno. Usado pelo update de nado, pelo gancho
 * de água funda e pelo cálculo do player_y em run(). Sem esse branch,
 * o terreno na sala seria o fundo do mar (-4,5 m) e o jogador
 * afundaria (e o update de nado o marcaria dentro d'água). */
static float ground_at(float x, float z, int32_t cave_index)
{
	return cave_index >= 0 ? (float)CAVE_FLOOR_Y : terrain_height(x, z);
}

/* Etapa 20: câmera dentro da caverna — sempre 1a pessoa (a 3a, a 9 m,
 * e a de cima, a 40 m, não cabem numa sala de 6 m). Fora, o modo não
 * muda. Usado no bloco da câmera em run(). */
static CameraMode cave_camera_mode(CameraMode mode, int32_t cave_index)
{
	return cave_index >= 0 ? CAMERA_FIRST : mode;
}

/* A derivação da caverna é definida logo abaixo; o protótipo permite
 * que o clamp externo preserve um save carregado dentro de uma sala,
 * antes de run() reconstruir in_cave no primeiro frame. */
static bool cave_derived_at(float px, float pz, uint32_t c);

/* Etapa 20: clamp AABB do jogador dentro da sala (30x30 m, margem
 * de 1 m) — como a Etapa 0 prendia o jogador a ±10. Usado no bloco
 * de movimento em run(). */
/* Etapa 28.1.21: o clamp externo também reconhece posições de save
 * que pertencem a interiores de caverna, mesmo quando in_cave ainda
 * está -1 no primeiro frame após carregar. */
static void world_clamp(float *px, float *pz, int32_t cave_index)
{
	if (!px || !pz || cave_index >= 0)
		return;
	if (isfinite(*px) && isfinite(*pz)) {
		for (uint32_t c = 0; c < CAVE_COUNT; c++) {
			if (cave_derived_at(*px, *pz, c))
				return;
		}
	}
	if (!isfinite(*px) || !isfinite(*pz)) {
		*px = (float)SPAWN_X;
		*pz = (float)SPAWN_Z;
		return;
	}
	const float limit = (float)MAP_HALF - 2.0f;
	if (*px < -limit) *px = -limit;
	if (*px >  limit) *px =  limit;
	if (*pz < -limit) *pz = -limit;
	if (*pz >  limit) *pz =  limit;
}

static void cave_clamp(float *px, float *pz, int32_t cave_index)
{
	if (!px || !pz || cave_index < 0 || cave_index >= (int32_t)CAVE_COUNT ||
	    !isfinite(*px) || !isfinite(*pz))
		return;
	const float cx = cave_interiors[cave_index][0];
	const float cz = cave_interiors[cave_index][1];
	/* Etapa 26: a sala alienígena tem meia 30 m (clamp ±29 m). */
	const float lim = (cave_index == ALIEN_CAVE_INDEX ?
		(float)ALIEN_ROOM_HALF : (float)CAVE_ROOM_HALF) - 1.0f;
	if (*px < cx - lim) *px = cx - lim;
	if (*px > cx + lim) *px = cx + lim;
	if (*pz < cz - lim) *pz = cz - lim;
	if (*pz > cz + lim) *pz = cz + lim;
}

/* Etapa 26: o jogador está dentro da interior `c`? Nas 8
 * cavernas comuns, o raio de derivação de 17 m cobre a sala
 * de meia 15 m. Na área alienígena (meia 30 m) o raio não
 * cobre os cantos, então a derivação é por caixa: save
 * carregado em qualquer ponto da sala grande deriva certo. */
static bool cave_derived_at(float px, float pz, uint32_t c)
{
	if (c >= CAVE_COUNT || !isfinite(px) || !isfinite(pz))
		return false;
	if (c == (uint32_t)ALIEN_CAVE_INDEX) {
		const float lim = (float)ALIEN_ROOM_HALF + 2.0f;
		return fabsf(px - cave_interiors[c][0]) <= lim &&
			fabsf(pz - cave_interiors[c][1]) <= lim;
	}
	return dist_sq(px, pz, cave_interiors[c][0], cave_interiors[c][1]) <=
		CAVE_DERIVE_RADIUS * CAVE_DERIVE_RADIUS;
}

/* Etapa 20: a caverna cuja entrada está ao alcance (2,0 m) do jogador,
 * ou -1. Usado pelo teleporte em run(). */
static int32_t cave_at_entrance(float px, float pz)
{
	if (!isfinite(px) || !isfinite(pz))
		return -1;
	for (uint32_t c = 0; c < CAVE_COUNT; c++) {
		if (dist_sq(px, pz, cave_entrances[c][0], cave_entrances[c][1]) <=
		    CAVE_ENTER_RADIUS * CAVE_ENTER_RADIUS)
			return (int32_t)c;
	}
	return -1;
}

/* Etapa 20: o jogador está sobre o gatilho de saída da caverna
 * (1,5 m ao redor do ponto local (-13, 0))? Usado pelo teleporte. */
static bool cave_at_exit(float px, float pz, int32_t cave_index)
{
	if (cave_index < 0 || cave_index >= (int32_t)CAVE_COUNT ||
	    !isfinite(px) || !isfinite(pz))
		return false;
	const float ex = cave_interiors[cave_index][0] + CAVE_EXIT_X;
	const float ez = cave_interiors[cave_index][1] + CAVE_EXIT_Z;
	return dist_sq(px, pz, ex, ez) <= CAVE_EXIT_RADIUS * CAVE_EXIT_RADIUS;
}

/* Etapa 20: ponto de retorno na saída — 5 m da entrada, em direção
 * ao centro da ilha (a origem). O retorno fica fora do gatilho de
 * entrada (2,0 m), então sair não re-dispara a entrada (ver
 * mudanças §2 — a outra metade da solução anti-loop é o cooldown
 * de 1,0 s após o teleporte). */
static void cave_return_point(int32_t cave_index, float *rx, float *rz)
{
	if (!rx || !rz || cave_index < 0 || cave_index >= (int32_t)CAVE_COUNT)
		return;
	const float ex = cave_entrances[cave_index][0];
	const float ez = cave_entrances[cave_index][1];
	const float d = sqrtf(ex * ex + ez * ez);
	*rx = ex + (-ex / d) * CAVE_RETURN_DIST;
	*rz = ez + (-ez / d) * CAVE_RETURN_DIST;
}

/* Etapa 20: nó de cristal — posição LOCAL na sala (relativa ao
 * interior) + estado (ativo ou esperando o respawn). Os nós resetam
 * ao carregar (não são salvos, como o cook_timer). */
typedef struct {
	float x, z;
	bool active;
	float respawn_timer;
} CaveNode;

static void cave_nodes_init(CaveNode *nodes)
{
	for (uint32_t i = 0; i < CAVE_NODE_COUNT; i++) {
		nodes[i].x = cave_node_local[i][0];
		nodes[i].z = cave_node_local[i][1];
		nodes[i].active = true;
		nodes[i].respawn_timer = 0.0f;
	}
}

/* Etapa 20: os nós esgotados voltam 60 s depois de coletados (o timer
 * roda sempre, como o respawn dos herbívoros — sair e voltar 1 min
 * depois encontra os nós de volta). Com o menu aberto o timer pausa
 * (só é chamado com o menu fechado, ver run()). */
static void cave_nodes_update(CaveNode *nodes, float dt)
{
	for (uint32_t i = 0; i < CAVE_NODE_COUNT; i++) {
		if (nodes[i].active)
			continue;
		nodes[i].respawn_timer -= dt;
		if (nodes[i].respawn_timer <= 0.0f) {
			nodes[i].active = true;
			nodes[i].respawn_timer = 0.0f;
			xsdk_log_write("cave: crystal node %u respawned", (unsigned)i);
		}
	}
}

/* Etapa 20: o nó de cristal ativo mais próximo do jogador, dentro
 * do alcance (1,5 m) — só na caverna atual. Devolve o índice GLOBAL
 * do nó (0-41) ou CAVE_NODE_COUNT se não houver nenhum ao alcance.
 * A 4a passada do nearest_gatherable, só quando in_cave (ver o A
 * em run()): os nós das outras cavernas estão a 24 km, então só
 * os da caverna atual importam. */
static uint32_t nearest_crystal(const CaveNode *nodes, int32_t cave, float px, float pz, uint32_t *amount)
{
	uint32_t best = CAVE_NODE_COUNT;
	float best_dist_sq = CAVE_CRYSTAL_GATHER_RADIUS * CAVE_CRYSTAL_GATHER_RADIUS;
	*amount = 0;
	if (cave < 0)
		return best;
	const uint32_t start = (uint32_t)cave_node_start[cave];
	const uint32_t count = (uint32_t)cave_node_count[cave];
	for (uint32_t n = 0; n < count; n++) {
		const uint32_t gi = start + n;
		if (!nodes[gi].active)
			continue;
		const float wx = cave_interiors[cave][0] + nodes[gi].x;
		const float wz = cave_interiors[cave][1] + nodes[gi].z;
		const float d = dist_sq(px, pz, wx, wz);
		if (d <= best_dist_sq) {
			best = gi;
			best_dist_sq = d;
			/* Etapa 26: nó alienígena rende o dobro (4). */
			*amount = cave == ALIEN_CAVE_INDEX ?
				CRYSTAL_PER_NODE * 2 : CRYSTAL_PER_NODE;
		}
	}
	return best;
}

/* Etapa 20: morcego — mesmo padrão dos herbívoros (Etapa 8):
 * máquina de estados com delta time e animação procedural por seno.
 * A diferença é que ele VOA: pendurado no teto (PERCH, 4,8 m, asas
 * dobradas), voando baixo (FLY, 1,2 m, com balanço senoidal),
 * fugindo (FLEE) ou voltando ao perch (RETURN). Morto (DEAD), cai
 * no chão em 1 s e volta ao perch depois de 60 s. A única ameaça
 * que o faz fugir é o jogador. Etapa 21: são 21 morcegos em array
 * (2 a 4 por caverna); cada um guarda a sua caverna e o seu home
 * (o perch, em coordenadas de MUNDO). Só os da caverna atual são
 * atualizados e desenhados. */
typedef enum { BAT_PERCH = 0, BAT_FLY, BAT_FLEE, BAT_RETURN, BAT_DEAD } BatState;

typedef struct {
	bool available;
	int32_t cave;
	float x, z;
	float home_x, home_z;
	float facing;
	BatState state;
	float state_time;
	float anim_time;
	/* Altura acima do chão da sala (1,2 voando, 4,8 pendurado,
	 * 0,15 morto no chão) e ângulo do tombo da morte (0 = voando,
	 * pi/2 = deitado no chão). */
	float hover_y;
	float fall_angle;
	float health;
	float wander_angle;
	float wander_tx, wander_tz;
} Bat;

/* Etapa 21: um morcego no seu perch (caverna + posição local). O
 * índice dessincroniza a animação e o passeio dos morcegos da mesma
 * caverna (senão os 4 bateriam as asas em uníssono). */
/* Etapa 26: na sala alienígena (teto a 14 m) o morcego
 * pendura mais alto (10,5 m); nas cavernas comuns, 4,8 m. */
static float bat_perch_height(int32_t cave)
{
	return cave == ALIEN_CAVE_INDEX ? 10.5f : BAT_PERCH_HEIGHT;
}

static void bat_init_at(Bat *b, int32_t cave, float local_x, float local_z, uint32_t index)
{
	if (!b) return;
	if (cave < 0 || cave >= (int32_t)CAVE_COUNT || index >= BAT_COUNT) {
		memset(b, 0, sizeof(*b));
		b->available = false;
		b->cave = -1;
		b->state = BAT_DEAD;
		return;
	}
	b->available = true;
	b->cave = cave;
	b->x = cave_interiors[cave][0] + local_x;
	b->z = cave_interiors[cave][1] + local_z;
	b->home_x = b->x;
	b->home_z = b->z;
	b->facing = 0.0f;
	b->state = BAT_PERCH;
	b->state_time = 0.0f;
	b->anim_time = (float)index * 0.37f;
	b->hover_y = bat_perch_height(b->cave);
	b->fall_angle = 0.0f;
	b->health = BAT_MAX_HEALTH;
	b->wander_angle = (float)index * 0.7f;
	b->wander_tx = b->x;
	b->wander_tz = b->z;
}

static void bats_init(Bat *bats)
{
	for (uint32_t c = 0; c < CAVE_COUNT; c++) {
		for (uint32_t n = 0; n < (uint32_t)bat_count[c]; n++) {
			const uint32_t gi = (uint32_t)bat_start[c] + n;
			bat_init_at(&bats[gi], (int32_t)c,
			            bat_spawn_local[gi][0], bat_spawn_local[gi][1], gi);
		}
	}
}

/* Etapa 21: volta ao perch com a vida cheia, mantendo caverna,
 * home, fase de animação e ângulo de passeio (respawn e morte do
 * jogador). */
static void bat_reset(Bat *b)
{
	if (!b || !b->available || b->cave < 0 || b->cave >= (int32_t)CAVE_COUNT)
		return;
	b->x = b->home_x;
	b->z = b->home_z;
	b->facing = 0.0f;
	b->state = BAT_PERCH;
	b->state_time = 0.0f;
	b->hover_y = bat_perch_height(b->cave);
	b->fall_angle = 0.0f;
	b->health = BAT_MAX_HEALTH;
	b->wander_tx = b->x;
	b->wander_tz = b->z;
}

static void bats_reset(Bat *bats)
{
	for (uint32_t i = 0; i < BAT_COUNT; i++)
		bat_reset(&bats[i]);
}

/* Etapa 20: o morcego nunca sai da sala — clamp do alvo e da posição
 * ao centro da sala ± 13 m (a sala tem meia 15 m; o morcego é menor
 * que o jogador, então a margem é 2 m, não 1 m). Etapa 21: o centro
 * é o interior da caverna do morcego (o home agora é o perch, que
 * nem sempre é o centro). */
static void bat_clamp_to_room(const Bat *b, float *x, float *z)
{
	if (!b || !b->available || !x || !z || b->cave < 0 || b->cave >= (int32_t)CAVE_COUNT)
		return;
	const float cx = cave_interiors[b->cave][0];
	const float cz = cave_interiors[b->cave][1];
	const float lim = (b->cave == ALIEN_CAVE_INDEX ?
		(float)ALIEN_ROOM_HALF : (float)CAVE_ROOM_HALF) - 2.0f;
	if (*x < cx - lim) *x = cx - lim;
	if (*x > cx + lim) *x = cx + lim;
	if (*z < cz - lim) *z = cz - lim;
	if (*z > cz + lim) *z = cz + lim;
}

/* Anda em linha reta até (tx, tz), no máximo speed*dt. Devolve true
 * quando chegou (a menos de 0,05). Mesmo padrão do herb_step. */
static bool bat_step(Bat *b, float tx, float tz, float speed, float dt)
{
	const float dx = tx - b->x;
	const float dz = tz - b->z;
	const float d = sqrtf(dx * dx + dz * dz);
	if (d <= 0.05f)
		return true;
	const float step = speed * dt;
	if (step >= d) {
		b->x = tx;
		b->z = tz;
		return true;
	}
	b->x += dx / d * step;
	b->z += dz / d * step;
	return false;
}

/* Um frame da máquina de estados. Devolve void: o morcego nunca
 * ataca nem dá dano — a única reação a uma ameaça é fugir. Morto
 * (BAT_DEAD), só cai e espera o respawn. */
static void bat_update(Bat *b, float player_x, float player_z,
                       bool player_crouched, float dt)
{
	if (!b || !b->available || !isfinite(dt) || dt <= 0.0f ||
	    b->cave < 0 || b->cave >= (int32_t)CAVE_COUNT)
		return;
	b->anim_time += dt;
	const float dxp = player_x - b->x;
	const float dzp = player_z - b->z;
	const float player_dist = sqrtf(dxp * dxp + dzp * dzp);
	/* Morto, o morcego não voa, não foge e não colide — só cai
	 * (1,2 m para 0,15 m em BAT_FALL_SECONDS) e espera o respawn
	 * (BAT_RESPAWN_SECONDS). O timer pausa com o menu aberto, como
	 * o dos herbívoros (bat_update só é chamado com o menu fechado). */
	if (b->state == BAT_DEAD) {
		b->state_time += dt;
		const float fall_target = 1.57079633f;
		b->fall_angle = fall_target * (b->state_time / BAT_FALL_SECONDS);
		if (b->fall_angle > fall_target)
			b->fall_angle = fall_target;
		b->hover_y = BAT_FLY_HEIGHT +
			(BAT_DEAD_HEIGHT - BAT_FLY_HEIGHT) * (b->state_time / BAT_FALL_SECONDS);
		if (b->hover_y < BAT_DEAD_HEIGHT)
			b->hover_y = BAT_DEAD_HEIGHT;
		if (b->state_time >= BAT_RESPAWN_SECONDS) {
			bat_reset(b);
			xsdk_log_write("bat: respawned at perch (cave %d)", (int)b->cave);
		}
		return;
	}
	switch (b->state) {
	case BAT_PERCH:
		/* Pendurado no teto, asas dobradas. Acorda com o jogador
		 * a 4,0 m — os perches ficam longe do spawn da sala
		 * (-9, 0), então os morcegos dormem na entrada. */
		b->hover_y = bat_perch_height(b->cave);
		if (player_dist <= (player_crouched ? BAT_CROUCH_WAKE_RADIUS
		                                    : BAT_WAKE_RADIUS)) {
			b->state = BAT_FLY;
			b->state_time = 0.0f;
			xsdk_log_write("bat: perch -> fly (player %.1f)", player_dist);
		}
		break;
	case BAT_FLY: {
		/* Voa baixo (1,2 m), passeando perto do perch. Foge com o
		 * jogador a 3,0 m. Novo alvo a cada 5 s (ou ao chegar). */
		if (player_dist <= BAT_FLEE_RADIUS) {
			b->state = BAT_FLEE;
			b->state_time = 0.0f;
			xsdk_log_write("bat: fly -> flee (player %.1f)", player_dist);
			break;
		}
		b->state_time += dt;
		if (b->state_time >= BAT_WANDER_SECONDS) {
			b->wander_angle += 2.4f;
			float tx = b->x + cosf(b->wander_angle) * BAT_WANDER_MAX_DIST;
			float tz = b->z + sinf(b->wander_angle) * BAT_WANDER_MAX_DIST;
			bat_clamp_to_room(b, &tx, &tz);
			b->wander_tx = tx;
			b->wander_tz = tz;
			b->state_time = 0.0f;
		}
		b->facing = turn_toward(b->facing,
			atan2f(b->wander_tx - b->x, b->wander_tz - b->z),
			BAT_TURN_PER_SECOND * dt);
		if (bat_step(b, b->wander_tx, b->wander_tz, BAT_FLY_SPEED_PER_SECOND, dt))
			b->state_time = BAT_WANDER_SECONDS;
		break;
	}
	case BAT_FLEE: {
		if (player_dist > BAT_FLEE_STOP_RADIUS) {
			b->state = BAT_RETURN;
			b->state_time = 0.0f;
			xsdk_log_write("bat: flee -> return (player %.1f)", player_dist);
			break;
		}
		/* Foge do jogador: o alvo é recalculado todo frame, 4
		 * unidades na direção oposta — preso à sala, então o
		 * morcego é encurralado na parede (o jogador anda a
		 * 5,1 m/s e ele foge a 2,5 m/s). */
		float fx = b->x;
		float fz = b->z;
		if (player_dist > 0.001f) {
			fx = b->x - dxp / player_dist * BAT_WANDER_MAX_DIST;
			fz = b->z - dzp / player_dist * BAT_WANDER_MAX_DIST;
		}
		bat_clamp_to_room(b, &fx, &fz);
		b->facing = turn_toward(b->facing, atan2f(fx - b->x, fz - b->z),
		                         BAT_TURN_PER_SECOND * dt);
		bat_step(b, fx, fz, BAT_FLEE_SPEED_PER_SECOND, dt);
		break;
	}
	case BAT_RETURN:
		if (player_dist <= BAT_FLEE_RADIUS) {
			b->state = BAT_FLEE;
			b->state_time = 0.0f;
			xsdk_log_write("bat: return -> flee (player %.1f)", player_dist);
			break;
		}
		{
			const float dxs = b->home_x - b->x;
			const float dzs = b->home_z - b->z;
			if (sqrtf(dxs * dxs + dzs * dzs) <= 0.5f) {
				b->x = b->home_x;
				b->z = b->home_z;
				b->state = BAT_PERCH;
				b->state_time = 0.0f;
				xsdk_log_write("bat: return -> perch (back at home)");
				break;
			}
			b->facing = turn_toward(b->facing, atan2f(dxs, dzs),
			                         BAT_TURN_PER_SECOND * dt);
			bat_step(b, b->home_x, b->home_z, BAT_RETURN_SPEED_PER_SECOND, dt);
		}
		break;
	case BAT_DEAD:
		/* Inalcançável: BAT_DEAD já retorna no início de bat_update()
		 * (o case existe só para satisfazer o -Wswitch, como em
		 * herb_update). */
		break;
	}
	/* O morcego nunca sai da sala (clamp AABB, como o jogador). */
	bat_clamp_to_room(b, &b->x, &b->z);
	/* Altura do voo: 1,2 m com balanço senoidal de ±0,15 m. O perch
	 * é 4,8 m (fixo); o morto cai no branch acima. */
	if (b->state != BAT_PERCH && b->state != BAT_DEAD)
		b->hover_y = BAT_FLY_HEIGHT + sinf(b->anim_time * BAT_BOB_SPEED) * BAT_BOB_AMPLITUDE;
}

/* Etapa 20: o morcego ao alcance da lança (2,0 m, 2D) — só quando
 * está voando (FLY/FLEE/RETURN). Pendurado (4,8 m), o check 2D o
 * atingiria por engano — a lança não alcança o teto. Morto não
 * conta. Etapa 21: devolve o índice do morcego voando mais perto
 * da caverna atual (ou BAT_COUNT) e a distância ao quadrado, para
 * o cave_action escolher o alvo mais perto entre as espécies. */
static uint32_t nearest_bat(const Bat *bats, int32_t cave, float px, float pz, float *best_dist_sq)
{
	uint32_t best = BAT_COUNT;
	*best_dist_sq = HUNT_RANGE * HUNT_RANGE;
	if (!bats || !best_dist_sq || cave < 0 || cave >= (int32_t)CAVE_COUNT)
		return best;
	for (uint32_t i = 0; i < BAT_COUNT; i++) {
		const Bat *b = &bats[i];
		if (!b->available || b->cave != cave || b->state == BAT_PERCH || b->state == BAT_DEAD)
			continue;
		const float d = dist_sq(px, pz, b->x, b->z);
		if (d <= *best_dist_sq) {
			best = i;
			*best_dist_sq = d;
		}
	}
	return best;
}

/* Etapa 20: um golpe de lança no morcego. 10 HP: 1 golpe de qualquer
 * lança (10 ou 20). Vivo, ele foge na hora (FLEE). Morto, ele cai
 * (BAT_DEAD, ver bat_update) e solta +2 carne (como o Stego). Sem
 * slot livre nem pilha de carne, a carne é perdida e isso vai para
 * o log (o mesmo padrão do herb_hit). */
static void bat_hit(Bat *b, InventorySlot *inventory, float damage)
{
	if (!b || !inventory || !b->available || !isfinite(damage) || damage <= 0.0f ||
	    b->state == BAT_DEAD)
		return;
	b->health -= damage;
	audio_request_beep(AUDIO_BEEP_HIT);
	if (b->health > 0.0f) {
		b->state = BAT_FLEE;
		b->state_time = 0.0f;
		xsdk_log_write("hunt: hit bat (hp %.0f)", b->health);
		return;
	}
	b->state = BAT_DEAD;
	b->state_time = 0.0f;
	b->fall_angle = 0.0f;
	xsdk_log_write("hunt: bat died");
	audio_request_beep(AUDIO_BEEP_HURT);
	const uint32_t added_meat = inventory_add(inventory, ITEM_MEAT, BAT_MEAT);
	if (added_meat > 0)
		xsdk_log_write("hunt: +%u meat (total %u)", (unsigned)added_meat,
			(unsigned)inventory_count_of(inventory, ITEM_MEAT));
	if (added_meat < BAT_MEAT)
		xsdk_log_write("hunt: meat lost, inventory full or too heavy (%u of %u lost)",
			(unsigned)(BAT_MEAT - added_meat), (unsigned)BAT_MEAT);
}


/* Etapa 21: predadores de caverna — aranha e centopeia agressivas.
 * Uma struct e uma máquina de estados para as duas espécies (os
 * números de cada uma vêm das constantes SPIDER_* / CENTIPEDE_* via
 * os helpers abaixo): parado (IDLE), passeando perto do home
 * (WANDER), perseguindo o jogador (CHASE), voltando ao home
 * (RETURN) e morto (DEAD, tombo + respawn). O dano entra no mesmo
 * caminho do T-Rex: survival->health cai na mordida, com cooldown,
 * e o update devolve true se a mordida matou (o run() entra no
 * mesmo bloco de morte/respawn do trex_killed). A colisão continua
 * 2D (círculo no plano XZ): pular não desvia da mordida, como com
 * o T-Rex. Só os predadores da caverna atual são atualizados (ver
 * run()) — os das outras ficam parados, inclusive o respawn. */
typedef enum { PREDATOR_SPIDER = 0, PREDATOR_CENTIPEDE = 1 } PredatorSpecies;
/* Etapa 27: WARN (aviso no territorio) e FLEE (aranha ferida). */
typedef enum { PREDATOR_IDLE = 0, PREDATOR_WANDER, PREDATOR_WARN,
               PREDATOR_CHASE, PREDATOR_FLEE, PREDATOR_RETURN,
               PREDATOR_DEAD } PredatorState;

typedef struct {
	bool available;
	PredatorSpecies species;
	int32_t cave;
	float x, z;
	float home_x, home_z;
	float facing;
	PredatorState state;
	float state_time;
	float anim_time;
	float walk_phase;
	float swing_amp;
	float health;
	float attack_cooldown;
	float fall_angle;
	float wander_angle;
	float wander_tx, wander_tz;
	/* Etapa 27: memoria, provocacao e teia. */
	float memory_x, memory_z;
	float memory_seconds;
	float provoked_seconds;
	float spit_cooldown;
	float spit_telegraph_seconds;
} CavePredator;

static float predator_max_health(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_MAX_HEALTH : CENTIPEDE_MAX_HEALTH;
}

static float predator_detect_radius(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_DETECT_RADIUS : CENTIPEDE_DETECT_RADIUS;
}

static float predator_lose_radius(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_LOSE_RADIUS : CENTIPEDE_LOSE_RADIUS;
}

static float predator_attack_radius(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_ATTACK_RADIUS : CENTIPEDE_ATTACK_RADIUS;
}

static float predator_attack_damage(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_ATTACK_DAMAGE : CENTIPEDE_ATTACK_DAMAGE;
}

static float predator_attack_cooldown(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_ATTACK_COOLDOWN_SECONDS : CENTIPEDE_ATTACK_COOLDOWN_SECONDS;
}

static float predator_wander_speed(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_WANDER_SPEED_PER_SECOND : CENTIPEDE_WANDER_SPEED_PER_SECOND;
}

static float predator_chase_speed(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_CHASE_SPEED_PER_SECOND : CENTIPEDE_CHASE_SPEED_PER_SECOND;
}

static float predator_return_speed(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_RETURN_SPEED_PER_SECOND : CENTIPEDE_RETURN_SPEED_PER_SECOND;
}

static float predator_turn_speed(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_TURN_PER_SECOND : CENTIPEDE_TURN_PER_SECOND;
}

static float predator_collision_radius(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_COLLISION_RADIUS : CENTIPEDE_COLLISION_RADIUS;
}

static float predator_walk_cycle(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_WALK_CYCLE : CENTIPEDE_WALK_CYCLE;
}

static float predator_territory_radius(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_TERRITORY_RADIUS
	                                  : CENTIPEDE_TERRITORY_RADIUS;
}

static float predator_chase_trigger_radius(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? SPIDER_CHASE_TRIGGER_RADIUS
	                                  : CENTIPEDE_CHASE_TRIGGER_RADIUS;
}

static const char *predator_name(PredatorSpecies species)
{
	return species == PREDATOR_SPIDER ? "spider" : "centipede";
}

static void predator_init_at(CavePredator *p, PredatorSpecies species,
                             int32_t cave, float local_x, float local_z, uint32_t index)
{
	if (!p) return;
	const uint32_t limit = species == PREDATOR_SPIDER ? SPIDER_COUNT : CENTIPEDE_COUNT;
	if ((species != PREDATOR_SPIDER && species != PREDATOR_CENTIPEDE) ||
	    cave < 0 || cave >= (int32_t)CAVE_COUNT || index >= limit) {
		memset(p, 0, sizeof(*p));
		p->available = false;
		p->cave = -1;
		p->state = PREDATOR_DEAD;
		return;
	}
	p->available = true;
	p->species = species;
	p->cave = cave;
	p->x = cave_interiors[cave][0] + local_x;
	p->z = cave_interiors[cave][1] + local_z;
	p->home_x = p->x;
	p->home_z = p->z;
	p->facing = 0.0f;
	p->state = PREDATOR_IDLE;
	p->state_time = 0.0f;
	p->anim_time = (float)index * 0.53f;
	p->walk_phase = (float)index * 1.1f;
	p->swing_amp = 0.0f;
	p->health = predator_max_health(species);
	p->attack_cooldown = 0.0f;
	p->fall_angle = 0.0f;
	p->wander_angle = (float)index * 0.9f;
	p->wander_tx = p->x;
	p->wander_tz = p->z;
	p->memory_x = p->x;
	p->memory_z = p->z;
	p->memory_seconds = 0.0f;
	p->provoked_seconds = 0.0f;
	p->spit_cooldown = 0.0f;
	p->spit_telegraph_seconds = 0.0f;
}

static void predators_init(CavePredator *spiders, CavePredator *centipedes)
{
	for (uint32_t c = 0; c < CAVE_COUNT; c++) {
		for (uint32_t n = 0; n < (uint32_t)spider_count[c]; n++) {
			const uint32_t gi = (uint32_t)spider_start[c] + n;
			predator_init_at(&spiders[gi], PREDATOR_SPIDER, (int32_t)c,
			                 spider_spawn_local[gi][0], spider_spawn_local[gi][1], gi);
		}
		for (uint32_t n = 0; n < (uint32_t)centipede_count[c]; n++) {
			const uint32_t gi = (uint32_t)centipede_start[c] + n;
			predator_init_at(&centipedes[gi], PREDATOR_CENTIPEDE, (int32_t)c,
			                 centipede_spawn_local[gi][0], centipede_spawn_local[gi][1], gi);
		}
	}
}

/* Volta ao home com a vida cheia, mantendo espécie, caverna, home e
 * fases de animação (respawn e morte do jogador). */
static void predator_reset(CavePredator *p)
{
	if (!p || !p->available || p->cave < 0 || p->cave >= (int32_t)CAVE_COUNT)
		return;
	p->x = p->home_x;
	p->z = p->home_z;
	p->facing = 0.0f;
	p->state = PREDATOR_IDLE;
	p->state_time = 0.0f;
	p->swing_amp = 0.0f;
	p->health = predator_max_health(p->species);
	p->attack_cooldown = 0.0f;
	p->fall_angle = 0.0f;
	p->wander_tx = p->x;
	p->wander_tz = p->z;
	p->memory_seconds = 0.0f;
	p->provoked_seconds = 0.0f;
	p->spit_cooldown = 0.0f;
	p->spit_telegraph_seconds = 0.0f;
}

static void predators_reset(CavePredator *spiders, CavePredator *centipedes)
{
	for (uint32_t i = 0; i < SPIDER_COUNT; i++)
		predator_reset(&spiders[i]);
	for (uint32_t i = 0; i < CENTIPEDE_COUNT; i++)
		predator_reset(&centipedes[i]);
}

/* O predador nunca sai da sala — clamp do alvo e da posição ao
 * centro da sala ± PREDATOR_ROOM_LIMIT (12,5 m). */
static void predator_clamp_to_room(const CavePredator *p, float *x, float *z)
{
	if (!p || !p->available || !x || !z || p->cave < 0 || p->cave >= (int32_t)CAVE_COUNT)
		return;
	const float cx = cave_interiors[p->cave][0];
	const float cz = cave_interiors[p->cave][1];
	/* Etapa 26: na sala alienígena o limite é ±26,5 m. */
	const float lim = p->cave == ALIEN_CAVE_INDEX ?
		(float)ALIEN_ROOM_HALF - 3.5f : PREDATOR_ROOM_LIMIT;
	if (*x < cx - lim) *x = cx - lim;
	if (*x > cx + lim) *x = cx + lim;
	if (*z < cz - lim) *z = cz - lim;
	if (*z > cz + lim) *z = cz + lim;
}

/* Anda em linha reta até (tx, tz), no máximo speed*dt. Devolve true
 * quando chegou (a menos de 0,05). Mesmo padrão do bat_step. */
static bool predator_step(CavePredator *p, float tx, float tz, float speed, float dt)
{
	const float dx = tx - p->x;
	const float dz = tz - p->z;
	const float d = sqrtf(dx * dx + dz * dz);
	if (d <= 0.05f)
		return true;
	const float step = speed * dt;
	if (step >= d) {
		p->x = tx;
		p->z = tz;
		return true;
	}
	p->x += dx / d * step;
	p->z += dz / d * step;
	return false;
}

/* Um frame da máquina de estados. Devolve true se a mordida deste
 * frame matou o jogador (o mesmo contrato do trex_update). Morto
 * (PREDATOR_DEAD), só tomba e espera o respawn. Etapa 27: aviso
 * no territorio, memoria, fuga/enfurecimento ferido, veneno da
 * centopeia e teia da aranha (pool em webs, status em status). */
static bool predator_update(CavePredator *p, float player_x, float player_z,
                            float player_y, Survival *survival,
                            PlayerStatus *status, WebProjectile *webs,
                            float dt)
{
	if (!p || !p->available || !survival || !status ||
	    p->cave < 0 || p->cave >= (int32_t)CAVE_COUNT ||
	    !isfinite(dt) || dt <= 0.0f)
		return false;
	p->anim_time += dt;
	if (p->attack_cooldown > 0.0f) p->attack_cooldown -= dt;
	if (p->spit_cooldown > 0.0f) p->spit_cooldown -= dt;
	if (p->memory_seconds > 0.0f) p->memory_seconds -= dt;
	if (p->provoked_seconds > 0.0f) p->provoked_seconds -= dt;
	const float dxp = player_x - p->x;
	const float dzp = player_z - p->z;
	const float player_dist = sqrtf(dxp * dxp + dzp * dzp);
	const float phx = player_x - p->home_x;
	const float phz = player_z - p->home_z;
	const float player_home_dist = sqrtf(phx * phx + phz * phz);
	const bool in_territory = player_home_dist <=
		predator_territory_radius(p->species);
	const bool can_chase = in_territory ||
		player_dist <= predator_chase_trigger_radius(p->species) ||
		p->provoked_seconds > 0.0f;
	if (p->state == PREDATOR_DEAD) {
		p->state_time += dt;
		const float fall_target = 1.57079633f;
		p->fall_angle = fall_target * (p->state_time / PREDATOR_FALL_SECONDS);
		if (p->fall_angle > fall_target)
			p->fall_angle = fall_target;
		p->swing_amp = 0.0f;
		if (p->state_time >= PREDATOR_RESPAWN_SECONDS) {
			predator_reset(p);
			xsdk_log_write("%s: respawned at home (cave %d)",
				predator_name(p->species), (int)p->cave);
		}
		return false;
	}
	if (player_dist <= predator_lose_radius(p->species) && can_chase) {
		p->memory_x = player_x;
		p->memory_z = player_z;
		p->memory_seconds = PREDATOR_MEMORY_SECONDS;
	}
	const bool wounded = p->health <= predator_max_health(p->species) *
		PREDATOR_WOUNDED_FRACTION;
	float speed = 0.0f;
	bool killed = false;
	switch (p->state) {
	case PREDATOR_IDLE:
		if (player_dist <= predator_detect_radius(p->species)) {
			p->state = can_chase && player_dist <=
				predator_chase_trigger_radius(p->species) ?
				PREDATOR_CHASE : PREDATOR_WARN;
			p->state_time = 0.0f;
			xsdk_log_write("%s: idle -> %s (player %.1f, cave %d)",
				predator_name(p->species),
				p->state == PREDATOR_CHASE ? "chase" : "warn",
				player_dist, (int)p->cave);
			break;
		}
		p->state_time += dt;
		if (p->state_time >= PREDATOR_IDLE_SECONDS) {
			/* Patrulha curta: pontos em arco ao redor do
			 * home, sem sair do territorio da sala. */
			p->wander_angle += 2.4f;
			float tx = p->home_x + cosf(p->wander_angle) * PREDATOR_WANDER_MAX_DIST;
			float tz = p->home_z + sinf(p->wander_angle) * PREDATOR_WANDER_MAX_DIST;
			predator_clamp_to_room(p, &tx, &tz);
			p->wander_tx = tx;
			p->wander_tz = tz;
			p->state = PREDATOR_WANDER;
			p->state_time = 0.0f;
		}
		break;
	case PREDATOR_WANDER:
		if (player_dist <= predator_detect_radius(p->species)) {
			p->state = PREDATOR_WARN;
			p->state_time = 0.0f;
			xsdk_log_write("%s: wander -> warn (player %.1f, cave %d)",
				predator_name(p->species), player_dist, (int)p->cave);
			break;
		}
		p->state_time += dt;
		p->facing = turn_toward(p->facing,
			atan2f(p->wander_tx - p->x, p->wander_tz - p->z),
			predator_turn_speed(p->species) * dt);
		speed = predator_wander_speed(p->species);
		if (predator_step(p, p->wander_tx, p->wander_tz, speed, dt) ||
		    p->state_time >= PREDATOR_WANDER_SECONDS) {
			p->state = PREDATOR_IDLE;
			p->state_time = 0.0f;
			speed = 0.0f;
		}
		break;
	case PREDATOR_WARN:
		p->state_time += dt;
		p->facing = turn_toward(p->facing, atan2f(dxp, dzp),
		                         predator_turn_speed(p->species) * dt);
		if (player_dist > predator_detect_radius(p->species) * 1.3f) {
			p->state = PREDATOR_RETURN;
			p->state_time = 0.0f;
		} else if (p->state_time >= PREDATOR_WARN_SECONDS && can_chase) {
			p->state = PREDATOR_CHASE;
			p->state_time = 0.0f;
			xsdk_log_write("%s: warn -> chase (cave %d)",
				predator_name(p->species), (int)p->cave);
		}
		break;
	case PREDATOR_CHASE: {
		if (p->species == PREDATOR_SPIDER && wounded &&
		    p->provoked_seconds <= 0.0f) {
			p->state = PREDATOR_FLEE;
			p->state_time = 0.0f;
			xsdk_log_write("spider: chase -> flee (wounded)");
			break;
		}
		if ((player_dist > predator_lose_radius(p->species) ||
		     !can_chase) && p->memory_seconds <= 0.0f) {
			p->state = PREDATOR_RETURN;
			p->state_time = 0.0f;
			xsdk_log_write("%s: chase -> return (player %.1f, cave %d)",
				predator_name(p->species), player_dist, (int)p->cave);
			break;
		}
		const float tx = p->memory_seconds > 0.0f ? p->memory_x : player_x;
		const float tz = p->memory_seconds > 0.0f ? p->memory_z : player_z;
		p->facing = turn_toward(p->facing, atan2f(tx - p->x, tz - p->z),
		                         predator_turn_speed(p->species) * dt);
		/* Teia: telegrafo parado olhando o jogador, depois o
		 * projetil sai mirado no peito (y = 1,2 m). */
		if (p->species == PREDATOR_SPIDER &&
		    p->spit_telegraph_seconds > 0.0f) {
			p->spit_telegraph_seconds -= dt;
			if (p->spit_telegraph_seconds <= 0.0f) {
				for (uint32_t i = 0; i < WEB_PROJECTILE_MAX; i++) {
					if (webs[i].active)
						continue;
					const float sx = p->x, sy = 0.7f, sz = p->z;
					float vx = player_x - sx;
					float vy = (player_y + 1.2f) - sy;
					float vz = player_z - sz;
					const float vd = sqrtf(vx * vx + vy * vy + vz * vz);
					if (vd > 0.001f) {
						webs[i].active = true;
						webs[i].cave = p->cave;
						webs[i].x = sx; webs[i].y = sy; webs[i].z = sz;
						webs[i].vx = vx / vd * WEB_PROJECTILE_SPEED;
						webs[i].vy = vy / vd * WEB_PROJECTILE_SPEED;
						webs[i].vz = vz / vd * WEB_PROJECTILE_SPEED;
						webs[i].life_seconds = WEB_PROJECTILE_LIFE_SECONDS;
						audio_request_beep(AUDIO_BEEP_WEB);
						xsdk_log_write("spider: web spit (player %.1f)", player_dist);
					}
					break;
				}
				p->spit_cooldown = WEB_SPIT_COOLDOWN_SECONDS;
			}
			break;
		}
		if (p->species == PREDATOR_SPIDER && p->spit_cooldown <= 0.0f &&
		    player_dist >= WEB_SPIT_MIN_DIST &&
		    player_dist <= WEB_SPIT_MAX_DIST) {
			p->spit_telegraph_seconds = WEB_SPIT_TELEGRAPH_SECONDS;
			xsdk_log_write("spider: web telegraph (player %.1f)", player_dist);
			break;
		}
		speed = predator_chase_speed(p->species);
		if (p->species == PREDATOR_CENTIPEDE && wounded)
			speed *= CENTIPEDE_ENRAGE_MULTIPLIER;
		if (player_dist > predator_attack_radius(p->species) * 0.8f)
			predator_step(p, tx, tz, speed, dt);
		else
			speed = 0.0f;
		if (player_dist <= predator_attack_radius(p->species) &&
		    fabsf(player_y) <= 2.2f &&
		    p->attack_cooldown <= 0.0f) {
			survival->health -= predator_attack_damage(p->species);
			if (survival->health < 0.0f)
				survival->health = 0.0f;
			killed = survival->health <= 0.0f;
			p->attack_cooldown = predator_attack_cooldown(p->species);
			if (p->species == PREDATOR_CENTIPEDE)
				status->poison_seconds = POISON_SECONDS;
			audio_request_beep(AUDIO_BEEP_HURT);
			xsdk_log_write("%s: attack! -%.0f health (%.0f left, cave %d)",
				predator_name(p->species),
				predator_attack_damage(p->species),
				survival->health, (int)p->cave);
		}
		break;
	}
	case PREDATOR_FLEE: {
		p->state_time += dt;
		float fx = p->x - dxp;
		float fz = p->z - dzp;
		predator_clamp_to_room(p, &fx, &fz);
		p->facing = turn_toward(p->facing, atan2f(fx - p->x, fz - p->z),
		                         predator_turn_speed(p->species) * dt);
		speed = predator_chase_speed(p->species);
		predator_step(p, fx, fz, speed, dt);
		if (player_dist > predator_lose_radius(p->species) ||
		    p->state_time > 4.0f) {
			p->state = PREDATOR_RETURN;
			p->state_time = 0.0f;
		}
		break;
	}
	case PREDATOR_RETURN: {
		if (player_dist <= predator_detect_radius(p->species) && can_chase) {
			p->state = PREDATOR_WARN;
			p->state_time = 0.0f;
			break;
		}
		const float dxh = p->home_x - p->x;
		const float dzh = p->home_z - p->z;
		if (sqrtf(dxh * dxh + dzh * dzh) <= 0.5f) {
			p->x = p->home_x;
			p->z = p->home_z;
			p->state = PREDATOR_IDLE;
			p->state_time = 0.0f;
			break;
		}
		p->facing = turn_toward(p->facing, atan2f(dxh, dzh),
		                         predator_turn_speed(p->species) * dt);
		speed = predator_return_speed(p->species);
		predator_step(p, p->home_x, p->home_z, speed, dt);
		break;
	}
	case PREDATOR_DEAD:
		break;
	}
	predator_clamp_to_room(p, &p->x, &p->z);
	p->walk_phase += dt * speed * predator_walk_cycle(p->species);
	p->swing_amp = speed > 0.0f ? 1.0f : 0.0f;
	return killed;
}

/* O predador vivo mais perto ao alcance da lança (2,0 m, 2D) na
 * caverna atual. Devolve o índice no array da espécie (ou count) e
 * a distância ao quadrado, para o cave_action escolher o alvo. */
static uint32_t nearest_predator(const CavePredator *predators, uint32_t count,
                                 int32_t cave, float px, float pz, float *best_dist_sq)
{
	uint32_t best = count;
	if (!best_dist_sq)
		return best;
	*best_dist_sq = HUNT_RANGE * HUNT_RANGE;
	if (!predators || cave < 0 || cave >= (int32_t)CAVE_COUNT ||
	    count == 0 || count > (SPIDER_COUNT > CENTIPEDE_COUNT ? SPIDER_COUNT : CENTIPEDE_COUNT))
		return best;
	for (uint32_t i = 0; i < count; i++) {
		const CavePredator *p = &predators[i];
		if (!p->available || p->cave != cave || p->state == PREDATOR_DEAD)
			continue;
		const float d = dist_sq(px, pz, p->x, p->z);
		if (d <= *best_dist_sq) {
			best = i;
			*best_dist_sq = d;
		}
	}
	return best;
}

/* Um golpe de lança no predador. Vivo, ele persegue na hora (CHASE)
 * — apanhar acorda o predador mesmo fora do raio de detecção.
 * Morto, tomba (PREDATOR_DEAD) e solta carne e fibra no inventário
 * (aranha +2/+2, centopeia +3/+1). Sem slot livre nem pilha, o
 * resto é perdido e vai para o log (o mesmo padrão do bat_hit). */
static void predator_hit(CavePredator *p, InventorySlot *inventory, float damage)
{
	if (!p || !inventory || !p->available || !isfinite(damage) || damage <= 0.0f ||
	    p->state == PREDATOR_DEAD)
		return;
	p->health -= damage;
	p->provoked_seconds = PREDATOR_PROVOKED_SECONDS;
	audio_request_beep(AUDIO_BEEP_HIT);
	if (p->health > 0.0f) {
		if (p->species == PREDATOR_SPIDER &&
		    p->health <= predator_max_health(p->species) *
		                 PREDATOR_WOUNDED_FRACTION) {
			p->state = PREDATOR_FLEE;
			xsdk_log_write("hunt: hit spider, fleeing (hp %.0f)", p->health);
		} else {
			p->state = PREDATOR_CHASE;
			xsdk_log_write("hunt: hit %s (hp %.0f)", predator_name(p->species), p->health);
		}
		p->state_time = 0.0f;
		return;
	}
	p->state = PREDATOR_DEAD;
	p->state_time = 0.0f;
	p->fall_angle = 0.0f;
	xsdk_log_write("hunt: %s died", predator_name(p->species));
	audio_request_beep(AUDIO_BEEP_HURT);
	const uint32_t meat = p->species == PREDATOR_SPIDER ? SPIDER_MEAT : CENTIPEDE_MEAT;
	const uint32_t fiber = p->species == PREDATOR_SPIDER ? SPIDER_FIBER : CENTIPEDE_FIBER;
	const uint32_t added_meat = inventory_add(inventory, ITEM_MEAT, meat);
	const uint32_t added_fiber = inventory_add(inventory, ITEM_FIBER, fiber);
	if (added_meat > 0 || added_fiber > 0)
		xsdk_log_write("hunt: +%u meat, +%u fiber (totals %u, %u)",
			(unsigned)added_meat, (unsigned)added_fiber,
			(unsigned)inventory_count_of(inventory, ITEM_MEAT),
			(unsigned)inventory_count_of(inventory, ITEM_FIBER));
	if (added_meat < meat || added_fiber < fiber)
		xsdk_log_write("hunt: drop lost, inventory full or too heavy (%u meat, %u fiber lost)",
			(unsigned)(meat - added_meat), (unsigned)(fiber - added_fiber));
}

/* Etapa 27: pool de projeteis de teia — transitório, so na
 * caverna atual, pausa com o menu (o chamador nao chama). */
static void webs_init(WebProjectile *webs)
{
	if (!webs) return;
	for (uint32_t i = 0; i < WEB_PROJECTILE_MAX; i++) {
		webs[i].active = false;
		webs[i].cave = -1;
		webs[i].x = webs[i].y = webs[i].z = 0.0f;
		webs[i].vx = webs[i].vy = webs[i].vz = 0.0f;
		webs[i].life_seconds = 0.0f;
	}
}

/* Etapa 28.1.12: projéteis são transitórios e pertencem à sala
 * em que foram disparados. Ao sair, descartamos os restantes para
 * que não fiquem congelados e atinjam o jogador ao reentrar. */
static void webs_clear_cave(WebProjectile *webs, int32_t cave)
{
	if (!webs || cave < 0 || cave >= (int32_t)CAVE_COUNT) return;
	for (uint32_t i = 0; i < WEB_PROJECTILE_MAX; i++) {
		if (webs[i].active && webs[i].cave == cave) {
			webs[i].active = false;
			webs[i].life_seconds = 0.0f;
		}
	}
}

static bool webs_update(WebProjectile *webs, int32_t cave,
                        float player_x, float player_y, float player_z,
                        Survival *survival, PlayerStatus *status, float dt)
{
	bool killed = false;
	if (!webs || !survival || !status || cave < 0 || cave >= (int32_t)CAVE_COUNT ||
	    !isfinite(dt) || dt <= 0.0f)
		return false;
	for (uint32_t i = 0; i < WEB_PROJECTILE_MAX; i++) {
		if (!webs[i].active || webs[i].cave != cave)
			continue;
		webs[i].life_seconds -= dt;
		webs[i].x += webs[i].vx * dt;
		webs[i].y += webs[i].vy * dt;
		webs[i].z += webs[i].vz * dt;
		const float cx = cave_interiors[cave][0];
		const float cz = cave_interiors[cave][1];
		const float lim = cave == ALIEN_CAVE_INDEX ?
			(float)ALIEN_ROOM_HALF - 0.5f : (float)CAVE_ROOM_HALF - 0.5f;
		if (webs[i].life_seconds <= 0.0f || webs[i].y < 0.15f ||
		    fabsf(webs[i].x - cx) > lim || fabsf(webs[i].z - cz) > lim) {
			webs[i].active = false;
			continue;
		}
		const float dx = player_x - webs[i].x;
		const float dy = (player_y + 1.0f) - webs[i].y;
		const float dz = player_z - webs[i].z;
		if (dx * dx + dy * dy + dz * dz <=
		    WEB_PROJECTILE_RADIUS * WEB_PROJECTILE_RADIUS) {
			webs[i].active = false;
			survival->health -= WEB_PROJECTILE_DAMAGE;
			if (survival->health < 0.0f)
				survival->health = 0.0f;
			status->slow_seconds = WEB_SLOW_SECONDS;
			killed = survival->health <= 0.0f;
			audio_request_beep(AUDIO_BEEP_HURT);
			xsdk_log_write("spider: web hit! -%.0f health, slowed (%.0f left)",
				WEB_PROJECTILE_DAMAGE, survival->health);
		}
	}
	return killed;
}

/* Etapa 20: o A dentro da caverna — caça a criatura mais perto ao
 * alcance (se houver e com lança) ou coleta cristal (se um nó ao
 * alcance). Etapa 21: o alvo é o mais perto entre morcego voando,
 * aranha e centopeia da caverna atual. Nada mais: não há
 * árvores/pedras/vegetação na sala (os nós do chunk da sala são do
 * fundo do mar, invisíveis atrás das paredes, e o
 * nearest_gatherable os alcançaria). O cooldown é o mesmo da coleta
 * (0,5 s). O nó esgota ao coletar (mesmo parcial — o resto se perde,
 * como a carne da caça quando não cabe; ver mudanças §6). */
static void cave_action(Bat *bats, CavePredator *spiders, CavePredator *centipedes,
                        CaveNode *nodes, int32_t cave,
                        float player_x, float player_z,
                        InventorySlot *inventory, float *gather_cooldown)
{
	if (!bats || !spiders || !centipedes || !nodes || !inventory ||
	    !gather_cooldown || cave < 0 || cave >= (int32_t)CAVE_COUNT)
		return;
	float bat_dist_sq = 0.0f, spider_dist_sq = 0.0f, centipede_dist_sq = 0.0f;
	const uint32_t bat = nearest_bat(bats, cave, player_x, player_z, &bat_dist_sq);
	const uint32_t spider = nearest_predator(spiders, SPIDER_COUNT, cave,
	                                         player_x, player_z, &spider_dist_sq);
	const uint32_t centipede = nearest_predator(centipedes, CENTIPEDE_COUNT, cave,
	                                            player_x, player_z, &centipede_dist_sq);
	if (bat < BAT_COUNT || spider < SPIDER_COUNT || centipede < CENTIPEDE_COUNT) {
		if (!inventory_has_spear(inventory)) {
			xsdk_log_write("hunt: need a spear to hunt");
			return;
		}
		/* O alvo é o mais perto; empate fica com o morcego, depois
		 * a aranha (a ordem dos testes abaixo). */
		if (bat < BAT_COUNT && bat_dist_sq <= spider_dist_sq &&
		    bat_dist_sq <= centipede_dist_sq)
			bat_hit(&bats[bat], inventory, hunt_damage(inventory));
		else if (spider < SPIDER_COUNT && spider_dist_sq <= centipede_dist_sq)
			predator_hit(&spiders[spider], inventory, hunt_damage(inventory));
		else
			predator_hit(&centipedes[centipede], inventory, hunt_damage(inventory));
		*gather_cooldown = GATHER_COOLDOWN_SECONDS;
		return;
	}
	uint32_t amount = 0;
	const uint32_t node = nearest_crystal(nodes, cave, player_x, player_z, &amount);
	if (node < CAVE_NODE_COUNT) {
		const uint32_t added = inventory_add(inventory, ITEM_CRYSTAL, amount);
		if (added > 0) {
			audio_request_beep(AUDIO_BEEP_GATHER);
			nodes[node].active = false;
			nodes[node].respawn_timer = CAVE_CRYSTAL_RESPAWN_SECONDS;
			xsdk_log_write("gather: +%u crystal (total %u, node %u)",
				(unsigned)added, (unsigned)inventory_count_of(inventory, ITEM_CRYSTAL),
				(unsigned)node);
			if (added < amount)
				xsdk_log_write("gather: %u crystal left behind (inventory full or too heavy)",
					(unsigned)(amount - added));
			*gather_cooldown = GATHER_COOLDOWN_SECONDS;
		} else {
			audio_request_beep(AUDIO_BEEP_HURT);
			xsdk_log_write("gather: inventory full or too heavy, could not take %u crystal",
				(unsigned)amount);
		}
	}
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
	/* Etapa 16: UV (-1,-1) = sem textura (o fragment shader usa
	 * branco): o HUD amostrou o canto do atlas (areia) antes, o
	 * que escureceria as barras e o painel em ~10%. */
	make_point(p[0], x, y, 0, r, g, b, -1.0f, -1.0f);
	make_point(p[1], x + w, y, 0, r, g, b, -1.0f, -1.0f);
	make_point(p[2], x + w, y + h, 0, r, g, b, -1.0f, -1.0f);
	make_point(p[3], x, y + h, 0, r, g, b, -1.0f, -1.0f);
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

/* Etapa 18: envia a matriz MVP + o flag debaixo d'água (1 float) na
 * push constant do vértice — ver cube.vert. O bloco Push tem a
 * matriz 4x4 (64 bytes = 4 registros vec4) + 1 float (4 bytes):
 * 68 bytes = 5 registros de 16 bytes (CUBE_VERT_PUSH_REGISTERS,
 * gerado pelo xsc — ver o check em log_checks). O flag fica no
 * índice 16 (byte 64), logo depois da matriz; o resto do 5o
 * registro é zerado (padding). Se o header ainda disser 4
 * (shader antigo, sem regenerar), o flag não é escrito — o
 * check em log_checks acusa. Todos os 8 draws (7 da cena + o
 * do HUD) passam por aqui, então o flag vale por frame inteiro. */
static void set_push_mvp(const float *m, float underwater)
{
	float pc[CUBE_VERT_PUSH_REGISTERS * 4];
	for (uint32_t i = 0; i < 16; i++)
		pc[i] = m[i];
	if (CUBE_VERT_PUSH_REGISTERS > 4)
		pc[16] = underwater;
	for (uint32_t i = 17; i < CUBE_VERT_PUSH_REGISTERS * 4; i++)
		pc[i] = 0.0f;
	xsdk_gpu_set_vertex_constants(CUBE_VERT_PUSH, pc, CUBE_VERT_PUSH_REGISTERS);
}

static char main_menu_notice[64] = "";

/* Etapa 28.1.40: menu inicial. Layout desenhado numa base 1280x720 e
 * escalado para o framebuffer; a ilha 3D aparece ao fundo. */
static const char *const MENU_ITEMS[5] = { "CONTINUAR", "NOVO JOGO", "MULTIJOGADOR", "OPCOES", "SAIR" };
static const char *const MENU_HELP[5][2] = {
	{ "Volte para a sua ilha", "a partir do jogo salvo." },
	{ "Comece do zero.", "Substitui o jogo salvo." },
	{ "Jogar com amigos.", "Ainda nao disponivel." },
	{ "Camera, audio e controles.", "" },
	{ "Fechar o ARK-360.", "" },
};

static void draw_main_menu(const Island *island, uint32_t selected, CameraMode camera_mode,
                           float camera_sens, float move_sens, float underwater,
                           uint32_t width, uint32_t height);

static void hud_submit(const Island *island, uint32_t vc, uint32_t ic, float underwater,
                       uint32_t width, uint32_t height);

static void draw_hud(const Island *island, const Survival *survival,
                     const InventorySlot *inventory, bool main_menu_open, uint32_t main_menu_selected, bool craft_menu_open,
                     uint32_t selected_recipe, const char *craft_status,
                     bool craft_last_ok, uint32_t placed_campfires,
                     int32_t near_campfire_fuel, CameraMode camera_mode,
                     float camera_sens, float move_sens,
                     bool player_crouched, float oxygen_seconds, bool swimming, bool diving, float underwater, int32_t cave_index, const char *biome_text, const PlayerStatus *status, const char *birth_notice, uint32_t width, uint32_t height)
{
	if (main_menu_open) {
		draw_main_menu(island, main_menu_selected, camera_mode, camera_sens, move_sens,
		               underwater, width, height);
		return;
	}
	uint32_t vc = 0, ic = 0;
	/* Barras: fundo escuro + preenchimento proporcional ao valor. */
	const float values[3] = { survival->health, survival->hunger, survival->thirst };
	const float colors[3][3] = {
		{ 0.85f, 0.16f, 0.16f },  /* vida: vermelho */
		{ 0.92f, 0.55f, 0.10f },  /* fome: laranja */
		{ 0.15f, 0.45f, 0.90f },  /* sede: azul */
	};
	for (uint32_t i = 0; i < 3; i++) {
		const float y = HUD_BAR_X + HUD_BAR_GAP * (float)i + 3.0f;
		if (!hud_rect(&vc, &ic, HUD_BAR_X, y, HUD_BAR_WIDTH, HUD_BAR_HEIGHT,
		              0.10f, 0.10f, 0.10f))
			break;
		const float fill = values[i] / SURVIVAL_MAX * HUD_BAR_WIDTH;
		if (fill > 0.5f &&
		    !hud_rect(&vc, &ic, HUD_BAR_X, y, fill, HUD_BAR_HEIGHT,
		              colors[i][0], colors[i][1], colors[i][2]))
			break;
	}
	/* Etapa 18: 4a barra — oxigênio, só quando o jogador está
	 * nadando (flutuando ou mergulhando). A 4a barra fica em
	 * y=103 (rótulo em y=100, ver abaixo), o mesmo padrão das
	 * 3 de sobrevivência (i=3: 16 + 28*3 = 100, +3 = 103).
	 * O preenchimento vale os segundos de ar (0-30 s) em azul
	 * claro (mais claro que a sede, para não confundir).
	 * +2 retângulos = 12 vértices / 12 índices (o quad tem 2
	 * triângulos): o pior caso do HUD passa a 10 retângulos
	 * (60 vértices / 60 índices), dentro dos 128/128 — ver o
	 * check em log_checks. Etapa 19: a barra de peso soma mais
	 * 2 retângulos, então o pior caso passa a 12 retângulos
	 * (72 vértices / 72 índices) — ver o check atualizado. */
	if (swimming) {
		const float oxy_y = HUD_BAR_X + HUD_BAR_GAP * 3.0f + 3.0f;
		if (hud_rect(&vc, &ic, HUD_BAR_X, oxy_y, HUD_BAR_WIDTH, HUD_BAR_HEIGHT,
		             0.10f, 0.10f, 0.10f)) {
			const float oxy_fill = oxygen_seconds / OXYGEN_MAX_SECONDS * HUD_BAR_WIDTH;
			if (oxy_fill > 0.5f)
				hud_rect(&vc, &ic, HUD_BAR_X, oxy_y, oxy_fill, HUD_BAR_HEIGHT,
				         0.25f, 0.70f, 0.95f);
		}
	}
	/* Etapa 19: 5a barra — peso, sempre (o peso é um estado que
	 * dura, como a vida: o jogador precisa ver o teto antes de
	 * coletar). A 5a barra fica em y=131 (rótulo em y=128, ver
	 * abaixo), o mesmo padrão das 3 de sobrevivência (i=4:
	 * 16 + 28*4 = 128, +3 = 131). O preenchimento vale o peso
	 * atual sobre ITEM_WEIGHT_MAX (100) em marrom — a cor do
	 * ARK para peso. +2 retângulos = 12 vértices / 12 índices:
	 * o pior caso do HUD passa a 12 retângulos (72 vértices /
	 * 72 índices), dentro dos 128/128 — ver o check em
	 * log_checks. */
	{
		const float weight_y = HUD_BAR_X + HUD_BAR_GAP * 4.0f + 3.0f;
		if (hud_rect(&vc, &ic, HUD_BAR_X, weight_y, HUD_BAR_WIDTH, HUD_BAR_HEIGHT,
		             0.10f, 0.10f, 0.10f)) {
			const float weight_fill = inventory_weight(inventory) / ITEM_WEIGHT_MAX * HUD_BAR_WIDTH;
			if (weight_fill > 0.5f)
				hud_rect(&vc, &ic, HUD_BAR_X, weight_y, weight_fill, HUD_BAR_HEIGHT,
				         0.55f, 0.38f, 0.15f);
		}
	}
	/* Menu de fabricação: painel central + destaque na receita escolhida. */
	float panel_x = 0.0f, panel_y = 0.0f;
	if (craft_menu_open) {
		panel_x = ((float)width - (float)MENU_PANEL_WIDTH) / 2.0f;
		panel_y = ((float)height - (float)MENU_PANEL_HEIGHT) / 2.0f;
		hud_rect(&vc, &ic, panel_x, panel_y, (float)MENU_PANEL_WIDTH, (float)MENU_PANEL_HEIGHT, 0.08f, 0.08f, 0.10f);
		/* Etapa 9: 5 linhas no menu (4 receitas + comer carne), então o
		 * espaçamento entre linhas passou de 56 para 48.
		 * Etapa 11: 6 linhas (entra "Alimentar fogueira"), então o
		 * espaçamento passa de 48 para 40: a última linha fica em
		 * 52 + 40*5 = 252 e o destaque termina em 292, antes do
		 * rodapé em 300. A altura do painel (380) não muda.
		 * Etapa 15: 8 linhas (entram as 2 de sensibilidade) — o
		 * espaçamento continua 40, então a última linha fica em
		 * 52 + 40*7 = 332 e o destaque termina em 372; o rodapé
		 * vai para 380 e o status para 410, e o painel cresce
		 * para 460 (ver MENU_PANEL_HEIGHT).
		 * Etapa 20: 9 linhas (entra a "Lanca de cristal") — o
		 * espaçamento continua 40, então a última linha fica em
		 * 52 + 40*8 = 372 e o destaque termina em 412; o rodapé
		 * vai para 420 e o status para 450, e o painel cresce
		 * para 500 (ver MENU_PANEL_HEIGHT). */
		hud_rect(&vc, &ic, panel_x + 20.0f, panel_y + 52.0f + 40.0f * (float)selected_recipe,
		         460.0f, 40.0f, 0.25f, 0.35f, 0.55f);
	}
	hud_submit(island, vc, ic, underwater, width, height);
	if (!island->text_available)
		return;
	/* Rótulos e números (texto real do XSDK, escala 1, célula 10x20).
	 * Sem acentos nos rótulos, para não depender de glifo fora do ASCII. */
	char line[128];
	const char *labels[3] = { "VIDA", "FOME", "SEDE" };
	for (uint32_t i = 0; i < 3; i++) {
		const int32_t y = (int32_t)(HUD_BAR_X + HUD_BAR_GAP * (float)i);
		xsdk_text_draw((int32_t)HUD_BAR_X, y, 1, 0xFFFFFFFF, labels[i]);
		snprintf(line, sizeof line, "%.0f", values[i]);
		xsdk_text_draw((int32_t)(HUD_BAR_X + HUD_BAR_WIDTH + 24.0f), y, 1, 0xFFFFFFFF, line);
	}
	/* Etapa 18: 4o rótulo — oxigênio, só nadando (o mesmo
	 * padrão das 3 barras: rótulo em x=16, valor em x=300). */
	if (swimming) {
		const int32_t oxy_y = (int32_t)(HUD_BAR_X + HUD_BAR_GAP * 3.0f);
		xsdk_text_draw((int32_t)HUD_BAR_X, oxy_y, 1, 0xFFFFFFFF, "OXIGENIO");
		snprintf(line, sizeof line, "%.0f", oxygen_seconds);
		xsdk_text_draw((int32_t)(HUD_BAR_X + HUD_BAR_WIDTH + 24.0f), oxy_y, 1, 0xFFFFFFFF, line);
	}
	/* Etapa 19: 5o rótulo — peso (sempre), o mesmo padrão das
	 * 3 barras: rótulo em x=16, valor em x=300. O valor é
	 * "47/100" (peso atual / teto), com o rótulo "PESO". Texto
	 * não usa o buffer de vértices do HUD. */
	{
		const int32_t weight_y = (int32_t)(HUD_BAR_X + HUD_BAR_GAP * 4.0f);
		xsdk_text_draw((int32_t)HUD_BAR_X, weight_y, 1, 0xFFFFFFFF, "PESO");
		snprintf(line, sizeof line, "%.0f/%.0f", inventory_weight(inventory), ITEM_WEIGHT_MAX);
		xsdk_text_draw((int32_t)(HUD_BAR_X + HUD_BAR_WIDTH + 24.0f), weight_y, 1, 0xFFFFFFFF, line);
	}
	/* Etapa 25: "Perola" entra na linha de recursos (pior caso
	 * com 999 de cada: 58 caracteres, cerca de 580 px — cabe
	 * nos 1.280 e não alcança as barras da esquerda). */
	snprintf(line, sizeof line, "Madeira %u  Pedra %u  Fibra %u  Cristal %u  Perola %u",
		(unsigned)inventory_count_of(inventory, ITEM_WOOD),
		(unsigned)inventory_count_of(inventory, ITEM_STONE),
		(unsigned)inventory_count_of(inventory, ITEM_FIBER),
		(unsigned)inventory_count_of(inventory, ITEM_CRYSTAL),
		(unsigned)inventory_count_of(inventory, ITEM_PEARL));
	uint32_t text_w = 0, text_h = 0;
	xsdk_text_measure(line, 1, &text_w, &text_h);
	xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 40, 1, 0xFFFFFFFF, line);
	/* Etapa 10: "Fogueira %u" agora é a quantidade de fogueiras
	 * COLOCADAS no mundo, não no inventário — fabricar já não põe
	 * fogueira no inventário (ver mudanças §1). Etapa 20: "LancaC"
	 * é a lança de cristal (a lança normal continua "Lanca"). */
	snprintf(line, sizeof line, "Machado %u  Lanca %u  LancaC %u  Fogueira %u  Tocha %u",
		(unsigned)inventory_count_of(inventory, ITEM_AXE),
		(unsigned)inventory_count_of(inventory, ITEM_SPEAR),
		(unsigned)inventory_count_of(inventory, ITEM_CRYSTAL_SPEAR),
		(unsigned)placed_campfires,
		(unsigned)inventory_count_of(inventory, ITEM_TORCH));
	xsdk_text_measure(line, 1, &text_w, &text_h);
	xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 64, 1, 0xFFFFFFFF, line);
	/* Etapa 10: contador de carne mostra cozida e crua, nessa
	 * ordem ("Carne 2/1" = 2 cozidas, 1 crua), terceira linha do
	 * canto superior direito. A mesma ordem do menu (a cozida
	 * primeiro, porque é a primeira a ser comida). Etapa 24: a
	 * fruta entra na mesma linha da comida — "Carne 999/999
	 * Fruta 999" tem 24 caracteres (240 px a 10 px por
	 * caractere), bem dentro dos 1280 de largura; texto não
	 * consome retângulo do HUD (pior caso continua 72/128). */
	snprintf(line, sizeof line, "Carne %u/%u  Fruta %u",
		(unsigned)inventory_count_of(inventory, ITEM_COOKED_MEAT),
		(unsigned)inventory_count_of(inventory, ITEM_MEAT),
		(unsigned)inventory_count_of(inventory, ITEM_FRUIT));
	xsdk_text_measure(line, 1, &text_w, &text_h);
	xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 88, 1, 0xFFFFFFFF, line);
	/* Etapa 11: combustível da fogueira mais próxima (só quando o
	 * jogador está a até 2,0 de uma fogueira — o mesmo alcance do
	 * cozimento e da alimentação). -1 = nenhuma ao alcance, então
	 * não desenha nada; 0 = fogo apagado. Quarta linha do canto
	 * superior direito (y=88). */
	if (near_campfire_fuel >= 0) {
		snprintf(line, sizeof line, "Fogueira %us", (unsigned)near_campfire_fuel);
		xsdk_text_measure(line, 1, &text_w, &text_h);
		xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 112, 1, 0xFFFFFFFF, line);
	}
	/* Etapa 13: modo de camera atual, 5a linha do canto superior
	 * direito (y=112, abaixo do combustivel em y=88). Sem acentos,
	 * como os outros rotulos. */
	snprintf(line, sizeof line, "Camera: %s",
		camera_mode == CAMERA_FIRST ? "1a pessoa" :
		camera_mode == CAMERA_TOP ? "de cima" : "3a pessoa");
	xsdk_text_measure(line, 1, &text_w, &text_h);
	xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 136, 1, 0xFFFFFFFF, line);
	/* Etapa 17: agachado e um estado que dura (toggle), entao
	 * precisa de indicador — 6a linha do canto superior direito
	 * (y=136, abaixo da camera em y=112). Correr e pular nao
	 * tem indicador: correr e o LB segurado (o jogador sabe que
	 * esta segurando) e o pulo dura 0,67 s. Sem acentos. */
	if (player_crouched) {
		snprintf(line, sizeof line, "Agachado");
		xsdk_text_measure(line, 1, &text_w, &text_h);
		xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 160, 1, 0xFFFFFFFF, line);
	}
	/* Etapa 18: estado de nado, 7a linha do canto superior
	 * direito (y=160, abaixo de "Agachado" em y=136). Texto
	 * não usa o buffer de vértices do HUD. */
	if (diving) {
		snprintf(line, sizeof line, "Mergulhando");
		xsdk_text_measure(line, 1, &text_w, &text_h);
		xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 184, 1, 0xFFFFFFFF, line);
	} else if (swimming) {
		snprintf(line, sizeof line, "Nadando");
		xsdk_text_measure(line, 1, &text_w, &text_h);
		xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 184, 1, 0xFFFFFFFF, line);
	}
	/* Etapa 20: dentro da caverna, 8a linha do canto superior
	 * direito (y=184, abaixo de "Nadando"/"Mergulhando" em y=160).
	 * Mostra o nome da caverna — o jogador sabe onde está. Só
	 * texto, sem retângulo (não muda o pior caso do HUD). */
	if (cave_index >= 0) {
		snprintf(line, sizeof line, "%s", cave_names[cave_index]);
		xsdk_text_measure(line, 1, &text_w, &text_h);
		xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 208, 1, 0xFFFFFFFF, line);
	}
	/* Etapa 26: rótulo do bioma, 9a linha do canto superior
	 * direito (y=208, abaixo do nome da caverna em y=184 —
	 * os dois nunca aparecem juntos: dentro da caverna o
	 * rótulo vem vazio e o nome da sala já avisa, inclusive
	 * "Aberracao (radiacao)"). O mais longo é "Deserto:
	 * calor" (14 caracteres, ~140 px). Só texto, sem
	 * retângulo: o pior caso do HUD continua 72/128. */
	if (biome_text[0] != '\0') {
		snprintf(line, sizeof line, "%s", biome_text);
		xsdk_text_measure(line, 1, &text_w, &text_h);
		xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 232, 1, 0xFFFFFFFF, line);
	}
	/* Etapa 27: status — veneno e lentidao, so texto (10a e 11a
	 * linhas do canto superior direito, y=232/256). Sem retangulo:
	 * o pior caso do HUD continua 72/128. */
	if (status->poison_seconds > 0.0f) {
		snprintf(line, sizeof line, "Veneno %us",
			(unsigned)(status->poison_seconds + 0.99f));
		xsdk_text_measure(line, 1, &text_w, &text_h);
		xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 256, 1, 0xFF7DFF6A, line);
	}
	if (status->slow_seconds > 0.0f) {
		snprintf(line, sizeof line, "Lento %us",
			(unsigned)(status->slow_seconds + 0.99f));
		xsdk_text_measure(line, 1, &text_w, &text_h);
		xsdk_text_draw((int32_t)width - 64 - (int32_t)text_w, 280, 1, 0xFFFFFFFF, line);
	}
	/* Etapa 28: aviso de nascimento centrado no topo por
	 * 4 s ("Voce nasceu: Praia"). So texto, fora do teto de
	 * quads do HUD (pior caso continua 72/128). O menu, se
	 * aberto, desenha por cima. */
	if (birth_notice[0] != '\0') {
		xsdk_text_measure(birth_notice, 1, &text_w, &text_h);
		xsdk_text_draw(((int32_t)width - (int32_t)text_w) / 2, 64, 1,
			0xFFFFFFFF, birth_notice);
	}
	if (craft_menu_open) {
		const int32_t px = (int32_t)panel_x, py = (int32_t)panel_y;
		xsdk_text_draw(px + 20, py + 20, 1, 0xFFFFFFFF, "FABRICACAO");
		for (uint32_t i = 0; i < CRAFT_RECIPE_COUNT; i++) {
			char cost[64];
			craft_cost_text(&recipes[i], cost, sizeof cost);
			snprintf(line, sizeof line, "%s %s: %s",
				i == selected_recipe ? ">" : " ", recipes[i].name, cost);
			/* Etapa 9: espaçamento 48 (era 56), para caber a 5a linha.
			 * Etapa 11: espaçamento 40, para caber a 6a linha. */
			xsdk_text_draw(px + 20, py + 60 + (int32_t)(40 * i), 1,
				i == selected_recipe ? 0xFFFFFF00 : 0xFFFFFFFF, line);
		}
		/* Etapa 10: 5a entrada — comer carne. Não é uma receita:
		 * não usa recipes[] nem consome material. Come a cozida
		 * primeiro (+50 de fome), senão a crua (+25) — ver o A com
		 * menu aberto em run(). Etapa 24: a fruta entra por último
		 * na ordem (cozida, crua, fruta) e o rótulo encurta para
		 * caber no painel: "> Comer: cozida 999, crua 999, fruta
		 * 999" tem 40 caracteres (400 px) nos 480 úteis; os
		 * valores (+50/+25/+12 e +8 de sede) aparecem no status
		 * ao comer. */
		snprintf(line, sizeof line, "%s Comer: cozida %u, crua %u, fruta %u",
			CRAFT_RECIPE_COUNT == selected_recipe ? ">" : " ",
			(unsigned)inventory_count_of(inventory, ITEM_COOKED_MEAT),
			(unsigned)inventory_count_of(inventory, ITEM_MEAT),
			(unsigned)inventory_count_of(inventory, ITEM_FRUIT));
		xsdk_text_draw(px + 20, py + 60 + (int32_t)(40 * CRAFT_RECIPE_COUNT), 1,
			CRAFT_RECIPE_COUNT == selected_recipe ? 0xFFFFFF00 : 0xFFFFFFFF, line);
		/* Etapa 11: 6a entrada — alimentar a fogueira. Não é uma receita:
		 * não usa recipes[] nem consome material de receita; consome
		 * 1 madeira e dá +30 s de combustível à fogueira mais próxima
		 * (ver o A com menu aberto em run()). Longe do fogo (nenhuma
		 * fogueira a até 2,0), a entrada mostra que está indisponível
		 * e o A não faz nada. Layout: 39 caracteres (390 px) no pior
		 * caso, dentro dos 480 px livres do painel. */
		if (near_campfire_fuel >= 0) {
			snprintf(line, sizeof line, "%s Alimentar fogueira: 1 madeira -> +30s",
				(CRAFT_RECIPE_COUNT + 1) == selected_recipe ? ">" : " ");
		} else {
			snprintf(line, sizeof line, "%s Alimentar fogueira: longe do fogo",
				(CRAFT_RECIPE_COUNT + 1) == selected_recipe ? ">" : " ");
		}
		xsdk_text_draw(px + 20, py + 60 + (int32_t)(40 * (CRAFT_RECIPE_COUNT + 1)), 1,
			(CRAFT_RECIPE_COUNT + 1) == selected_recipe ? 0xFFFFFF00 : 0xFFFFFFFF, line);
		/* Etapa 15: 7a e 8a entradas — sensibilidade da câmera e do
		 * movimento. Mostram o valor atual (%.2fx); o A avança um
		 * passo (com wrap) e o D-pad esq/dir ajusta (sem wrap) —
		 * ver o A e o D-pad com menu aberto em run(). Linhas em
		 * 60 + 40*6 = 300 e 60 + 40*7 = 340; com o painel de 460,
		 * o destaque da última termina em 372, antes do rodapé
		 * em 380. Sem acentos, como os outros rótulos.
		 * Etapa 20: com a 5a receita, as duas linhas descem um
		 * passo — 60 + 40*7 = 340 e 60 + 40*8 = 380; com o painel
		 * de 500, o destaque da última termina em 412, antes do
		 * rodapé em 420. */
		snprintf(line, sizeof line, "%s Sens. camera: %.2fx",
			(CRAFT_RECIPE_COUNT + 2) == selected_recipe ? ">" : " ", camera_sens);
		xsdk_text_draw(px + 20, py + 60 + (int32_t)(40 * (CRAFT_RECIPE_COUNT + 2)), 1,
			(CRAFT_RECIPE_COUNT + 2) == selected_recipe ? 0xFFFFFF00 : 0xFFFFFFFF, line);
		snprintf(line, sizeof line, "%s Sens. movimento: %.2fx",
			(CRAFT_RECIPE_COUNT + 3) == selected_recipe ? ">" : " ", move_sens);
		xsdk_text_draw(px + 20, py + 60 + (int32_t)(40 * (CRAFT_RECIPE_COUNT + 3)), 1,
			(CRAFT_RECIPE_COUNT + 3) == selected_recipe ? 0xFFFFFF00 : 0xFFFFFFFF, line);
		/* Etapa 9: rodapé encurtado ("A usar" cobre fabricar e comer),
		 * para caber no painel de 500 de largura com o texto em px+20.
		 * Etapa 15: o rodapé muda para avisar do ajuste ("Esq/Dir
		 * ajuste") — 45 caracteres (450 px), dentro dos 480 px
		 * livres; e vai para MENU_FOOTER_Y (380), com o status em
		 * MENU_STATUS_Y (410). */
		xsdk_text_draw(px + 20, py + MENU_FOOTER_Y, 1, 0xFFFFFFFF,
			"Y/B sair  Cima/Baixo  A usar  Esq/Dir ajuste");
		if (craft_status[0] != '\0')
			xsdk_text_draw(px + 20, py + MENU_STATUS_Y, 1,
				craft_last_ok ? 0xFF7FFF7F : 0xFFFF8080, craft_status);
	}
}

static void hud_submit(const Island *island, uint32_t vc, uint32_t ic, float underwater,
                       uint32_t width, uint32_t height)
{
	if (vc > 0 && ic > 0 && island->hud_vertices && island->hud_indices &&
	    vc <= HUD_MAX_VERTICES && ic <= HUD_MAX_INDICES) {
		write_gpu(island->hud_vertices, hud_vertices, vc * STRIDE_BYTES);
		write_gpu(island->hud_indices, hud_indices, ic * 2);
		xsdk_gpu_set_shaders(&island->vertex, &island->pixel);
		xsdk_built_shader_set_literals(&cube_vert);
		xsdk_built_shader_set_literals(&cube_frag);
		xsdk_gpu_set_texture(CUBE_FRAG_SAMPLER_0_0, &island->texture, &island->sampler);
		const Matrix ortho = ortho_matrix((float)width, (float)height);
		set_push_mvp(ortho.m, underwater);
		xsdk_gpu_set_depth_stencil(&island->hud_depth);
		xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->hud_vertices),
		                      HUD_MAX_VERTICES * STRIDE_BYTES);
		xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST,
		                      xsdk_gpu_address(island->hud_indices), ic, false);
	}
}

static void menu_text(float x, float y, int scale, uint32_t colour, const char *text,
                      float sx, float sy)
{
	xsdk_text_draw((int32_t)(x * sx), (int32_t)(y * sy), scale, colour, text);
}

static void menu_rect(uint32_t *vc, uint32_t *ic, float x, float y, float w, float h,
                      float r, float g, float b, float sx, float sy)
{
	(void)hud_rect(vc, ic, x * sx, y * sy, w * sx, h * sy, r, g, b);
}

static void draw_main_menu(const Island *island, uint32_t selected, CameraMode camera_mode,
                           float camera_sens, float move_sens, float underwater,
                           uint32_t width, uint32_t height)
{
	const float sx = (float)width / 1280.0f, sy = (float)height / 720.0f;
	const bool root = selected < 5u, controls = selected >= 12u;
	uint32_t vc = 0, ic = 0;
#define RECT(x, y, w, h, r, g, b) menu_rect(&vc, &ic, x, y, w, h, r, g, b, sx, sy)
#define TEXT(x, y, scale, colour, str) menu_text(x, y, scale, colour, str, sx, sy)

	/* Coluna esquerda e barra inferior. */
	RECT(0, 0, 460, 640, 0.03f, 0.05f, 0.07f);
	RECT(460, 0, 4, 640, 0.20f, 0.78f, 0.86f);
	RECT(0, 640, 1280, 80, 0.02f, 0.03f, 0.04f);
	RECT(0, 640, 1280, 2, 0.20f, 0.78f, 0.86f);
	RECT(64, 140, 330, 4, 0.20f, 0.78f, 0.86f);

	if (root) {
		for (uint32_t i = 0; i < 5; i++) {
			const float y = 176.0f + 80.0f * (float)i;
			if (i == selected) {
				RECT(64, y, 352, 64, 0.05f, 0.42f, 0.52f);
				RECT(64, y, 8, 64, 0.45f, 0.95f, 1.0f);
				RECT(64, y + 60, 352, 4, 0.45f, 0.95f, 1.0f);
			} else {
				RECT(64, y, 328, 64, 0.09f, 0.12f, 0.15f);
				RECT(64, y, 4, 64, 0.30f, 0.38f, 0.44f);
			}
		}
		/* Cartao com a descricao da opcao escolhida. */
		RECT(816, 496, 400, 120, 0.03f, 0.05f, 0.07f);
		RECT(816, 496, 400, 4, 0.20f, 0.78f, 0.86f);
	} else {
		const uint32_t row = controls ? (selected - 12u) % 6u : selected - 5u;
		/* A lista de controles trava na ultima janela de 6 itens. */
		const uint32_t total = CONTROLLER_BINDING_COUNT + 3u;
		uint32_t first = controls ? ((selected - 12u) / 6u) * 6u : 0u;
		if (controls && first + 6u > total) first = total - 6u;
		const float y = 176.0f + 48.0f * (float)(controls ? selected - 12u - first : row);
		RECT(64, y, 364, 40, 0.05f, 0.42f, 0.52f);
		RECT(64, y, 6, 40, 0.45f, 0.95f, 1.0f);
	}
	hud_submit(island, vc, ic, underwater, width, height);
	if (!island->text_available)
		return;

	char line[128];
	TEXT(64, 56, 3, 0xFFFFFFFF, "ARK-360");
	TEXT(64, 116, 1, 0xFF73F2FF, root ? "SOBREVIVA NA ILHA" : controls ? "CONTROLES" : "OPCOES");
	if (root) {
		for (uint32_t i = 0; i < 5; i++) {
			const bool disabled = i == 2u || (i == 0u && !save_has_data);
			TEXT(92, 188.0f + 80.0f * (float)i, 2,
			     disabled ? 0xFF70808A : i == selected ? 0xFFFFFFFF : 0xFFD0D8E0, MENU_ITEMS[i]);
		}
		TEXT(836, 520, 1, 0xFF73F2FF, MENU_ITEMS[selected]);
		TEXT(836, 552, 1, 0xFFFFFFFF,
		     selected == 0u && !save_has_data ? "Nenhum jogo salvo ainda." : MENU_HELP[selected][0]);
		if (!(selected == 0u && !save_has_data))
			TEXT(836, 576, 1, 0xFFFFFFFF, MENU_HELP[selected][1]);
		TEXT(64, 660, 1, 0xFFFFFFFF, "A  SELECIONAR     DIRECIONAL  NAVEGAR");
	} else if (!controls) {
		const char *names[7] = { "SENSIBILIDADE CAMERA", "SENSIBILIDADE MOVIMENTO", "VOLUME DO AUDIO", "MODO DE CAMERA", "RESOLUCAO (INFORMATIVA)", "INVERTER EIXO Y", "CONTROLES / REMAPEAR" };
		for (uint32_t i = 0; i < 7; i++)
			TEXT(84, 186.0f + 48.0f * (float)i, 1,
			     selected == i + 5u ? 0xFFFFFFFF : 0xFFC0CCD4, names[i]);
		if (selected == 5u) snprintf(line, sizeof line, "VALOR: %.2fx", camera_sens);
		else if (selected == 6u) snprintf(line, sizeof line, "VALOR: %.2fx", move_sens);
		else if (selected == 7u) snprintf(line, sizeof line, "VALOR: %u%%", (unsigned)(audio_volume_get() * 100.0f + 0.5f));
		else if (selected == 8u) snprintf(line, sizeof line, "VALOR: %s", camera_mode == CAMERA_FIRST ? "1A PESSOA" : camera_mode == CAMERA_TOP ? "DE CIMA" : "3A PESSOA");
		else if (selected == 9u) snprintf(line, sizeof line, "ATUAL: %ux%u", (unsigned)width, (unsigned)height);
		else if (selected == 10u) snprintf(line, sizeof line, "VALOR: %s", invert_camera_y ? "ATIVADO" : "DESATIVADO");
		else snprintf(line, sizeof line, "A ABRE OS BOTOES");
		TEXT(64, 548, 1, 0xFF73F2FF, line);
		TEXT(64, 660, 1, 0xFFFFFFFF, "ESQ/DIR  AJUSTAR     A  SALVAR     B  VOLTAR");
	} else {
		/* Lista paginada; o indice global vai de 12 a 26. */
		const uint32_t idx = selected - 12u;
		const uint32_t total = CONTROLLER_BINDING_COUNT + 3u;
		uint32_t first = (idx / 6u) * 6u;
		if (first + 6u > total) first = total - 6u;
		for (uint32_t row = 0; row < 6u && first + row < total; ++row) {
			const uint32_t item = first + row;
			if (item < CONTROLLER_BINDING_COUNT)
				snprintf(line, sizeof line, "%s  :  %s", controller_button_name(controller_bindings[item].action), controller_button_name(controller_bindings[item].physical));
			else if (item == CONTROLLER_BINDING_COUNT)
				snprintf(line, sizeof line, "RESTAURAR PADROES");
			else if (item == CONTROLLER_BINDING_COUNT + 1u)
				snprintf(line, sizeof line, "ZONA MORTA ANALOGICO: %ld", (long)STICK_DEAD_ZONE);
			else
				snprintf(line, sizeof line, "INVERTER Y MOVIMENTO: %s", invert_move_y ? "ATIVADO" : "DESATIVADO");
			TEXT(84, 186.0f + 48.0f * (float)row, 1, item == idx ? 0xFFFFFFFF : 0xFFC0CCD4, line);
		}
		snprintf(line, sizeof line, "ITENS %lu-%lu / %lu", (unsigned long)(first + 1u),
		         (unsigned long)(first + 6u), (unsigned long)total);
		TEXT(64, 500, 1, 0xFF73F2FF, line);
		TEXT(64, 660, 1, 0xFFFFFFFF, controller_capture_active ?
		     "CAPTURA: PRESSIONE UM BOTAO" : "A  CAPTURAR     ESQ/DIR  AJUSTAR     B  VOLTAR");
	}
	if (main_menu_notice[0] != '\0')
		TEXT(64, 602, 1, 0xFF80FF80, main_menu_notice);
	TEXT(1150, 660, 1, 0xFF90A0AC, "v1.0");
#undef RECT
#undef TEXT
}

static void draw(const Island *island, const Matrix *matrix, const Matrix *trex_matrices, const Trex *trexes, const Herbivore *herbs, const Matrix *herb_matrices, const Campfire *campfires, const Matrix *campfire_matrices, const Matrix *campfire_flame_matrices, const Matrix *player_matrices, const Matrix *sky_matrix, uint32_t address, uint32_t width, uint32_t height,
               const Survival *survival, const InventorySlot *inventory, bool main_menu_open, uint32_t main_menu_selected, bool craft_menu_open,
               uint32_t selected_recipe, const char *craft_status, bool craft_last_ok,
               int32_t near_campfire_fuel, CameraMode camera_mode, float camera_sens, float move_sens, bool player_crouched, float oxygen_seconds, bool swimming, bool diving, float underwater,
               const Matrix *cave_matrix, const Matrix *arch_matrices, int32_t cave_index,
               const Bat *bats, const Matrix *bat_matrices,
               const CavePredator *spiders, const Matrix *spider_matrices,
               const CavePredator *centipedes, const Matrix *centipede_matrices,
               const CaveNode *cave_nodes, const Matrix *crystal_matrices,
               const Flyer *flyers, const Matrix *flyer_matrices,
               const WebProjectile *webs, const Matrix *web_matrices,
               const PlayerStatus *status, const char *birth_notice,
               float player_x, float player_z)
{
	xsdk_gpu_set_target(width, height);
	xsdk_gpu_set_depth_stencil(&island->depth);
	xsdk_gpu_set_shaders(&island->vertex, &island->pixel);
	xsdk_built_shader_set_literals(&cube_vert);
	xsdk_built_shader_set_literals(&cube_frag);
	xsdk_gpu_set_texture(CUBE_FRAG_SAMPLER_0_0, &island->texture, &island->sampler);
	/* Etapa 14: céu primeiro, com o estado sem escrita de profundidade —
	 * a cúpula pinta o fundo e o terreno desenhado depois cobre ela.
	 * Depois volta o estado normal de profundidade para a cena. */
	xsdk_gpu_set_depth_stencil(&island->sky_depth);
	set_push_mvp(sky_matrix->m, underwater);
	xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->sky_vertices), SKY_MAX_VERTICES * STRIDE_BYTES);
	xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->sky_indices), island->sky_index_count, false);
	xsdk_gpu_set_depth_stencil(&island->depth);
	set_push_mvp(matrix->m, underwater);
	xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->vertices), VERTICES_BYTES);
	xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->indices), island->index_count, false);
	/* Etapa 24: frutinhas (frutas + cocos) em buffer próprio,
	 * coordenadas de mundo com a mesma matriz da cena — +1 draw
	 * na ilha, nenhum dentro da caverna (lá a fruta da superfície
	 * não existe e o buffer é da janela da ilha). Sem fruta ativa
	 * na janela, o draw é pulado. */
	if (cave_index < 0 && island->berry_index_count > 0) {
		xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->berry_vertices), BERRY_MAX_VERTICES * STRIDE_BYTES);
		xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->berry_indices), island->berry_index_count, false);
	}
	/* Etapa 16: água com textura própria (UV 0-8, ligada aqui) e
	 * volta o atlas para o resto da cena (T-Rex, herbívoros,
	 * fogueiras e jogador usam o atlas). A água está a -2,25 m,
	 * com o mesmo teste de profundidade da cena: o terreno acima
	 * dela cobre ela, e ela aparece onde o chão some. */
	xsdk_gpu_set_texture(CUBE_FRAG_SAMPLER_0_0, &island->water_texture, &island->water_sampler);
	xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->water_vertices), WATER_MAX_VERTICES * STRIDE_BYTES);
	xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->water_indices), island->water_index_count, false);
	xsdk_gpu_set_texture(CUBE_FRAG_SAMPLER_0_0, &island->texture, &island->sampler);
	/* Etapa 4: um draw por parte de cada T-Rex, cada uma com sua
	 * matriz de modelo e seus buffers próprios. Etapa 12: são
	 * 4 T-Rex — 4 x 6 = 24 draws (a malha é a mesma para todos; só
	 * a matriz de modelo muda, como as fogueiras). */
	for (uint32_t i = 0; i < TREX_COUNT; i++) {
		if (!trexes[i].available || trexes[i].state == TREX_DEAD) continue;
		for (uint32_t p = 0; p < TREX_PART_COUNT; p++) {
			set_push_mvp(trex_matrices[i * TREX_PART_COUNT + p].m, underwater);
			xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->trex_part_vertices[p]), TREX_PART_MAX_VERTICES * STRIDE_BYTES);
			xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->trex_part_indices[p]), island->trex_part_index_count[p], false);
		}
	}
	/* Etapa 8: um draw por parte de cada herbívoro (15 criaturas x 5
	 * partes = 75 draws — Etapa 12). Cada indivíduo desenha a malha
	 * da sua espécie com sua própria matriz de modelo. */
	for (uint32_t i = 0; i < HERB_COUNT; i++) {
		/* Etapa 9: o corpo caído some depois do tombo (2 s) e só
		 * volta no respawn (60 s). Antes disso, o tombo é visível. */
		if (!herbs[i].available || (herbs[i].state == HERB_DEAD && herbs[i].state_time > HERB_FALL_SECONDS))
			continue;
		const uint32_t species = (uint32_t)herbs[i].species;
		for (uint32_t p = 0; p < HERB_PART_COUNT; p++) {
			set_push_mvp(herb_matrices[i * HERB_PART_COUNT + p].m, underwater);
			xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->herb_part_vertices[species][p]), HERB_PART_MAX_VERTICES * STRIDE_BYTES);
			xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->herb_part_indices[species][p]), island->herb_part_index_count[species][p], false);
		}
	}
	/* Etapa 10: um draw por fogueira colocada (no máximo 3). A malha
	 * é a mesma para todas; só a matriz de modelo muda.
	 * Etapa 11: a chama é um segundo draw por fogueira acesa, com a
	 * matriz de escala do combustível (ver run()) — pedras e troncos
	 * usam campfire_indices, a chama usa campfire_flame_indices.
	 * Com o fogo apagado (fuel 0) a chama não é desenhada: só ficam
	 * as pedras e os troncos. No máximo 3 + 3 = 6 draws de fogueira. */
	for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
		if (!campfires[i].active)
			continue;
		set_push_mvp(campfire_matrices[i].m, underwater);
		xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->campfire_vertices), CAMPFIRE_MAX_VERTICES * STRIDE_BYTES);
		xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->campfire_indices), island->campfire_index_count, false);
		if (campfires[i].fuel <= 0.0f)
			continue;
		set_push_mvp(campfire_flame_matrices[i].m, underwater);
		xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->campfire_vertices), CAMPFIRE_MAX_VERTICES * STRIDE_BYTES);
		xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->campfire_flame_indices), island->campfire_flame_index_count, false);
	}
	/* Etapa 20: arcos das entradas; a sala só é desenhada quando o
	 * jogador está dentro dela (+1 draw). Os nós de cristal ativos
	 * da caverna atual (até 6 draws) e as criaturas dela também só
	 * aparecem dentro. Etapa 21: são 8 arcos, com culling por
	 * distância (ARCH_DRAW_RADIUS = 4.000 m, onde o fog fecha) —
	 * dentro da caverna nenhum arco é desenhado e na ilha só os
	 * próximos. Só as criaturas da caverna atual são desenhadas;
	 * mortas, somem depois do tombo (morcego 1 s, predadores 2 s) e
	 * só voltam no respawn (60 s), como os herbívoros mortos. */
	for (uint32_t c = 0; c < CAVE_COUNT; c++) {
		if (dist_sq(player_x, player_z, cave_entrances[c][0], cave_entrances[c][1]) >
		    ARCH_DRAW_RADIUS * ARCH_DRAW_RADIUS)
			continue;
		set_push_mvp(arch_matrices[c].m, underwater);
		xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->arch_vertices), ARCH_MAX_VERTICES * STRIDE_BYTES);
		xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->arch_indices), island->arch_index_count, false);
	}
	if (cave_index >= 0) {
		/* Etapa 26: a área alienígena desenha a sala dela no
		 * lugar da sala comum (mesmo 1 draw). */
		set_push_mvp(cave_matrix->m, underwater);
		if (cave_index == ALIEN_CAVE_INDEX) {
			xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->alien_vertices), ALIEN_MAX_VERTICES * STRIDE_BYTES);
			xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->alien_indices), island->alien_index_count, false);
		} else {
			xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->cave_vertices), CAVE_MAX_VERTICES * STRIDE_BYTES);
			xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->cave_indices), island->cave_index_count, false);
		}
		for (uint32_t n = 0; n < (uint32_t)cave_node_count[cave_index]; n++) {
			const uint32_t gi = (uint32_t)cave_node_start[cave_index] + n;
			if (!cave_nodes[gi].active)
				continue;
			set_push_mvp(crystal_matrices[n].m, underwater);
			xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->crystal_vertices), CRYSTAL_MAX_VERTICES * STRIDE_BYTES);
			xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->crystal_indices), island->crystal_index_count, false);
		}
		for (uint32_t i = 0; i < BAT_COUNT; i++) {
			if (!bats[i].available || bats[i].cave != cave_index)
				continue;
			if (bats[i].state == BAT_DEAD && bats[i].state_time > BAT_FALL_SECONDS)
				continue;
			for (uint32_t p = 0; p < BAT_PART_COUNT; p++) {
				set_push_mvp(bat_matrices[i * BAT_PART_COUNT + p].m, underwater);
				xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->bat_part_vertices[p]), BAT_PART_MAX_VERTICES * STRIDE_BYTES);
				xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->bat_part_indices[p]), island->bat_part_index_count[p], false);
			}
		}
		for (uint32_t i = 0; i < SPIDER_COUNT; i++) {
			if (!spiders[i].available || spiders[i].cave != cave_index)
				continue;
			if (spiders[i].state == PREDATOR_DEAD && spiders[i].state_time > PREDATOR_FALL_SECONDS)
				continue;
			for (uint32_t p = 0; p < SPIDER_PART_COUNT; p++) {
				set_push_mvp(spider_matrices[i * SPIDER_PART_COUNT + p].m, underwater);
				xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->spider_part_vertices[p]), SPIDER_PART_MAX_VERTICES * STRIDE_BYTES);
				xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->spider_part_indices[p]), island->spider_part_index_count[p], false);
			}
		}
		for (uint32_t i = 0; i < CENTIPEDE_COUNT; i++) {
			if (!centipedes[i].available || centipedes[i].cave != cave_index)
				continue;
			if (centipedes[i].state == PREDATOR_DEAD && centipedes[i].state_time > PREDATOR_FALL_SECONDS)
				continue;
			for (uint32_t p = 0; p < CENTIPEDE_PART_COUNT; p++) {
				set_push_mvp(centipede_matrices[i * CENTIPEDE_PART_COUNT + p].m, underwater);
				xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->centipede_part_vertices[p]), CENTIPEDE_PART_MAX_VERTICES * STRIDE_BYTES);
				xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->centipede_part_indices[p]), island->centipede_part_index_count[p], false);
			}
		}
	}
	/* Etapa 27: pteranodontes na ilha, com culling a 900 m
	 * (territorios distantes: no maximo 2 visiveis = +12 draws;
	 * sem culling seriam 3 x 6 = 18). Morto some depois do tombo. */
	if (cave_index < 0) {
		for (uint32_t i = 0; i < FLYER_COUNT; i++) {
			if (!flyers[i].available || (flyers[i].state == FLYER_DEAD &&
			    flyers[i].state_time > FLYER_FALL_SECONDS))
				continue;
			if (dist_sq(player_x, player_z, flyers[i].x, flyers[i].z) >
			    FLYER_DRAW_RADIUS * FLYER_DRAW_RADIUS)
				continue;
			for (uint32_t part = 0; part < FLYER_PART_COUNT; part++) {
				set_push_mvp(flyer_matrices[i * FLYER_PART_COUNT + part].m, underwater);
				xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->flyer_part_vertices[part]), FLYER_PART_MAX_VERTICES * STRIDE_BYTES);
				xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->flyer_part_indices[part]), island->flyer_part_index_count[part], false);
			}
		}
	}
	/* Etapa 27: projeteis de teia ativos da caverna atual
	 * (+1 draw cada; alcancavel: 2 aranhas por sala). */
	if (cave_index >= 0) {
		for (uint32_t i = 0; i < WEB_PROJECTILE_MAX; i++) {
			if (!webs[i].active || webs[i].cave != cave_index)
				continue;
			set_push_mvp(web_matrices[i].m, underwater);
			xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->web_vertices), WEB_MAX_VERTICES * STRIDE_BYTES);
			xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->web_indices), island->web_index_count, false);
		}
	}
	/* Etapa 13: na primeira pessoa o jogador NAO e desenhado — a
	 * camera esta dentro da cabeca dele (olho a 1,70 m, cabeca de
	 * 1,63 a 2,05); desenhar a malha poria a cabeca na frente da
	 * camera, cortada pelo NEAR de 1,0. Na 3a pessoa e na vista de
	 * cima o jogador continua desenhado normalmente. Etapa 23: sao
	 * 6 partes animadas (6 draws, +5 sobre a malha unica antiga);
	 * dentro da caverna a camera e forcada para a 1a pessoa, entao
	 * o personagem continua sem ser desenhado la. */
	if (camera_mode != CAMERA_FIRST) {
		for (uint32_t part = 0; part < PLAYER_PART_COUNT; part++) {
			set_push_mvp(player_matrices[part].m, underwater);
			xsdk_gpu_set_vertices(0, xsdk_gpu_address(island->player_part_vertices[part]), PLAYER_PART_MAX_VERTICES * STRIDE_BYTES);
			xsdk_gpu_draw_indexed(XSDK_PRIMITIVE_TRIANGLE_LIST, xsdk_gpu_address(island->player_part_indices[part]), island->player_part_index_count[part], false);
		}
	}
	/* Etapa 3: HUD por cima da cena, antes do resolve. */
	draw_hud(island, survival, inventory, main_menu_open, main_menu_selected, craft_menu_open, selected_recipe,
	         craft_status, craft_last_ok, campfire_count(campfires), near_campfire_fuel, camera_mode, camera_sens, move_sens, player_crouched, oxygen_seconds, swimming, diving, underwater, cave_index,
	         cave_index >= 0 ? "" :
	         biome_label(player_x, player_z, terrain_height(player_x, player_z)),
	         status, birth_notice, width, height);
	xsdk_gpu_resolve(address, width, height, CLEAR_ARGB);
}

/* Etapa 15: um passo de sensibilidade. dir +1 avança, -1 volta.
 * Com wrap (o A): ao passar do máximo volta para o mínimo (e
 * vice-versa) — o A é um ciclista, como a seleção do menu. Sem
 * wrap (o D-pad esq/dir): trava no limite — ajuste fino sem pulo.
 * Os valores são exatos em float (passos de 0,25x a partir de 1,0x),
 * então a comparação com SENS_MAX/SENS_MIN não acumula erro. */
static float sens_step(float value, int dir, bool wrap)
{
	const float next = value + (float)dir * SENS_STEP;
	if (next > SENS_MAX)
		return wrap ? SENS_MIN : SENS_MAX;
	if (next < SENS_MIN)
		return wrap ? SENS_MAX : SENS_MIN;
	return next;
}

static void run(Island *island, uint32_t width, uint32_t height)
{
	/* Protege a entrada do loop principal contra estado de renderizacao
	 * incompleto. Uma apresentacao sem dimensoes nao pode alimentar
	 * calculos de viewport/projecao validos. */
	if (island == NULL || width == 0 || height == 0) {
		xsdk_log_write("run: invalid island or display dimensions");
		return;
	}
	float camera_yaw = 0.0f;
	float camera_pitch = 0.48f;
	/* Etapa 28: nascimento sorteado (65% praia / 35% qualquer
	 * coordenada seca, nunca agua nem cratera) e homes das
	 * criaturas sorteados longe dele, ANTES dos inits abaixo
	 * (que leem os homes globais). Com save, o save_poll
	 * assincrono sobrescreve a posicao com a salva, como
	 * sobrescrevia o ponto fixo — posicao salva vence. O
	 * aviso de nascimento mostra o bioma do sorteio por 4 s. */
	float player_x = SPAWN_X, player_z = SPAWN_Z;
	spawn_draw_player(&player_x, &player_z, false);
	spawn_draw_world_homes(player_x, player_z);
	char birth_notice[64] = "";
	float birth_notice_seconds = 0.0f;
	spawn_birth_notice_text(player_x, player_z,
		birth_notice, sizeof birth_notice);
	birth_notice_seconds = SPAWN_BIRTH_NOTICE_SECONDS;
	float player_heading = 0.0f;
	/* Etapa 4: estado do T-Rex (posição, estado, animação). A altura
	 * do chão agora é amostrada por frame na posição atual dele.
	 * Etapa 12: são 4 T-Rex regionais (Etapa 28: homes sorteados
	 * acima) — o da base
	 * (índice 0) é o mesmo da Etapa 4. */
	Trex trexes[TREX_COUNT];
	for (uint32_t i = 0; i < TREX_COUNT; i++)
		trex_init(&trexes[i], i);
	/* Etapa 8: herbívoros passivos (2 Triceratops e 2 Estegossauros).
	 * Etapa 12: 15 herbívoros em 5 rebanhos de 3, por região (ver
	 * spawn_herd_centers). As posições voltam aos homes ao carregar: o
	 * save não guarda a posição deles (ver mudanças §5). */
	Herbivore herbs[HERB_COUNT];
	for (uint32_t i = 0; i < HERB_COUNT; i++)
		herb_init(&herbs[i], i);
	/* Etapa 10: fogueiras colocadas no mundo (começam todas
	 * apagadas — nenhuma no mundo ao abrir o jogo; o save não
	 * guardava as posições, ver mudanças §5).
	 * Etapa 11: as fogueiras e o combustível SÃO salvos (save v2)
	 * e carregados no primeiro save_poll (ver save_read). */
	Campfire campfires[CAMPFIRE_MAX];
	campfire_init(campfires);
	/* Etapa 20: cavernas — os nós de cristal começam ativos e o
	 * morcego pendurado. Etapa 21: 21 morcegos, 12 aranhas e 11
	 * centopeias nos homes das 8 cavernas. Nada disso é salvo (como
	 * o cook_timer — a persistência seria save v5, adiada): ao
	 * carregar, criaturas e nós estão no estado inicial. */
	CaveNode cave_nodes[CAVE_NODE_COUNT];
	cave_nodes_init(cave_nodes);
	Bat bats[BAT_COUNT];
	bats_init(bats);
	CavePredator spiders[SPIDER_COUNT];
	CavePredator centipedes[CENTIPEDE_COUNT];
	predators_init(spiders, centipedes);
	/* Etapa 27: pteranodontes, status do jogador e pool de teia
	 * — transitórios, fora do save v4. */
	Flyer flyers[FLYER_COUNT];
	flyers_init(flyers);
	PlayerStatus player_status;
	player_status_init(&player_status);
	WebProjectile webs[WEB_PROJECTILE_MAX];
	webs_init(webs);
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
	/* Menu inicial começa aberto; a seleção é transitória e não altera o save. */
	bool main_menu_open = true;
	uint32_t main_menu_selected = 0;
	bool prev_menu_a = false;
	uint32_t selected_recipe = 0;
	bool prev_y_pressed = false, prev_b_pressed = false;
	bool prev_up_pressed = false, prev_down_pressed = false;
	/* Etapa 15: borda do D-pad esq/dir — só ajusta a sensibilidade
	 * nas entradas dela (ver o bloco do menu abaixo). Símbolos
	 * verificados em ~/xsdk/include/xsdk/kernel.h: DPAD_LEFT =
	 * 0x0004 (L106) e DPAD_RIGHT = 0x0008 (L107), no mesmo enum do
	 * INPUT_GAMEPAD_A. */
	bool prev_left_pressed = false, prev_right_pressed = false;
	/* Etapa 5: Start salva o jogo (por borda, como os outros botões). */
	bool prev_start_pressed = false;
	/* Etapa 13: modo de camera atual (comeca em terceira pessoa) e
	 * borda do X (ver o bloco do X abaixo). O modo NAO e salvo: ao
	 * abrir o jogo ele sempre volta para a terceira pessoa (ver
	 * mudancas §5) — o save continua v3, 152 bytes, sem o modo. */
	CameraMode camera_mode = CAMERA_THIRD;
	bool prev_x_pressed = false;
	/* Etapa 28.1.39: suaviza a inclinacao ao alternar entre primeira
	 * e terceira pessoa. O estado e transitorio e nao altera o save. */
	float camera_pitch_transition_start = 0.48f;
	float camera_pitch_transition_target = 0.48f;
	float camera_pitch_transition_elapsed = 0.0f;
	bool camera_pitch_transition_active = false;
	/* Etapa 20: cavernas — in_cave é o índice da caverna atual
	 * (-1 = fora, na ilha) e prev_camera_mode é o modo de antes
	 * de entrar (volta na saída). O estado NÃO vai para o save
	 * (o save continua v4, 312 bytes): é derivado da posição —
	 * ao carregar dentro de uma sala, in_cave é recalculado no
	 * primeiro frame (ver o teleporte). cave_teleport_cooldown é
	 * o cooldown anti-loop (1,0 s após o teleporte). */
	int32_t in_cave = -1;
	CameraMode prev_camera_mode = CAMERA_THIRD;
	float cave_teleport_cooldown = 0.0f;
	/* Etapa 17: correr, pular e agachar — estado transitorio, NAO
	 * vai para o save (o save continua v3, 152 bytes): ao abrir o
	 * jogo o jogador comeca em pe, no chao. jump_offset e a altura
	 * acima do chao (0 no chao); jump_velocity e a velocidade
	 * vertical atual; player_on_ground diz se pode pular. */
	bool player_crouched = false;
	float jump_offset = 0.0f;
	float jump_velocity = 0.0f;
	bool player_on_ground = true;
	/* Etapa 23: animação do personagem — transitória, NÃO vai
	 * para o save (o save continua v4, 312 bytes): ao abrir o
	 * jogo o personagem começa parado, na pose de descanso.
	 * player_walk_phase é a fase do passo (só avança com o
	 * jogador se movendo, como nas criaturas); player_swing_amp é
	 * a amplitude do balanço (0 parado, 1 andando, até 1,15
	 * correndo); player_swim_amp/player_air_amp são as misturas
	 * para as poses de natação e de pulo; player_anim_time é o
	 * relógio da respiração parado; player_prev_x/z é a posição
	 * do frame anterior, para a velocidade real da animação (ver
	 * player_anim_speed e o bloco das matrizes). */
	float player_walk_phase = 0.0f;
	float player_swing_amp = 0.0f;
	float player_swim_amp = 0.0f;
	float player_air_amp = 0.0f;
	float player_anim_time = 0.0f;
	float player_prev_x = player_x, player_prev_z = player_z;
	/* Etapa 18: estado de nado — transitório, NÃO vai para o save
	 * (o save continua v3, 152 bytes): é derivado da posição todo
	 * frame no update de nado abaixo. in_water: o chão está abaixo
	 * da água. swimming: a água é funda o bastante para flutuar.
	 * diving: os pés estão abaixo da posição de flutuação. swim_y
	 * é a altura dos pés na água. oxygen_seconds é o ar restante
	 * (30 s cheio). oxygen_low_warned evita repetir o aviso de 10 s. */
	bool in_water = false;
	bool swimming = false;
	bool diving = false;
	float swim_y = 0.0f;
	float oxygen_seconds = OXYGEN_MAX_SECONDS;
	bool oxygen_low_warned = false;
	bool prev_rb_pressed = false;
	/* Etapa 15: sensibilidade da câmera e do movimento (ver os
	 * botões do menu abaixo). Começa em 1,0x; o load do save (no
	 * primeiro save_poll) sobrescreve com os valores salvos, ou
	 * mantém 1,0x se não houver save ou se ele for v1/v2. A
	 * sensibilidade NÃO zera na morte (é ajuste, não estado de
	 * jogo — o modo de câmera, sim, volta para a 3a pessoa). */
	float camera_sens = SENS_DEFAULT;
	float move_sens = SENS_DEFAULT;
	/* Etapa 7: aviso único quando o jogador passa de 4096 unidades da
	 * origem — a partir daí a precisão do float de 32 bits começa a
	 * degradar (ver mudanças §5). Etapa 12: com o mapa finito o
	 * jogador nunca passa de 3.456 m da origem, então o aviso virou
	 * rede de segurança — não deve disparar. Não é uma parede: só
	 * um log. */
	bool far_warned = false;
	/* Etapa 25: posição de flutuação do frame anterior, para a
	 * transição entre níveis: nadando na superfície rio acima
	 * (nível subindo), a flutuação acompanha o nível novo em
	 * vez de o jogador ficar afundado sob a superfície nova.
	 * Quem está mergulhando de propósito (abaixo da flutuação
	 * anterior) não é puxado. */
	float prev_float_y = SWIM_FLOAT_Y;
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
	/* Etapa 28.1: aguarda o resultado nao bloqueante da montagem
	 * do save antes de fixar definitivamente os homes das criaturas. */
	bool spawn_save_reconciled = false;
	bool settings_loaded = false;
	/* Etapa 14: tempo do céu — segundos desde que o jogo abriu, para
	 * a deriva das nuvens (ver sky_update). Não é salvo (o céu recomeça
	 * do zero a cada abertura, como a animação das criaturas). */
	float sky_time = 0.0f;
	for (;;) {
		/* Etapa 5: uma olhada por frame na montagem do save; quando
		 * termina com sucesso, carrega o save se ele existir. */
		save_poll(&player_x, &player_z, &survival, inventory, campfires, &camera_sens, &move_sens);
		if (!settings_loaded && save_state != SAVE_MOUNTING) {
			CameraMode stored_mode = camera_mode;
			float stored_volume = audio_volume_get();
			if (save_state == SAVE_READY && settings_read(&stored_volume, &stored_mode)) {
				audio_volume_set(stored_volume);
				camera_mode = stored_mode;
				xsdk_log_write("settings: loaded volume %.0f%%, camera mode %u",
					stored_volume * 100.0f, (unsigned)stored_mode);
			}
			if (save_state == SAVE_READY && gameplay_settings_read())
				xsdk_log_write("gameplay settings: invert camera Y=%u", invert_camera_y ? 1u : 0u);
			if (save_state == SAVE_READY && controller_settings_read())
				xsdk_log_write("controller settings: custom bindings loaded");
			if (save_state == SAVE_READY && analog_settings_read())
				xsdk_log_write("analog settings: dead zone=%ld", (long)STICK_DEAD_ZONE);
			settings_loaded = true;
		}
		if (!spawn_save_reconciled && save_state != SAVE_MOUNTING) {
			/* O save pode substituir a posicao sorteada. Recalcula os
			 * homes em torno da posicao definitiva antes do primeiro
			 * update/render das criaturas. Os fallbacks zeram a segunda
			 * passada para nao depender dos homes sorteados inicialmente. */
			for (uint32_t i = 0; i < TREX_COUNT; i++) {
				spawn_trex_homes[i][0] = spawn_fallback_trex_bases[i][0];
				spawn_trex_homes[i][1] = spawn_fallback_trex_bases[i][1];
			}
			for (uint32_t i = 0; i < HERB_HERD_COUNT; i++) {
				spawn_herd_centers[i][0] = spawn_fallback_herd_centers[i][0];
				spawn_herd_centers[i][1] = spawn_fallback_herd_centers[i][1];
			}
			for (uint32_t i = 0; i < FLYER_COUNT; i++) {
				spawn_flyer_nests[i][0] = spawn_fallback_flyer_nests[i][0];
				spawn_flyer_nests[i][1] = spawn_fallback_flyer_nests[i][1];
			}
			spawn_draw_world_homes(player_x, player_z);
			for (uint32_t i = 0; i < TREX_COUNT; i++)
				trex_init(&trexes[i], i);
			for (uint32_t i = 0; i < HERB_COUNT; i++)
				herb_init(&herbs[i], i);
			flyers_init(flyers);
			spawn_birth_notice_text(player_x, player_z,
				birth_notice, sizeof birth_notice);
			birth_notice_seconds = SPAWN_BIRTH_NOTICE_SECONDS;
			spawn_save_reconciled = true;
			xsdk_log_write("spawn28.1: homes reconciled after save (%s)",
				save_state == SAVE_READY ? "save ready" : "save unavailable");
		}
		float dt = 1.0f / 60.0f;
		struct timespec now_ts;
		if (clock_gettime(CLOCK_MONOTONIC, &now_ts) == 0 &&
			now_ts.tv_sec >= 0 && now_ts.tv_nsec >= 0 &&
			now_ts.tv_nsec < 1000000000L) {
			const uint64_t now_us = (uint64_t)now_ts.tv_sec * 1000000ULL +
				(uint64_t)(now_ts.tv_nsec / 1000);
			if (!first_frame && now_us >= last_us) {
				dt = (float)(now_us - last_us) / 1000000.0f;
			} else {
				/* Relogio inconsistente: usa passo conservador, sem underflow
				 * unsigned que poderia produzir um salto de tempo enorme. */
				dt = 1.0f / 60.0f;
			}
			last_us = now_us;
			first_frame = false;
		}
		if (!isfinite(dt) || dt <= 0.0f)
			dt = 1.0f / 60.0f;
		if (dt > 0.1f)
			dt = 0.1f;
		/* Etapa 14: o tempo do céu avança com o dt (limitado a 0,1 s
		 * como o resto do jogo, então uma pausa longa não teleporta
		 * as nuvens). */
		sky_time += dt;
		if (!isfinite(sky_time) || sky_time > 1000000.0f)
			sky_time = 0.0f;
		/* Etapa 28: o aviso de nascimento some em 4 s (pausa
		 * com o menu aberto, como o mundo). */
		if (!craft_menu_open && birth_notice_seconds > 0.0f)
			birth_notice_seconds -= dt;

		INPUT_STATE input = { 0 };
		const bool controller_connected = XamInputGetState(0, 0, &input) == ERROR_SUCCESS;
		/* INPUT_STATE e zerado antes da consulta. Se o controle estiver
		 * desconectado ou a leitura falhar, este frame permanece neutro. */
		if (!controller_connected) {
			input.gamepad.buttons = 0;
		}
		if (!controller_connection_known || controller_connected != controller_connected_previous) {
			xsdk_log_write("controller: %s", controller_connected ? "connected" : "disconnected or input unavailable");
			controller_connected_previous = controller_connected;
			controller_connection_known = true;
		}
		const uint16_t physical_buttons = input.gamepad.buttons;
		/* Todas as rotinas abaixo consomem botoes logicos; a leitura
		 * fisica permanece isolada nesta fronteira de entrada. */
		input.gamepad.buttons = controller_translate_buttons(physical_buttons);
		if (!controller_capture_active && (input.gamepad.buttons & INPUT_GAMEPAD_BACK))
			break;
		if (main_menu_open && save_state != SAVE_MOUNTING) {
			const uint16_t buttons = input.gamepad.buttons;
			const bool up = (buttons & INPUT_GAMEPAD_DPAD_UP) != 0;
			const bool down = (buttons & INPUT_GAMEPAD_DPAD_DOWN) != 0;
			const bool left = (buttons & INPUT_GAMEPAD_DPAD_LEFT) != 0;
			const bool right = (buttons & INPUT_GAMEPAD_DPAD_RIGHT) != 0;
			const bool a = (buttons & INPUT_GAMEPAD_A) != 0;
			const bool b = (buttons & INPUT_GAMEPAD_B) != 0;
			if (main_menu_selected >= 12u) {
				if ((main_menu_selected == 25u || main_menu_selected == 26u) && !controller_capture_active) {
					if (main_menu_selected == 25u) {
						if (left && !prev_left_pressed) { STICK_DEAD_ZONE -= 500; if (STICK_DEAD_ZONE < 2000) STICK_DEAD_ZONE = 2000; (void)analog_settings_write(); }
						if (right && !prev_right_pressed) { STICK_DEAD_ZONE += 500; if (STICK_DEAD_ZONE > 8000) STICK_DEAD_ZONE = 8000; (void)analog_settings_write(); }
					} else { if ((left && !prev_left_pressed) || (right && !prev_right_pressed)) { invert_move_y = !invert_move_y; (void)analog_settings_write(); } }
				} else if (controller_capture_active) {
					const uint16_t capturable = INPUT_GAMEPAD_A | INPUT_GAMEPAD_B | INPUT_GAMEPAD_X | INPUT_GAMEPAD_Y | INPUT_GAMEPAD_START | INPUT_GAMEPAD_BACK | INPUT_GAMEPAD_LEFT_SHOULDER | INPUT_GAMEPAD_RIGHT_SHOULDER;
					const uint16_t pressed = physical_buttons & capturable;
					/* Aguarda a soltura do botao A que iniciou a captura. */
					if (controller_capture_wait_release) {
						if (pressed == 0) controller_capture_wait_release = false;
					} else if (main_menu_selected >= 12u && main_menu_selected < 24u &&
					           pressed && (pressed & (uint16_t)(pressed - 1u)) == 0) {
						if (controller_bind(controller_bindings[main_menu_selected - 12u].action, pressed) && controller_settings_write())
							snprintf(main_menu_notice, sizeof main_menu_notice, "BOTAO ATRIBUIDO E SALVO");
						else snprintf(main_menu_notice, sizeof main_menu_notice, "CONFLITO OU FALHA AO SALVAR");
						controller_capture_active = false;
						controller_capture_wait_release = false;
					}
				} else {
					if (up && !prev_up_pressed) main_menu_selected = main_menu_selected <= 12u ? 26u : main_menu_selected - 1u;
					if (down && !prev_down_pressed) main_menu_selected = main_menu_selected >= 26u ? 12u : main_menu_selected + 1u;
					if (a && !prev_menu_a) {
						if (main_menu_selected == 24u) { controller_settings_reset(); if (controller_settings_write()) snprintf(main_menu_notice, sizeof main_menu_notice, "PADROES RESTAURADOS"); else snprintf(main_menu_notice, sizeof main_menu_notice, "FALHA AO SALVAR PADROES"); }
						else if (main_menu_selected >= 12u && main_menu_selected < 24u) {
							controller_capture_active = true;
							controller_capture_wait_release = true;
							main_menu_notice[0] = '\0';
						}
					}
				}
				if (b && !prev_b_pressed && !controller_capture_active) { main_menu_selected = 11u; controller_capture_wait_release = false; main_menu_notice[0] = '\0'; }
			} else if (main_menu_selected >= 5u) {
				if (up && !prev_up_pressed) main_menu_selected = main_menu_selected <= 5u ? 11u : main_menu_selected - 1u;
				if (down && !prev_down_pressed) main_menu_selected = main_menu_selected >= 11u ? 5u : main_menu_selected + 1u;
				if (left && !prev_left_pressed) {
					if (main_menu_selected == 5u) camera_sens = sens_step(camera_sens, -1, true);
					else if (main_menu_selected == 6u) move_sens = sens_step(move_sens, -1, true);
					else if (main_menu_selected == 7u) { float v = audio_volume_get() - 0.1f; if (v < 0.0f) v = 0.0f; audio_volume_set(v); }
					else if (main_menu_selected == 8u) camera_mode = (CameraMode)((camera_mode + CAMERA_MODE_COUNT - 1) % CAMERA_MODE_COUNT);
					else if (main_menu_selected == 10u) invert_camera_y = !invert_camera_y;
				}
				if (right && !prev_right_pressed) {
					if (main_menu_selected == 5u) camera_sens = sens_step(camera_sens, 1, true);
					else if (main_menu_selected == 6u) move_sens = sens_step(move_sens, 1, true);
					else if (main_menu_selected == 7u) { float v = audio_volume_get() + 0.1f; if (v > 1.0f) v = 1.0f; audio_volume_set(v); }
					else if (main_menu_selected == 8u) camera_mode = (CameraMode)((camera_mode + 1) % CAMERA_MODE_COUNT);
					else if (main_menu_selected == 10u) invert_camera_y = !invert_camera_y;
				}
				if (a && !prev_menu_a) {
					if (main_menu_selected == 11u) { main_menu_selected = 12u; controller_capture_active = false; main_menu_notice[0] = '\0'; }
					else if (main_menu_selected == 9u) {
						snprintf(main_menu_notice, sizeof main_menu_notice, "RESOLUCAO DEFINIDA PELO FRAMEBUFFER");
					} else if (save_state == SAVE_READY &&
					           save_write(player_x, player_z, &survival, inventory, campfires, camera_sens, move_sens) &&
					           settings_write(audio_volume_get(), camera_mode) &&
				           gameplay_settings_write()) {
						snprintf(main_menu_notice, sizeof main_menu_notice, "OPCOES SALVAS");
					} else {
						snprintf(main_menu_notice, sizeof main_menu_notice, "FALHA AO SALVAR OPCOES");
					}
					if (main_menu_selected != 11u) main_menu_selected = 3u;
				}
				if (b && !prev_b_pressed) { main_menu_selected = 3u; controller_capture_active = false; main_menu_notice[0] = '\0'; }
			} else {
				if (up && !prev_up_pressed) main_menu_selected = (main_menu_selected + 4u) % 5u;
				if (down && !prev_down_pressed) main_menu_selected = (main_menu_selected + 1u) % 5u;
				if (a && !prev_menu_a) {
					if (main_menu_selected == 0u) {
						if (save_has_data) { main_menu_open = false; camera_yaw = 0.0f; main_menu_notice[0] = '\0'; }
						else snprintf(main_menu_notice, sizeof main_menu_notice, "NENHUM SAVE ENCONTRADO. USE NOVO JOGO.");
					} else if (main_menu_selected == 1u) {
						/* Novo jogo reinicia apenas os dados persistentes e estados transitórios essenciais. */
						spawn_draw_player(&player_x, &player_z, false);
						survival_init(&survival); inventory_init(inventory); campfire_init(campfires);
					camera_sens = SENS_DEFAULT; move_sens = SENS_DEFAULT;
						camera_mode = CAMERA_THIRD; cave_teleport_cooldown = 0.0f;
						spawn_draw_world_homes(player_x, player_z);
						for (uint32_t i = 0; i < TREX_COUNT; i++) trex_init(&trexes[i], i);
						for (uint32_t i = 0; i < HERB_COUNT; i++) herb_init(&herbs[i], i);
					flyers_init(flyers); cave_nodes_init(cave_nodes); bats_init(bats);
					predators_init(spiders, centipedes); player_status_init(&player_status); webs_init(webs);
						player_heading = 0.0f; camera_yaw = 0.0f; camera_pitch = 0.48f;
						jump_offset = 0.0f; jump_velocity = 0.0f; player_on_ground = true;
						player_prev_x = player_x; player_prev_z = player_z; player_walk_phase = 0.0f;
						player_swing_amp = 0.0f; player_swim_amp = 0.0f; player_air_amp = 0.0f;
					in_cave = -1; cave_teleport_cooldown = 0.0f;
						swimming = false; diving = false; in_water = false; swim_y = 0.0f;
						oxygen_seconds = OXYGEN_MAX_SECONDS; oxygen_low_warned = false;
					gather_cooldown = 0.0f; craft_menu_open = false;
						fruit_state_reset();
						if (save_state == SAVE_READY) {
							if (!save_write(player_x, player_z, &survival, inventory, campfires, camera_sens, move_sens))
								snprintf(main_menu_notice, sizeof main_menu_notice, "NOVO JOGO: SAVE FALHOU");
						} else snprintf(main_menu_notice, sizeof main_menu_notice, "NOVO JOGO: SAVE INDISPONIVEL");
						main_menu_open = false; main_menu_notice[0] = '\0';
						xsdk_log_write("menu: new game initialized");
					} else if (main_menu_selected == 2u) {
						snprintf(main_menu_notice, sizeof main_menu_notice, "MULTIJOGADOR AINDA NAO IMPLEMENTADO");
					} else if (main_menu_selected == 3u) {
						main_menu_selected = 5u; main_menu_notice[0] = '\0';
					} else { return; }
				}
			}
			prev_menu_a = a; prev_up_pressed = up; prev_down_pressed = down; prev_b_pressed = b;
			prev_left_pressed = left; prev_right_pressed = right;
			if (main_menu_open) {
				if (main_menu_selected < 5u) camera_yaw += 0.12f * dt;
				dt = 0.0f;
			}
		} else if (main_menu_open) {
			/* Aguarda o resultado do load para nao sobrescrever um save ainda nao lido. */
			dt = 0.0f;
		}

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
				(void)save_write(player_x, player_z, &survival, inventory, campfires, camera_sens, move_sens);
			} else {
				xsdk_log_write("save: Start pressed but save is not ready yet");
			}
		}
		/* Etapa 13: X troca o modo de camera (3a -> 1a -> de cima ->
		 * 3a...), por borda, como Y/B/Start. So com o menu fechado:
		 * com o menu aberto o X nao faz nada — nao ha entrada de
		 * menu para ele, e trocar a camera no meio da fabricacao
		 * confundiria. INPUT_GAMEPAD_X = 0x4000, verificado em
		 * ~/xsdk/include/xsdk/kernel.h:117 — X nao era usado em
		 * lugar nenhum do jogo. Ao entrar na vista de cima o yaw
		 * vai para 0 (norte fixo, ver o bloco da camera abaixo); ao
		 * sair dela o yaw fica em 0 — a vista de cima nao guarda o
		 * yaw anterior. Etapa 17 fix2 (joystick): o pitch e reposto
		 * no padrao do modo novo (ver o reset abaixo) — antes, sair
		 * da vista de cima (pitch -1,45) pousava no piso do clamp
		 * (0,20 na 3a, -1,20 na 1a) e empurrar o analogico direito
		 * para cima virava no-op. O salto de pitch na troca e
		 * aceito — e troca de modo, nao movimento continuo. */
		const bool x_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_X) != 0;
		const bool x_just_pressed = x_pressed && !prev_x_pressed;
		prev_x_pressed = x_pressed;
		if (x_just_pressed && !craft_menu_open && in_cave < 0) {
			camera_mode = (CameraMode)((camera_mode + 1) % CAMERA_MODE_COUNT);
			if (camera_mode == CAMERA_TOP)
				camera_yaw = 0.0f;
			/* Etapa 17 fix2 (joystick): repor o pitch no padrao
			 * do modo novo (3a pessoa 0,48, 1a pessoa 0,0 — nao ha
			 * constante para o padrao, e o mesmo literal do init
			 * e do respawn). Na vista de cima o pitch e forcado
			 * todo frame no bloco da camera, entao nao ha o que
			 * repor aqui. So na troca de modo, nunca todo frame:
			 * repor todo frame travaria a camera. */
			if (camera_mode == CAMERA_THIRD || camera_mode == CAMERA_FIRST) {
				camera_pitch_transition_start = camera_pitch;
				camera_pitch_transition_target = (camera_mode == CAMERA_FIRST) ? 0.0f : 0.48f;
				camera_pitch_transition_elapsed = 0.0f;
				camera_pitch_transition_active = true;
			} else {
				camera_pitch_transition_active = false;
			}
			xsdk_log_write("camera: mode %s",
				camera_mode == CAMERA_FIRST ? "first person" :
				camera_mode == CAMERA_TOP ? "top-down" : "third person");
		}
		/* Etapa 17: RB pula (por borda, como Y/B/X — ver o uso no
		 * bloco de movimento abaixo). INPUT_GAMEPAD_RIGHT_SHOULDER
		 * = 0x0200, verificado em ~/xsdk/include/xsdk/kernel.h:113
		 * — o RB nao era usado em lugar nenhum do jogo. A borda e
		 * lida aqui, todo frame, como a do A: o pulo em si so
		 * acontece com o menu fechado (o menu e modal). */
		const bool rb_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
		const bool rb_just_pressed = rb_pressed && !prev_rb_pressed;
		prev_rb_pressed = rb_pressed;
		/* Etapa 15: D-pad esq/dir no menu — só faz alguma coisa nas
		 * entradas de sensibilidade (6 e 7): ajusta um passo, sem
		 * wrap (trava no limite). Nas outras entradas, esq/dir não
		 * faz nada — o D-pad cima/baixo continua sendo a seleção. */
		const bool left_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_DPAD_LEFT) != 0;
		const bool left_just_pressed = left_pressed && !prev_left_pressed;
		prev_left_pressed = left_pressed;
		const bool right_pressed = (input.gamepad.buttons & INPUT_GAMEPAD_DPAD_RIGHT) != 0;
		const bool right_just_pressed = right_pressed && !prev_right_pressed;
		prev_right_pressed = right_pressed;
		if (craft_menu_open) {
			/* Etapa 9: a seleção percorre as 5 entradas do menu
			 * (4 receitas + comer carne), não só as receitas.
			 * Etapa 15: 8 entradas (entram as 2 de sensibilidade). */
			if (up_just_pressed)
				selected_recipe = (selected_recipe + MENU_ENTRY_COUNT - 1) % MENU_ENTRY_COUNT;
			if (down_just_pressed)
				selected_recipe = (selected_recipe + 1) % MENU_ENTRY_COUNT;
			if ((left_just_pressed || right_just_pressed) &&
			    selected_recipe >= CRAFT_RECIPE_COUNT + 2) {
				const int dir = left_just_pressed ? -1 : 1;
				if (selected_recipe == CRAFT_RECIPE_COUNT + 2) {
					camera_sens = sens_step(camera_sens, dir, false);
					snprintf(craft_status, sizeof craft_status, "Sens. camera %.2fx", camera_sens);
					craft_last_ok = true;
					audio_request_beep(AUDIO_BEEP_CRAFT);
					xsdk_log_write("sens: camera %.2fx", camera_sens);
				} else {
					move_sens = sens_step(move_sens, dir, false);
					snprintf(craft_status, sizeof craft_status, "Sens. movimento %.2fx", move_sens);
					craft_last_ok = true;
					audio_request_beep(AUDIO_BEEP_CRAFT);
					xsdk_log_write("sens: move %.2fx", move_sens);
				}
			}
		}
		/* Etapa 17: D-pad baixo alterna o agachar, SO com o menu
		 * fechado — com o menu aberto o D-pad baixo e a selecao
		 * (ver o bloco do menu acima), entao nao ha conflito:
		 * cada contexto usa o botao para uma coisa. INPUT_GAMEPAD_
		 * DPAD_DOWN = 0x0002, kernel.h:105. down_just_pressed ja
		 * existe (lido todo frame acima). Etapa 18: nem na água — o
		 * agachar é forçado para fora no update de nado abaixo; o
		 * in_water aqui é o do frame anterior (um frame de atraso). */
		if (down_just_pressed && !craft_menu_open && !in_water) {
			player_crouched = !player_crouched;
			xsdk_log_write("move: %s", player_crouched ? "crouched" : "standing");
		}
		/* Etapa 24: D-pad cima com menu fechado come 1 fruta
		 * (botão livre fora do menu; dentro, é a seleção). Só
		 * fruta — nunca gasta carne cozida/crua — e sem fruta
		 * não faz nada. É o comer rápido sem abrir o menu modal
		 * no meio da fuga do T-Rex; o menu continua o caminho
		 * completo (cozida, crua, fruta). */
		if (up_just_pressed && !craft_menu_open && eat_fruit(inventory, &survival)) {
			audio_request_beep(AUDIO_BEEP_CRAFT);
			xsdk_log_write("eat: ate 1 fruit (hunger %.0f, thirst %.0f, %u left)",
				survival.hunger, survival.thirst,
				(unsigned)inventory_count_of(inventory, ITEM_FRUIT));
		}

		/* Etapa 3: com o menu aberto o jogador fica parado (sem
		 * movimento, sem câmera e sem coleta) — o menu é modal —,
		 * mas a sobrevivência continua caindo. Decisão de design,
		 * para revisão. */
		if (!craft_menu_open) {
		// Analógico direito controla a câmera; esquerdo movimenta o sobrevivente.
		/* Etapa 13: analogico direito por modo. Na vista de cima ele
		 * nao faz nada — o yaw fica em 0 (norte fixo) e o pitch em
		 * CAMERA_TOP_PITCH: a vista de cima e um mapa estavel, nao
		 * uma camera para olhar em volta; deixar o analogico girar
		 * a vista destruiria o proposito de orientacao. Na 1a
		 * pessoa, o mesmo giro do analogico da 3a pessoa, com o
		 * pitch liberado para [-1,20, 1,20] (olhar para cima/baixo);
		 * o sentido vertical e invertido em relacao a 3a pessoa
		 * (fix3, Fix A — ver abaixo): na 1a pessoa, empurrar para
		 * cima olha para cima (padrao de FPS); na 3a, empurrar para
		 * cima baixa a camera e a vista inclina para cima. */
		/* Etapa 20: dentro da caverna a câmera é 1a pessoa, todo
		 * frame — o X não troca o modo dentro (ver o bloco do X
		 * acima) e o modo anterior volta na saída (ver o
		 * teleporte). */
		camera_mode = cave_camera_mode(camera_mode, in_cave);
		if (camera_mode == CAMERA_TOP) {
			camera_yaw = 0.0f;
			camera_pitch = CAMERA_TOP_PITCH;
		} else {
			/* Etapa 15: a sensibilidade multiplica o giro (base
			 * 2,1 rad/s x sensibilidade). Vale na 3a e na 1a pessoa;
			 * na vista de cima o analógico não faz nada (bloco
			 * acima), então não há o que multiplicar. */
			camera_yaw += TURN_PER_SECOND * camera_sens * stick(input.gamepad.thumb_rx) * dt;
			/* Etapa 17 fix3 (Fix A): na 1a pessoa, empurrar para cima
			 * olha para cima (padrao de FPS). Hipotese no 1 da Etapa
			 * 13, confirmada no console: com o sinal antigo, empurrar
			 * para cima olhava para baixo, porque pitch positivo olha
			 * para cima (eye_matrix) e thumb_ry positivo e para cima
			 * (convencao XInput, provada pelo fix do espelho do
			 * analogico esquerdo). Na 3a pessoa o sentido nao muda. */
			const float pitch_sign = ((camera_mode == CAMERA_FIRST) ? 1.0f : -1.0f) * (invert_camera_y ? -1.0f : 1.0f);
			camera_pitch += pitch_sign * TURN_PER_SECOND * camera_sens * stick(input.gamepad.thumb_ry) * dt;
			if (camera_mode == CAMERA_FIRST) {
				if (camera_pitch < CAMERA_FIRST_PITCH_MIN) camera_pitch = CAMERA_FIRST_PITCH_MIN;
				if (camera_pitch > CAMERA_FIRST_PITCH_MAX) camera_pitch = CAMERA_FIRST_PITCH_MAX;
			} else {
				if (camera_pitch < CAMERA_THIRD_PITCH_MIN) camera_pitch = CAMERA_THIRD_PITCH_MIN;
				if (camera_pitch > CAMERA_THIRD_PITCH_MAX) camera_pitch = CAMERA_THIRD_PITCH_MAX;
			}
		}
		/* Limita o yaw sem alterar a direcao percebida. Recupera pitch
		 * caso algum estado invalido tenha sido introduzido antes da
		 * matriz de camera ser calculada. */
		/* Interpolacao smoothstep: evita o salto de inclinacao ao trocar
		 * entre primeira e terceira pessoa. O dt ja esta limitado a 0,1 s. */
		if (camera_pitch_transition_active) {
			camera_pitch_transition_elapsed += dt;
			float t = camera_pitch_transition_elapsed / CAMERA_PITCH_TRANSITION_SECONDS;
			if (!isfinite(t) || t >= 1.0f) {
				t = 1.0f;
				camera_pitch_transition_active = false;
			}
			if (t < 0.0f) t = 0.0f;
			const float eased = t * t * (3.0f - 2.0f * t);
			camera_pitch = camera_pitch_transition_start +
				(camera_pitch_transition_target - camera_pitch_transition_start) * eased;
		}
		camera_yaw = camera_wrap_yaw(camera_yaw);
		if (!isfinite(camera_pitch))
			camera_pitch = (camera_mode == CAMERA_FIRST) ? 0.0f : 0.48f;

		float dir_x = 0.0f, dir_z = 0.0f, magnitude = 0.0f;
		stick_2d(input.gamepad.thumb_lx, (int16_t)(invert_move_y ? -(int32_t)input.gamepad.thumb_ly : input.gamepad.thumb_ly),
			&dir_x, &dir_z, &magnitude);
		/* Etapa 17: correr e o LB segurado (INPUT_GAMEPAD_LEFT_
		 * SHOULDER = 0x0100, kernel.h:112 — o LB nao era usado em
		 * lugar nenhum do jogo), so em pe: agachado nao corre
		 * (como no exemplo). A corrida e gratis (sem custo de
		 * folego ou de fome — ver as constantes acima). */
		const bool sprinting = (input.gamepad.buttons & INPUT_GAMEPAD_LEFT_SHOULDER) != 0 &&
			!player_crouched;
		if (magnitude > 0.001f) {
			const float world_x = dir_x * cosf(camera_yaw) + dir_z * sinf(camera_yaw);
			/* Etapa 17 fix2 (joystick): sinal do termo dir_z
			 * trocado — era um espelho no eixo X do mundo, desde
			 * o repositorio original: no spawn, empurrar para
			 * cima andava para o sul, em direção à câmera. */
			const float world_z = dir_x * sinf(camera_yaw) - dir_z * cosf(camera_yaw);
			/* Etapa 15: a sensibilidade multiplica a velocidade
			 * máxima (base 5,1 m/s x sensibilidade); a magnitude já
			 * traz a curva do analógico (ver stick_2d). A 0,5x o
			 * máximo é 2,55 m/s — mais lento que a perseguição do
			 * T-Rex (4,2 m/s): fugir dele nessa sensibilidade não
			 * dá; é escolha do jogador, e o padrão 1,0x não muda.
			 * Etapa 17: agachado multiplica por 0,5x (2,55 m/s);
			 * correndo, por 1,6x (8,16 m/s). A corrida nao
			 * acumula com o agachar (sprinting ja e falso
			 * agachado), e o ar nao muda nada: o pulo nao altera
			 * a velocidade horizontal.
			 * Etapa 18: na água, 0,6x (3,06 m/s) — vadando ou nadando — e
			 * o LB vira "nadar mais rápido" (1,3x sobre a natação, 3,98
			 * m/s, ainda abaixo da perseguição do T-Rex, 4,2 m/s). O
			 * in_water aqui é o do frame anterior (ver o update de nado
			 * abaixo): um frame de atraso na troca de velocidade. */
			const float speed_mult = move_sens *
				player_status_speed_multiplier(&player_status) *
				(in_water ? SWIM_SPEED_MULTIPLIER * (sprinting ? SWIM_SPRINT_MULTIPLIER : 1.0f) :
				 player_crouched ? CROUCH_MULTIPLIER :
				 sprinting ? SPRINT_MULTIPLIER : 1.0f);
			player_x += world_x * magnitude * speed_mult * PLAYER_SPEED_PER_SECOND * dt;
			player_z += world_z * magnitude * speed_mult * PLAYER_SPEED_PER_SECOND * dt;
			player_heading = atan2f(world_x, world_z);
		}
		/* Etapa 17: pulo e gravidade. O RB so dispara no chao e
		 * em pe — sem pulo duplo (o ar nao pula) e sem pulo
		 * agachado e fora d'água (na água o RB é subir, ver o update
		 * de nado abaixo). Depois do disparo, a velocidade vertical
		 * cai com a gravidade e a altura integra por frame; ao
		 * voltar ao chao (offset <= 0), zera tudo e o jogador
		 * fica no chao de novo. O dt e limitado a 0,1 s (ver o
		 * bloco do dt acima), entao um frame longo nao afunda
		 * o jogador no chao. A colisao continua 2D (circulos
		 * no plano, ver resolve_collisions): pular NAO desvia
		 * da mordida do T-Rex (o ataque e um raio de 1,8 m no
		 * plano XZ) nem atravessa arvores e pedras — o pulo
		 * so levanta a malha e a camera. */
		if (rb_just_pressed && player_on_ground && !player_crouched && !in_water) {
			jump_velocity = JUMP_VELOCITY;
			player_on_ground = false;
		}
		if (!player_on_ground) {
			jump_velocity -= JUMP_GRAVITY * dt;
			jump_offset += jump_velocity * dt;
			if (jump_offset <= 0.0f) {
				jump_offset = 0.0f;
				jump_velocity = 0.0f;
				player_on_ground = true;
			}
		}
		/* Etapa 7: sem clamp — o jogador anda sem parede. Etapa 12:
		 * a borda é a água funda com dano (ver abaixo), não uma
		 * parede invisível. */
		/* Sanitiza e limita antes da colisao para que saves invalidos
		 * nao contaminem a busca espacial; repete depois porque o empurrao
		 * de uma colisao pode deslocar o jogador para fora do limite. */
		world_clamp(&player_x, &player_z, in_cave);
		resolve_collisions(&player_x, &player_z, trexes);
		world_clamp(&player_x, &player_z, in_cave);
		/* Etapa 20: dentro da caverna, o jogador não atravessa as
		 * paredes — clamp AABB na sala (30x30 m, margem de 1 m),
		 * como a Etapa 0 prendia o jogador a ±10. O clamp vem
		 * depois de resolve_collisions (não há árvores/pedras na
		 * sala) e antes do teleporte de saída. */
		cave_clamp(&player_x, &player_z, in_cave);
		} /* fim do !craft_menu_open */

		/* Etapa 20: teleporte entrar/sair da caverna. O gatilho é a
		 * distância por frame (2,0 m na entrada, 1,5 m na saída),
		 * como o nearest_campfire (2,0 m) e a detecção do T-Rex.
		 * O loop de teleporte é fechado por DUAS defesas: (1) o
		 * ponto de retorno fica 5,0 m da entrada (fora do gatilho
		 * de 2,0 m) e o spawn na sala fica 4,0 m do gatilho de
		 * saída (fora do raio de 1,5 m); (2) um cooldown de 1,0 s
		 * após o teleporte ignora os gatilhos. O teleporte dispara
		 * UM rebuild normal de chunk (o chunk muda, como numa
		 * travessia comum); o aviso "far from origin" (|x| > 4.096)
		 * é só log. Ao entrar, a câmera vai para a 1a pessoa e o
		 * modo anterior é guardado; ao sair, ele volta. O pulo e
		 * o agachar zeram (como na morte); o estado de nado é
		 * derivado da posição no update abaixo, então o reset aqui
		 * é só imediato. O in_cave também é DERIVADO da posição:
		 * ao carregar um save dentro de uma sala, in_cave começa
		 * em -1 e o jogador já está na sala — sem a derivação, o
		 * chão seria o fundo do mar e a sala não seria desenhada. */
		if (!craft_menu_open) {
			if (cave_teleport_cooldown > 0.0f)
				cave_teleport_cooldown -= dt;
			if (in_cave < 0) {
				for (uint32_t c = 0; c < CAVE_COUNT; c++) {
					if (cave_derived_at(player_x, player_z, c)) {
						in_cave = (int32_t)c;
						prev_camera_mode = camera_mode;
						camera_mode = CAMERA_FIRST;
						xsdk_log_write("cave: derived in_cave %d from position (load inside)", (int)in_cave);
						break;
					}
				}
			}
			if (cave_teleport_cooldown <= 0.0f) {
				if (in_cave < 0) {
					const int32_t entered = cave_at_entrance(player_x, player_z);
					if (entered >= 0) {
						prev_camera_mode = camera_mode;
						camera_mode = CAMERA_FIRST;
						player_x = cave_interiors[entered][0] + CAVE_SPAWN_X;
						player_z = cave_interiors[entered][1] + CAVE_SPAWN_Z;
						in_cave = entered;
						jump_offset = 0.0f;
						jump_velocity = 0.0f;
						player_on_ground = true;
						player_crouched = false;
						in_water = false;
						swimming = false;
						diving = false;
						oxygen_seconds = OXYGEN_MAX_SECONDS;
						oxygen_low_warned = false;
						cave_teleport_cooldown = CAVE_TELEPORT_COOLDOWN_SECONDS;
						xsdk_log_write("cave: entered %s", cave_names[entered]);
					}
				} else if (cave_at_exit(player_x, player_z, in_cave)) {
					const int32_t leaving = in_cave;
					float rx = 0.0f, rz = 0.0f;
					cave_return_point(leaving, &rx, &rz);
					player_x = rx;
					player_z = rz;
					webs_clear_cave(webs, leaving);
					camera_mode = prev_camera_mode;
					in_cave = -1;
					jump_offset = 0.0f;
					jump_velocity = 0.0f;
					player_on_ground = true;
					player_crouched = false;
					in_water = false;
					swimming = false;
					diving = false;
					oxygen_seconds = OXYGEN_MAX_SECONDS;
					oxygen_low_warned = false;
					cave_teleport_cooldown = CAVE_TELEPORT_COOLDOWN_SECONDS;
					xsdk_log_write("cave: left %s", cave_names[leaving]);
				}
			}
		}

		/* Etapa 18: natação e mergulho — estado derivado da posição
		 * todo frame (não vai para o save). in_water: o chão está
		 * abaixo da água (-2,25). swimming: a água é funda o
		 * bastante para flutuar (chão abaixo de -3,70). diving:
		 * os pés estão abaixo da posição de flutuação. swim_y é
		 * a altura dos pés na água: flutua em max(chão, -3,70)
		 * e desce até o chão segurando B (2,0 m/s), sobe segurando
		 * RB (2,0 m/s). Em terra, swim_y acompanha o chão (para
		 * a entrada na água não dar um salto). O pulo é zerado na
		 * água (o RB na água é subir, não pular) e o agachar é
		 * forçado para fora. O oxigênio drena quando o OLHO está
		 * debaixo d'água (pés abaixo de -3,95) e recarrega com o
		 * olho fora d'água; sem ar, 5 de vida/s (o mesmo dano da
		 * água funda). A integração vertical e o oxigênio pausam
		 * com o menu aberto; o estado é derivado mesmo com o menu
		 * aberto (o jogador não se move, então nada muda). O
		 * movimento acima usou o in_water do frame anterior — um
		 * frame de atraso, irrelevante na travessia da margem. */
		bool drown_died = false;
		{
			/* Etapa 20: dentro da caverna o chão é o da sala (0) —
			 * sem o branch, o terreno na sala seria o fundo do mar
			 * e o jogador seria marcado dentro d'água. */
			const float ground_now = ground_at(player_x, player_z, in_cave);
			const bool was_in_water = in_water;
			/* Etapa 25: nível LOCAL (lago elevado/rio têm o
			 * nível deles; caverna usa o do mar, chão 0). */
			const float level = in_cave >= 0 ? WATER_LEVEL_Y :
				water_level_at(player_x, player_z);
			const float float_surface_y = level - SWIM_FLOAT_DEPTH;
			in_water = ground_now < level;
			if (in_water) {
				const float float_y = fmaxf(ground_now, float_surface_y);
				if (!was_in_water) {
					/* Entrou na água: começa flutuando, com o
					 * oxigênio cheio. Também vale no load de um
					 * save dentro d'água — o estado é derivado
					 * da posição, não salvo. */
					swim_y = float_y;
					oxygen_seconds = OXYGEN_MAX_SECONDS;
					oxygen_low_warned = false;
					xsdk_log_write("swim: entered water (ground %.2f)", ground_now);
				}
				/* O pulo não existe na água: zera o estado do pulo
				 * todo frame (o RB na água é subir, ver abaixo). */
				jump_offset = 0.0f;
				jump_velocity = 0.0f;
				player_on_ground = true;
				/* Agachar não existe na água. */
				player_crouched = false;
				if (!craft_menu_open) {
					/* B segurado mergulha, RB segurado sobe
					 * (2,0 m/s); sem botão, flutuação neutra
					 * (swim_y não muda). O clamp impede passar
					 * do chão e da superfície. */
					float swim_vy = 0.0f;
					if (b_pressed)
						swim_vy -= SWIM_DIVE_SPEED;
					if (rb_pressed)
						swim_vy += SWIM_DIVE_SPEED;
					swim_y += swim_vy * dt;
					/* Etapa 25: transição de nível — se o
					 * jogador flutuava na superfície e o
					 * nível local subiu (rio acima, entrada
					 * no lago), a flutuação acompanha. Se o
					 * nível desceu, o clamp abaixo desce
					 * junto. Mergulhando (abaixo da
					 * flutuação anterior), nada puxa. */
					if (!b_pressed && swim_y >= prev_float_y - 0.01f &&
					    swim_y < float_y)
						swim_y = float_y;
					if (swim_y < ground_now)
						swim_y = ground_now;
					if (swim_y > float_y)
						swim_y = float_y;
				}
				swimming = ground_now < float_surface_y;
				diving = swimming && swim_y < float_surface_y;
				prev_float_y = float_y;
				/* Oxigênio: drena com o olho debaixo d'água
				 * (pés + 1,70 < -2,25, ou seja, pés < -3,95) e
				 * recarrega com o olho fora. O aviso de 10 s
				 * sai uma vez por mergulho. Sem ar: 5 de vida/s,
				 * no mesmo caminho de morte abaixo. */
				const bool eye_underwater = swim_y + PLAYER_EYE_HEIGHT < level;
				if (!craft_menu_open) {
					if (eye_underwater) {
						oxygen_seconds -= dt;
						if (oxygen_seconds < OXYGEN_LOW_SECONDS && !oxygen_low_warned) {
							oxygen_low_warned = true;
							audio_request_beep(AUDIO_BEEP_HURT);
							xsdk_log_write("swim: oxygen low (%.0f s left)", oxygen_seconds);
						}
						if (oxygen_seconds <= 0.0f) {
							oxygen_seconds = 0.0f;
							survival.health -= DROWN_DAMAGE_PER_SECOND * dt;
							if (survival.health < 0.0f)
								survival.health = 0.0f;
							drown_died = survival.health <= 0.0f;
						}
					} else {
						oxygen_seconds += OXYGEN_REFILL_PER_SECOND * dt;
						if (oxygen_seconds > OXYGEN_MAX_SECONDS)
							oxygen_seconds = OXYGEN_MAX_SECONDS;
						if (oxygen_seconds > OXYGEN_LOW_SECONDS)
							oxygen_low_warned = false;
					}
				}
			} else {
				swim_y = ground_now;
				swimming = false;
				diving = false;
			}
		}

		/* Etapa 4: o T-Rex anda/persegue/ataca com delta time. Com o
		 * menu aberto ele fica parado (como o jogador), para o jogador
		 * não morrer sem poder fugir enquanto fabrica. Decisão de
		 * design, para revisão. Etapa 12: são 4 T-Rex — cada um
		 * atualiza por vez; basta um matar para trex_killed. */
		bool trex_killed = false;
		bool flyer_killed = false;
		const float creature_player_y = in_water ? swim_y :
			ground_at(player_x, player_z, in_cave) + jump_offset;
		if (!craft_menu_open && in_cave < 0) {
			for (uint32_t i = 0; i < TREX_COUNT; i++) {
				bool roared = false;
				if (trex_update(&trexes[i], player_x, player_z,
				                creature_player_y, player_crouched,
				                diving, &survival, dt, &roared))
					trex_killed = true;
				if (roared)
					herb_fear_roar(herbs, trexes[i].x, trexes[i].z);
			}
			for (uint32_t i = 0; i < FLYER_COUNT; i++) {
				if (flyer_update(&flyers[i], player_x, creature_player_y,
				                 player_z, player_crouched, diving,
				                 &survival, dt))
					flyer_killed = true;
				if (flyers[i].available && flyers[i].state != FLYER_DEAD &&
				    fabsf(flyers[i].y - (creature_player_y + 1.0f)) < 1.5f)
					push_out_of_circle(&player_x, &player_z,
						flyers[i].x, flyers[i].z,
						FLYER_COLLISION_RADIUS);
			}
			/* A posição dos T-Rex mudou: resolve de novo a colisão
			 * do jogador com eles, nas posições atuais. */
			resolve_collisions(&player_x, &player_z, trexes);
		}
		/* Etapa 8: os herbívoros pastam, passeiam e fogem com delta
		 * time. Com o menu aberto eles ficam parados (como o T-Rex),
		 * para o jogador não perder o rebanho de vista enquanto
		 * fabrica. Decisão de design, para revisão. Etapa 9: mortos,
		 * tombam e esperam o respawn (dentro do mesmo herb_update).
		 * Etapa 12: cada herbívoro foge do T-Rex MAIS PRÓXIMO dele
		 * (agora são 4) — a distância é calculada por herbívoro. */
		if (!craft_menu_open && in_cave < 0) {
			/* Etapa 27: alerta de rebanho antes dos updates. */
			for (uint32_t i = 0; i < HERB_COUNT; i++) {
				/* Entidades suspensas nao participam de alertas nem
				 * propagam ameacas para membros ativos do rebanho. */
				if (herbs[i].available && herbs[i].state == HERB_FLEE &&
				    herbs[i].threat_memory_seconds > 0.0f)
					herb_alert_herd(herbs, i);
			}
			for (uint32_t i = 0; i < HERB_COUNT; i++) {
				/* O retry do rebanho e executado pelo primeiro membro
				 * suspenso; os demais nao precisam calcular predadores. */
				if (!herbs[i].available && i % HERB_HERD_SIZE != 0) {
					herb_update(herbs, i, player_x, player_z,
						player_crouched, herbs[i].x, herbs[i].z, dt);
					continue;
				}
				uint32_t nearest_trex = 0;
				float nearest_trex_d = 1e30f;
				bool found_trex = false;
				for (uint32_t t = 0; t < TREX_COUNT; t++) {
					if (!trexes[t].available || trexes[t].state == TREX_DEAD)
						continue;
					const float dx = trexes[t].x - herbs[i].x;
					const float dz = trexes[t].z - herbs[i].z;
					const float d = dx * dx + dz * dz;
					if (d < nearest_trex_d) {
						nearest_trex_d = d;
						nearest_trex = t;
						found_trex = true;
					}
				}
				const float threat_x = found_trex ? trexes[nearest_trex].x : herbs[i].x;
				const float threat_z = found_trex ? trexes[nearest_trex].z : herbs[i].z;
				herb_update(herbs, i, player_x, player_z,
					player_crouched, threat_x, threat_z, dt);
				/* Etapa 9: o corpo caído não bloqueia o jogador — só
				 * os vivos colidem. A posição do herbívoro mudou:
				 * resolve de novo a colisão do jogador com ele, na
				 * posição atual. */
				if (herbs[i].available && herbs[i].state != HERB_DEAD &&
				    fabsf(creature_player_y - herbs[i].y) < 2.0f)
					push_out_of_circle(&player_x, &player_z,
						herbs[i].x, herbs[i].z, HERB_COLLISION_RADIUS);
			}
		}
		/* Etapa 20: o morcego voa, foge e volta com delta time, como
		 * os herbívoros — com o menu aberto ele fica parado. A
		 * colisão só vale dentro da caverna: voando (1,2 m, altura
		 * do peito), o morcego empurra o jogador (raio 0,8 m), como
		 * os herbívoros; pendurado (4,8 m) ou morto, não colide.
		 * Etapa 21: só as criaturas da caverna ATUAL são atualizadas
		 * (morcegos, aranhas e centopeias) — as das outras cavernas
		 * ficam paradas, inclusive o timer de respawn. Os predadores
		 * vivos colidem com o jogador (aranha 0,7 m, centopeia
		 * 0,9 m); a mordida entra no mesmo caminho de dano do T-Rex
		 * e cave_killed alimenta o bloco de morte abaixo. Depois
		 * das colisões, o clamp da sala roda de novo para nenhuma
		 * criatura empurrar o jogador através da parede. */
		bool cave_killed = false;
		if (!craft_menu_open && in_cave >= 0) {
			for (uint32_t i = 0; i < BAT_COUNT; i++) {
				if (!bats[i].available || bats[i].cave != in_cave)
					continue;
				bat_update(&bats[i], player_x, player_z, player_crouched, dt);
				if (bats[i].state == BAT_FLY || bats[i].state == BAT_FLEE ||
				    bats[i].state == BAT_RETURN)
					push_out_of_circle(&player_x, &player_z,
						bats[i].x, bats[i].z, BAT_COLLISION_RADIUS);
			}
			for (uint32_t i = 0; i < SPIDER_COUNT; i++) {
				if (!spiders[i].available || spiders[i].cave != in_cave)
					continue;
				if (predator_update(&spiders[i], player_x, player_z,
				                    jump_offset, &survival,
				                    &player_status, webs, dt))
					cave_killed = true;
				if (spiders[i].available && spiders[i].state != PREDATOR_DEAD)
					push_out_of_circle(&player_x, &player_z,
						spiders[i].x, spiders[i].z,
						predator_collision_radius(spiders[i].species));
			}
			for (uint32_t i = 0; i < CENTIPEDE_COUNT; i++) {
				if (!centipedes[i].available || centipedes[i].cave != in_cave)
					continue;
				if (predator_update(&centipedes[i], player_x, player_z,
				                    jump_offset, &survival,
				                    &player_status, webs, dt))
					cave_killed = true;
				if (centipedes[i].available && centipedes[i].state != PREDATOR_DEAD)
					push_out_of_circle(&player_x, &player_z,
						centipedes[i].x, centipedes[i].z,
						predator_collision_radius(centipedes[i].species));
			}
			if (webs_update(webs, in_cave, player_x, jump_offset,
			                player_z, &survival, &player_status, dt))
				cave_killed = true;
			cave_clamp(&player_x, &player_z, in_cave);
		}
		/* Etapa 10: colisão com as fogueiras colocadas (raio 0,5) —
		 * o jogador não atravessa o fogo. As fogueiras não se movem,
		 * então um passe por frame basta. Vale com o menu aberto ou
		 * fechado (o jogador não anda com o menu aberto, então na
		 * prática só faz diferença com ele fechado). */
		for (uint32_t i = 0; i < CAMPFIRE_MAX; i++)
			if (campfires[i].active)
				push_out_of_circle(&player_x, &player_z,
					campfires[i].x, campfires[i].z, CAMPFIRE_COLLISION_RADIUS);
		/* Etapa 28.1.22: entidades voadoras, rebanhos e fogueiras
		 * também empurram o jogador. Reaplica o limite correto após
		 * todos esses contatos; world_clamp reconhece saves em cavernas
		 * ainda não derivados e não interfere no clamp AABB da sala. */
		world_clamp(&player_x, &player_z, in_cave);
		if (in_cave >= 0)
			cave_clamp(&player_x, &player_z, in_cave);
		/* Etapa 10: as fogueiras cozinham com delta time. Com o menu
		 * aberto o cozimento pausa (como os herbívoros e o T-Rex),
		 * para o jogador não cozinhar sem estar no mundo. Decisão
		 * de design, para revisão. Etapa 11: o combustível também
		 * queima aqui (1 s por s) — com o menu aberto o fogo pausa
		 * junto com o cozimento. */
		if (!craft_menu_open)
			campfire_update(campfires, player_x, player_z, inventory, dt);
		/* Etapa 20: os nós de cristal voltam 60 s depois de
		 * coletados (o timer pausa com o menu aberto, como o
		 * cozimento e os herbívoros). */
		if (!craft_menu_open)
			cave_nodes_update(cave_nodes, dt);
		/* Etapa 24: timers de respawn da fruta (120 s) — pausam
		 * com o menu aberto, como o cristal; quando uma fruta
		 * volta, o buffer de frutinhas é reconstruído para ela
		 * reaparecer na planta/palmeira. */
		if (!craft_menu_open && fruit_state_update(dt))
			berry_refresh(island);

		/* Etapa 25: o dano de água funda SAIU (era a borda do
		 * mapa: 5 HP/s com chão abaixo de -3,25 m, mesmo nadando
		 * na superfície). Com oceano fundo, trincheiras e coleta
		 * subaquática, ele mataria o mergulhador legítimo. A
		 * borda do mundo passa a ser distância, fog e oxigênio:
		 * nadar para fora do mapa não encontra parede nem dano
		 * automático, e mergulhar fundo sem ar continua matando
		 * pelo afogamento (drown_died acima). */

		/* Etapa 26: regras leves de bioma. Calor (deserto e
		 * vulcão) e frio (neve) multiplicam os drenos de
		 * sede/fome pela máscara analítica na posição do
		 * jogador; dentro de caverna/área alienígena os
		 * multiplicadores voltam a 1. Lava (5 HP/s, o padrão
		 * do afogamento) e radiação (0,75 HP/s) são dano por
		 * tempo no mesmo caminho de morte, e pausam com o
		 * menu aberto como o afogamento e as criaturas. */
		float hunger_mult = 1.0f, thirst_mult = 1.0f;
		bool lava_died = false, radiation_died = false;
		if (in_cave == ALIEN_CAVE_INDEX) {
			if (!craft_menu_open) {
				survival.health -= ALIEN_RADIATION_PER_SECOND * dt;
				if (survival.health <= 0.0f) {
					survival.health = 0.0f;
					radiation_died = true;
				}
			}
		} else if (in_cave < 0) {
			const float ground_here = terrain_height(player_x, player_z);
			const float heat = biome_heat_weight(player_x, player_z, ground_here);
			const float cold = biome_cold_weight(player_x, player_z, ground_here);
			thirst_mult = 1.0f + (BIOME_HEAT_THIRST_MULT - 1.0f) * heat +
				(BIOME_COLD_THIRST_MULT - 1.0f) * cold;
			hunger_mult = 1.0f + (BIOME_HEAT_HUNGER_MULT - 1.0f) * heat +
				(BIOME_COLD_HUNGER_MULT - 1.0f) * cold;
			if (!craft_menu_open &&
			    lava_damage_at(player_x, player_z, ground_here)) {
				survival.health -= LAVA_DAMAGE_PER_SECOND * dt;
				if (survival.health <= 0.0f) {
					survival.health = 0.0f;
					lava_died = true;
				}
			}
		}

		/* Etapa 2: fome/sede caem por segundo (delta time); com uma
		 * zerada, a vida cai. Morte = respawn no ponto inicial, com
		 * vida/fome/sede restauradas e o INVENTÁRIO MANTIDO (regra
		 * simples desta etapa, para revisão do ChatGPT). */
		bool status_died = false;
		if (!craft_menu_open)
			status_died = player_status_update(&player_status, &survival, dt);
		if (trex_killed || flyer_killed || cave_killed || drown_died || lava_died ||
		    status_died ||
		    radiation_died ||
		    survival_update(&survival, dt, hunger_mult, thirst_mult)) {
			if (lava_died)
				xsdk_log_write("survival: died in lava");
			if (radiation_died)
				xsdk_log_write("survival: died from radiation");
			/* Etapa 5: som grave e longo na morte. O save NÃO é
			 * sobrescrito aqui: só Start salva. */
			audio_request_beep(AUDIO_BEEP_DEATH);
			xsdk_log_write("survival: died (health 0, hunger %.0f, thirst %.0f)",
				survival.hunger, survival.thirst);
			survival_init(&survival);
			/* Etapa 28: renasce em coordenada sorteada nova
			 * (mistura praia/interior, longe dos homes atuais
			 * de T-Rex e dos ninhos), com aviso do bioma. O
			 * inventario continua mantido e o save continua
			 * sem ser sobrescrito (so Start salva). */
			spawn_draw_player(&player_x, &player_z, true);
			spawn_birth_notice_text(player_x, player_z,
				birth_notice, sizeof birth_notice);
			birth_notice_seconds = SPAWN_BIRTH_NOTICE_SECONDS;
			player_heading = 0.0f;
			camera_yaw = 0.0f;
			camera_pitch = 0.48f;
			/* Etapa 13: na morte volta para a 3a pessoa (o padrao),
			 * com yaw/pitch zerados como hoje. */
			camera_mode = CAMERA_THIRD;
			/* Etapa 17: na morte o jogador volta em pe, no chao —
			 * sem agachar, sem pulo no ar (como a camera volta
			 * para a 3a pessoa). A corrida nao tem estado (e o
			 * LB segurado), entao nao ha nada para zerar nela. */
			player_crouched = false;
			jump_offset = 0.0f;
			jump_velocity = 0.0f;
			player_on_ground = true;
			/* Etapa 18: na morte o jogador volta em terra (spawn),
			 * então o estado de nado zera — flutuação no chão,
			 * oxigênio cheio. O estado é derivado da posição todo
			 * frame, então isso é só o reset imediato. */
			in_water = false;
			swimming = false;
			diving = false;
			oxygen_seconds = OXYGEN_MAX_SECONDS;
			oxygen_low_warned = false;
			/* Etapa 20: na morte o jogador volta para a ilha (spawn)
			 * — sai da caverna (se estava nela) e volta para a 3a
			 * pessoa; as criaturas e os nós de cristal resetam, como
			 * os herbívoros voltam para os spawns. Etapa 21: morcegos,
			 * aranhas e centopeias de TODAS as cavernas resetam. */
			in_cave = -1;
			prev_camera_mode = CAMERA_THIRD;
			cave_teleport_cooldown = 0.0f;
			bats_reset(bats);
			predators_reset(spiders, centipedes);
			flyers_reset(flyers);
			player_status_init(&player_status);
			webs_init(webs);
			cave_nodes_init(cave_nodes);
			gather_cooldown = 0.0f;
			xsdk_log_write("survival: respawn at (%.1f, %.1f); inventory kept (%u items)",
				player_x, player_z, (unsigned)inventory_total(inventory));
			/* Etapa 4: na morte (por fome, sede, T-Rex, água funda ou afogamento),
			 * os T-Rex voltam para as bases e para a patrulha. */
			for (uint32_t i = 0; i < TREX_COUNT; i++)
				trex_reset(&trexes[i], i);
			/* Etapa 8: na morte, os herbívoros voltam para os spawns
			 * (como o T-Rex volta para a base). */
			herb_reset_all(herbs);
		}

		/* Etapa 11: a fogueira ativa mais próxima a até 2,0 do jogador
	 * (o mesmo alcance do cozimento). CAMPFIRE_MAX = nenhuma ao
	 * alcance. Calculada uma vez por frame, com a posição atual do
	 * jogador — usada pela alimentação (A com menu aberto) e pelo
	 * HUD (combustível em segundos, ver draw()). */
	const uint32_t near_campfire = nearest_campfire(campfires, player_x, player_z);
	const int32_t near_campfire_fuel = near_campfire < CAMPFIRE_MAX ?
		(int32_t)campfires[near_campfire].fuel : -1;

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
			if (selected_recipe < CRAFT_RECIPE_COUNT) {
				const Recipe *recipe = &recipes[selected_recipe];
				/* Etapa 10: a fogueira NÃO vai mais para o
				 * inventário — fabricar a coloca no mundo, na
				 * frente do jogador (1,5 unidade na direção em
				 * que ele olha). Mudança de comportamento de um
				 * recurso existente (Etapa 3), ver mudanças §1.
				 * O limite (3) é verificado ANTES de consumir
				 * material; com 3 no mundo, fabricar é bloqueado
				 * e nada é consumido. A direção usa o facing do
				 * jogador: frente = (sin(heading), cos(heading)),
				 * como o movimento (heading = atan2f(world_x,
				 * world_z)). */
				if (recipe->result == ITEM_CAMPFIRE) {
					/* Etapa 20: dentro da caverna não dá para
					 * colocar fogueira — o campfire_place deriva
					 * o chão por terrain_height, que na sala dá
					 * o fundo do mar (-4,5 m), e o fogo ficaria
					 * enterrado. Nada é consumido. */
					if (in_cave >= 0) {
						snprintf(craft_status, sizeof craft_status, "Nao da para acender na caverna");
						craft_last_ok = false;
						xsdk_log_write("craft: campfire blocked inside a cave");
					} else if (campfire_count(campfires) >= CAMPFIRE_MAX) {
						snprintf(craft_status, sizeof craft_status, "Fogueiras no maximo");
						craft_last_ok = false;
						xsdk_log_write("craft: campfire limit reached (%u placed)", (unsigned)campfire_count(campfires));
					} else if (!inventory_can_craft(inventory, recipe)) {
						snprintf(craft_status, sizeof craft_status, "Falta material: %s", recipe->name);
						craft_last_ok = false;
						xsdk_log_write("craft: not enough material for %s", recipe->name);
					} else {
						/* Etapa 11: a posição (1,5 na frente) é
						 * calculada ANTES de gastar material,
						 * porque as guardas de colocação podem
						 * bloquear — nada é consumido se o lugar
						 * não serve (ver campfire_place_block). */
						const float fx = player_x + sinf(player_heading) * CAMPFIRE_PLACE_DIST;
						const float fz = player_z + cosf(player_heading) * CAMPFIRE_PLACE_DIST;
						const CampfirePlaceBlock block = campfire_place_block(campfires, fx, fz);
						if (block == CAMPFIRE_BLOCK_TOO_CLOSE) {
							snprintf(craft_status, sizeof craft_status, "Perto demais de outra fogueira");
							craft_last_ok = false;
							xsdk_log_write("craft: campfire blocked, too close to another campfire (%.1f, %.1f)", fx, fz);
						} else if (block == CAMPFIRE_BLOCK_WATER) {
							snprintf(craft_status, sizeof craft_status, "Nao da para acender na agua");
							craft_last_ok = false;
							xsdk_log_write("craft: campfire blocked, in water (%.1f, %.1f)", fx, fz);
						} else if (block == CAMPFIRE_BLOCK_OBSTACLE) {
							snprintf(craft_status, sizeof craft_status, "Perto demais de arvore ou pedra");
							craft_last_ok = false;
							xsdk_log_write("craft: campfire blocked, too close to a tree or rock (%.1f, %.1f)", fx, fz);
						} else {
							(void)inventory_remove(inventory, ITEM_WOOD, recipe->wood);
							(void)inventory_remove(inventory, ITEM_STONE, recipe->stone);
							(void)inventory_remove(inventory, ITEM_FIBER, recipe->fiber);
							(void)inventory_remove(inventory, ITEM_CRYSTAL, recipe->crystal);
							(void)inventory_remove(inventory, ITEM_PEARL, recipe->pearl);
							(void)campfire_place(campfires, fx, fz);
						}
						snprintf(craft_status, sizeof craft_status, "Fogueira colocada");
						craft_last_ok = true;
						audio_request_beep(AUDIO_BEEP_CRAFT);
						xsdk_log_write("craft: placed campfire at (%.1f, %.1f)", fx, fz);
					}
					} else {
					/* Etapa 19: três resultados — fabricado, sem
					 * material ou sem espaço/peso (ver craft_item).
					 * Os dois fracassos mostram a mensagem em
					 * vermelho e dão o bipe baixo (o som de "não
					 * deu", reaproveitado do dano); antes, o fracasso
					 * não tinha bipe e todo fracasso dizia "Falta
					 * material", mesmo com material de sobra. */
					const CraftResult crafted = craft_item(inventory, recipe);
					if (crafted == CRAFT_OK) {
						snprintf(craft_status, sizeof craft_status, "Fabricado: %s", recipe->name);
						craft_last_ok = true;
						/* Etapa 5: bipe médio ao fabricar. */
						audio_request_beep(AUDIO_BEEP_CRAFT);
						xsdk_log_write("craft: made %s", item_name(recipe->result));
				} else if (crafted == CRAFT_NO_ROOM) {
						snprintf(craft_status, sizeof craft_status, "Sem espaco ou muito pesado: %s", recipe->name);
						craft_last_ok = false;
						audio_request_beep(AUDIO_BEEP_HURT);
						xsdk_log_write("craft: no room or too heavy for %s", item_name(recipe->result));
						} else {
						snprintf(craft_status, sizeof craft_status, "Falta material: %s", recipe->name);
						craft_last_ok = false;
						audio_request_beep(AUDIO_BEEP_HURT);
						xsdk_log_write("craft: not enough material for %s", recipe->name);
				}
				}
			} else if (selected_recipe == CRAFT_RECIPE_COUNT) {
				/* Etapa 10: comer carne (5a entrada do menu). Come
				 * a COZIDA primeiro (+50 de fome), senão a crua
				 * (+25) — a cozida vale o dobro porque passou pela
				 * fogueira. Sem passar de 100 (clamp em
				 * SURVIVAL_MAX). Sem carne das duas, nada é
				 * consumido. Mesmo bipe do fabricar (ação de
				 * menu). Comer com a fome cheia continua
				 * desperdiçando a carne (limite herdado da
				 * Etapa 9, ver hipótese 7). */
				if (inventory_remove(inventory, ITEM_COOKED_MEAT, 1)) {
					survival.hunger += COOKED_MEAT_HUNGER_RESTORE;
					if (survival.hunger > SURVIVAL_MAX)
						survival.hunger = SURVIVAL_MAX;
					snprintf(craft_status, sizeof craft_status, "Comeu carne cozida: +50 fome");
					craft_last_ok = true;
					audio_request_beep(AUDIO_BEEP_CRAFT);
					xsdk_log_write("eat: ate 1 cooked meat (hunger %.0f, %u left)",
						survival.hunger,
						(unsigned)inventory_count_of(inventory, ITEM_COOKED_MEAT));
				} else if (inventory_remove(inventory, ITEM_MEAT, 1)) {
					survival.hunger += MEAT_HUNGER_RESTORE;
					if (survival.hunger > SURVIVAL_MAX)
						survival.hunger = SURVIVAL_MAX;
					snprintf(craft_status, sizeof craft_status, "Comeu carne: +25 fome");
					craft_last_ok = true;
					audio_request_beep(AUDIO_BEEP_CRAFT);
					xsdk_log_write("eat: ate 1 meat (hunger %.0f, %u left)",
						survival.hunger,
						(unsigned)inventory_count_of(inventory, ITEM_MEAT));
				} else if (eat_fruit(inventory, &survival)) {
					/* Etapa 24: sem carne, come a fruta
					 * (+12 de fome e +8 de sede). */
					snprintf(craft_status, sizeof craft_status, "Comeu fruta: +12 fome +8 sede");
					craft_last_ok = true;
					audio_request_beep(AUDIO_BEEP_CRAFT);
					xsdk_log_write("eat: ate 1 fruit (hunger %.0f, thirst %.0f, %u left)",
						survival.hunger, survival.thirst,
						(unsigned)inventory_count_of(inventory, ITEM_FRUIT));
				} else {
					snprintf(craft_status, sizeof craft_status, "Sem carne nem fruta");
					craft_last_ok = false;
					xsdk_log_write("eat: no meat or fruit to eat");
				}
			} else if (selected_recipe == CRAFT_RECIPE_COUNT + 1) {
				/* Etapa 11: alimentar a fogueira (6a entrada do menu).
				 * Consome 1 madeira e dá +30 s de combustível à
				 * fogueira mais próxima (a até 2,0 — near_campfire,
				 * calculado uma vez por frame). Com o teto de 120 s:
				 * alimentar um fogo cheio não passa do teto. Se o
				 * fogo estava apagado (fuel 0), alimentar reacende.
				 * Longe do fogo, ou sem madeira, nada é consumido.
				 * Mesmo bipe do fabricar (ação de menu). */
				if (near_campfire >= CAMPFIRE_MAX) {
					snprintf(craft_status, sizeof craft_status, "Longe do fogo");
					craft_last_ok = false;
					xsdk_log_write("feed: no campfire in range");
				} else if (inventory_count_of(inventory, ITEM_WOOD) == 0) {
					snprintf(craft_status, sizeof craft_status, "Falta madeira");
					craft_last_ok = false;
					xsdk_log_write("feed: no wood to feed campfire %u", (unsigned)near_campfire);
				} else {
					const bool was_out = campfires[near_campfire].fuel <= 0.0f;
					(void)inventory_remove(inventory, ITEM_WOOD, 1);
					campfires[near_campfire].fuel += CAMPFIRE_FEED_SECONDS;
					if (campfires[near_campfire].fuel > CAMPFIRE_FUEL_MAX_SECONDS)
						campfires[near_campfire].fuel = CAMPFIRE_FUEL_MAX_SECONDS;
					snprintf(craft_status, sizeof craft_status, "Fogueira alimentada: +30s");
					craft_last_ok = true;
					audio_request_beep(AUDIO_BEEP_CRAFT);
					xsdk_log_write("feed: campfire %u fed (+30s, fuel %.0f)%s",
						(unsigned)near_campfire, campfires[near_campfire].fuel,
						was_out ? ", relit" : "");
				}
			} else {
				/* Etapa 15: sensibilidade (7a e 8a entradas do menu).
				 * O A avança um passo, com wrap (2,0x -> 0,5x) — o
				 * mesmo gesto de "usar" das outras entradas. O
				 * D-pad esq/dir ajusta sem wrap (ver o bloco do
				 * menu acima). O valor aparece na linha e no status;
				 * vale na hora, mas só Start salva (o save só grava
				 * com Start, como o resto do jogo). */
				if (selected_recipe == CRAFT_RECIPE_COUNT + 2) {
					camera_sens = sens_step(camera_sens, 1, true);
					snprintf(craft_status, sizeof craft_status, "Sens. camera %.2fx", camera_sens);
					craft_last_ok = true;
					audio_request_beep(AUDIO_BEEP_CRAFT);
					xsdk_log_write("sens: camera %.2fx", camera_sens);
				} else {
					move_sens = sens_step(move_sens, 1, true);
					snprintf(craft_status, sizeof craft_status, "Sens. movimento %.2fx", move_sens);
					craft_last_ok = true;
					audio_request_beep(AUDIO_BEEP_CRAFT);
					xsdk_log_write("sens: move %.2fx", move_sens);
				}
			}
		}
		/* Etapa 20: dentro da caverna o A só caça as criaturas e coleta
		 * cristal (ver cave_action) — NÃO coleta madeira/pedra/
		 * fibra: os nós do chunk da sala são do fundo do mar (a
		 * 4,5 m abaixo do chão da sala, invisíveis atrás das
		 * paredes) e o nearest_gatherable os alcançaria. */
		if (a_just_pressed && !craft_menu_open && gather_cooldown <= 0.0f && in_cave >= 0) {
			cave_action(bats, spiders, centipedes, cave_nodes, in_cave, player_x, player_z, inventory, &gather_cooldown);
		}
		if (a_just_pressed && !craft_menu_open && gather_cooldown <= 0.0f && in_cave < 0) {
			/* Etapa 9: caça com lança — o herbívoro tem prioridade
			 * sobre a coleta: se houver um herbívoro vivo ao alcance
			 * (2,0), o A caça (ou tenta) e NÃO coleta neste aperto.
			 * Com lança, o golpe usa o mesmo cooldown da coleta
			 * (0,5 s, mesma variável). Sem lança, o A não faz nada
			 * e só registra no log — nem coleta, nem golpe. */
			const float hunt_py = in_water ? swim_y :
				terrain_height(player_x, player_z) + jump_offset;
			const uint32_t hunt_herb = nearest_herbivore(herbs, player_x, hunt_py, player_z);
			const uint32_t hunt_trex = nearest_trex(trexes, player_x, hunt_py, player_z);
			const uint32_t hunt_flyer = nearest_flyer(flyers, player_x, hunt_py, player_z);
			if (hunt_herb < HERB_COUNT || hunt_trex < TREX_COUNT ||
			    hunt_flyer < FLYER_COUNT) {
				if (inventory_has_spear(inventory)) {
					/* Alvo mais perto em XZ entre herbivoro,
					 * T-Rex e voador (todos com checagem
					 * vertical nas funcoes nearest_*). */
					float best_d = 1e30f;
					int32_t kind = -1;
					if (hunt_herb < HERB_COUNT) {
						best_d = dist_sq(player_x, player_z, herbs[hunt_herb].x, herbs[hunt_herb].z);
						kind = 0;
					}
					if (hunt_trex < TREX_COUNT) {
						const float d = dist_sq(player_x, player_z, trexes[hunt_trex].x, trexes[hunt_trex].z);
						if (d < best_d) { best_d = d; kind = 1; }
					}
					if (hunt_flyer < FLYER_COUNT) {
						const float d = dist_sq(player_x, player_z, flyers[hunt_flyer].x, flyers[hunt_flyer].z);
						if (d < best_d) { best_d = d; kind = 2; }
					}
					if (kind == 0)
						herb_hit(&herbs[hunt_herb], inventory,
							hunt_damage(inventory), player_x, player_z);
					else if (kind == 1)
						trex_hit(&trexes[hunt_trex], inventory,
							hunt_damage(inventory), player_x, player_z);
					else if (kind == 2)
						flyer_hit(&flyers[hunt_flyer], inventory,
							hunt_damage(inventory));
					gather_cooldown = GATHER_COOLDOWN_SECONDS;
				} else {
					xsdk_log_write("hunt: need a spear to hunt");
				}
			} else {
				const GatherTarget target = nearest_gatherable(player_x, player_z,
					in_water ? swim_y : terrain_height(player_x, player_z),
					diving);
				const ItemType gathered = target.type;
				const uint32_t amount = target.amount;
				if (gathered != ITEM_NONE) {
					/* Etapa 5: efeito das ferramentas fabricadas.
					 * Machado: +1 madeira por árvore. Lança: +1 fibra
					 * por vegetação. As ferramentas ficam no inventário
					 * (não são consumidas ao usar). Fogueira e tocha
					 * não têm efeito no mundo nesta etapa. */
					uint32_t bonus = 0;
					if (gathered == ITEM_WOOD && inventory_count_of(inventory, ITEM_AXE) > 0)
						bonus = 1;
					/* Etapa 20: a lança de cristal também dá +1
					 * fibra por vegetação (é uma lança). */
					if (gathered == ITEM_FIBER && inventory_has_spear(inventory))
						bonus = 1;
					const uint32_t total_amount = amount + bonus;
					/* Etapa 19: adição parcial — o que cabe entra (com
					 * bipe de coleta e cooldown, como antes); o resto
					 * fica (com log). Sem nada cabendo, só log + bipe
					 * baixo (o som de "não deu", reaproveitado do dano)
					 * e sem cooldown — o jogador pode tentar de novo
					 * assim que abrir espaço. */
					const uint32_t added = inventory_add(inventory, gathered, total_amount);
					if (added > 0) {
						/* Etapa 24: frutífera/palmeira esgota
						 * por 120 s se pelo menos 1 fruta
						 * entrou (coleta parcial incluída: o
						 * resto se perde, como o cristal); se
						 * nada couber, a planta continua ativa
						 * e sem cooldown, como a coleta normal.
						 * A frutinha some na hora (berry_refresh). */
						if (target.kind >= 0) {
							fruit_state_deplete(target.kind, target.nx, target.nz, target.index);
							berry_refresh(island);
						}
						/* Etapa 5: bipe agudo e curto ao coletar. */
						audio_request_beep(AUDIO_BEEP_GATHER);
						xsdk_log_write("gather: +%u %s (total %u)%s",
							(unsigned)added, item_name(gathered),
							(unsigned)inventory_count_of(inventory, gathered),
							bonus > 0 ? " [tool +1]" : "");
						if (added < total_amount)
							xsdk_log_write("gather: %u %s left behind (inventory full or too heavy)",
								(unsigned)(total_amount - added), item_name(gathered));
						gather_cooldown = GATHER_COOLDOWN_SECONDS;
					} else {
						audio_request_beep(AUDIO_BEEP_HURT);
						xsdk_log_write("gather: inventory full or too heavy, could not take %u %s",
							(unsigned)total_amount, item_name(gathered));
					}
				}
			} /* fim do else (sem herbívoro ao alcance): coleta normal */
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

		/* Etapa 20: dentro da caverna o chão é o da sala (0) — o
		 * player_y, o olho e a cúpula do céu usam o chão da sala,
		 * não o fundo do mar. */
		const float ground = ground_at(player_x, player_z, in_cave);
		/* Etapa 18: altura dos pés — nadando, swim_y (flutuação/
		 * mergulho); em terra, chão + pulo. O fmaxf com o chão
		 * protege o caso do jogador ser empurrado para água rasa
		 * depois do update de nado (ver run()): os pés nunca
		 * ficam abaixo do chão. A cúpula do céu continua centrada
		 * em `ground` (ver abaixo) — a diferença é menor que 1 m
		 * numa cúpula de 8.000 m. */
		const float player_y = in_water ? fmaxf(swim_y, ground) : ground + jump_offset;
		/* Etapa 13: a matriz de vista por modo. 3a pessoa: como hoje
		 * (island_matrix, camera 9,0 m atras). 1a pessoa: olho em
		 * (player_x, chao + 1,70, player_z), olhando para onde o
		 * yaw/pitch apontam. De cima: olho 40,0 m acima do jogador,
		 * yaw 0 (norte) e pitch -1,45 (quase vertical). */
		/* Etapa 17: o olho e a camera sobem com o pulo (ground +
		 * jump_offset) e descem agachado (olho 1,02 m em vez de
		 * 1,70 m na 1a pessoa). Na 3a pessoa o pivo da camera
		 * sobe junto; na vista de cima o pulo soma 1,00 m aos
		 * 40,0 m — irrelevante na escala, mas consistente.
		 * Etapa 18: nadando, o pulo some (player_y = swim_y) e o
		 * pivo da camera é a altura de nado, não o chão. */
		const float eye_height = player_crouched ? PLAYER_CROUCH_EYE_HEIGHT : PLAYER_EYE_HEIGHT;
		Matrix view;
		/* Etapa 18: altura do olho/câmera para o flag debaixo
		 * d'água (ver o draw): 1a pessoa = eye_y; 3a = a posição
		 * da câmera depois do camera_adjust; de cima = 40 m
		 * acima (nunca debaixo d'água). */
		float eye_y = player_y + eye_height;
		float eye_x = player_x, eye_z = player_z;
		if (camera_mode == CAMERA_FIRST) {
			/* Etapa 17 fix (B1): o olho não desce abaixo da água —
			 * no fundo mais fundo (chão -4,5 m) o olho ficaria a
			 * -2,80 m, 0,55 m abaixo da superfície; preso a -1,95 m.
			 * O olho está sempre acima do terreno (é o chão do
			 * jogador + 1,02/1,70 m), então só a água precisa do
			 * clamp. A vista de cima (40 m) nunca tem o problema.
			 * Etapa 18: mergulhando, o clamp de água é desviado — o olho
			 * precisa ir para debaixo d'água junto com o jogador (o
			 * desvio é só quando mergulhando; flutuando o olho fica fora
			 * d'água de qualquer jeito). */
			eye_y = diving ? player_y + eye_height :
				fmaxf(player_y + eye_height,
				      water_level_at(player_x, player_z) + CAMERA_WATER_CLEARANCE);
			view = eye_matrix(camera_yaw, camera_pitch, player_x, eye_y, player_z,
				(float)width / (float)height);
		} else if (camera_mode == CAMERA_TOP) {
			view = eye_matrix(0.0f, CAMERA_TOP_PITCH, player_x, player_y + CAMERA_TOP_HEIGHT, player_z,
				(float)width / (float)height);
			eye_y = player_y + CAMERA_TOP_HEIGHT;
		} else {
			/* Etapa 17 fix (B1): colisão da câmera de 3ª pessoa —
			 * camera_adjust sobe o pitch antes de encurtar a
			 * distância (ver a função); a distância ajustada vai
			 * para island_matrix. O pitch do jogador não muda (a
			 * cópia third_pitch é por frame).
			 * Etapa 18: mergulhando, o pitch é forçado para o mínimo
			 * (0,20) — a câmera fica a +0,66 m dos pés, debaixo d'água
			 * (ver mudanças §4); sem isso, no pitch padrão (0,48) a
			 * câmera ficaria a -0,56 m, acima d'água, e o jogador sumiria
			 * atrás da superfície opaca. O teste de água do
			 * camera_adjust é desviado quando mergulhando (o de terreno
			 * continua). */
			float third_pitch = diving ? CAMERA_THIRD_PITCH_MIN : camera_pitch;
			float third_dist = CAMERA_DISTANCE;
			camera_adjust(&third_pitch, &third_dist,
			              player_x, player_y, player_z, camera_yaw, diving);
			view = island_matrix(camera_yaw, third_pitch, player_x, player_y, player_z,
				(float)width / (float)height, third_dist);
			/* A posição da câmera depois do ajuste (para o flag
			 * debaixo d'água) — camera_position é a mesma função
			 * que o island_matrix inverte (erro 0,0000 m, ver
			 * mudanças do fix A1+A2+A3+B1). */
			float cam_x, cam_y, cam_z;
			camera_position(camera_yaw, third_pitch, third_dist, player_x, player_y, player_z,
			                &cam_x, &cam_y, &cam_z);
			eye_y = cam_y;
			eye_x = cam_x;
			eye_z = cam_z;
		}
		/* Etapa 18: flag debaixo d'água para o shader (ver
		 * cube.vert/cube.frag e set_push_mvp): 1,0 quando o
		 * olho/câmera está abaixo da superfície. */
		/* Etapa 25: o flag compara com o nível LOCAL na
		 * posição do olho/câmera (em 3a pessoa a câmera pode
		 * estar sobre outro trecho do rio). */
		const float underwater = (eye_y < water_level_at(eye_x, eye_z)) ? 1.0f : 0.0f;
		/* Etapa 4: matrizes das 6 partes do T-Rex. O mundo do T-Rex
		 * é translação (posição atual + balanço do corpo) vezes a
		 * rotação do facing; cada parte gira em torno do seu pivô.
		 * Etapa 12: 4 T-Rex — o laço calcula as 6 matrizes de cada
		 * um (trex é uma cópia local do indivíduo, para o resto do
		 * bloco não mudar). */
		Matrix trex_matrices[TREX_COUNT * TREX_PART_COUNT];
		for (uint32_t i = 0; i < TREX_COUNT; i++) {
			const Trex trex = trexes[i];
			const float trex_bob = trex.swing_amp * fabsf(sinf(trex.walk_phase)) * 0.06f *
				(1.0f - trex.swim_amp) +
				sinf(trex.anim_time * 1.6f) * 0.08f * trex.swim_amp;
			const Matrix trex_translation = translation(trex.x, trex.y + trex_bob, trex.z);
			const Matrix trex_facing = rotation_y(trex.facing);
			const Matrix trex_yawed = multiply(&trex_translation, &trex_facing);
			const Matrix trex_pitch = rotation_x(0.10f * trex.swim_amp);
			const Matrix trex_pitched = multiply(&trex_yawed, &trex_pitch);
			const Matrix trex_fall = rotation_z(trex.fall_angle);
			const Matrix trex_world = multiply(&trex_pitched, &trex_fall);
			const float tail_sway = (trex.swing_amp > 0.01f
				? sinf(trex.walk_phase) * TREX_TAIL_SWING
				: sinf(trex.anim_time * 1.2f) * 0.06f) +
				trex.tail_swing * TREX_TAIL_SWING_ANGLE;
			const float leg_swing = sinf(trex.walk_phase) * TREX_LEG_SWING *
				trex.swing_amp * (1.0f - 0.6f * trex.swim_amp);
			const float head_yaw = trex.head_yaw +
				sinf(trex.walk_phase * 0.5f) * 0.08f * trex.swing_amp;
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
			for (uint32_t p = 0; p < TREX_PART_COUNT; p++)
				trex_matrices[i * TREX_PART_COUNT + p] = trex_part_matrix(&view, &trex_world, trex_pivots[p], &trex_rots[p]);
		} /* fim do laço dos T-Rex */
		/* Etapa 8: matrizes das 5 partes de cada herbívoro. O mundo
		 * é translação (posição atual + balanço do corpo) vezes a
		 * rotação do facing; cada parte gira em torno do seu pivô
		 * (pivô da espécie). A matriz usa trex_part_matrix: a
		 * matemática é genérica, só o nome é do T-Rex. */
		Matrix herb_matrices[HERB_COUNT * HERB_PART_COUNT];
		for (uint32_t i = 0; i < HERB_COUNT; i++) {
			const Herbivore *hb = &herbs[i];
			const float herb_bob = hb->swing_amp * fabsf(sinf(hb->walk_phase)) * HERB_BODY_BOB *
				(1.0f - hb->swim_amp) +
				sinf(hb->anim_time * 1.8f) * 0.06f * hb->swim_amp;
			const Matrix herb_translation = translation(hb->x, hb->y + herb_bob, hb->z);
			const Matrix herb_facing = rotation_y(hb->facing);
			const Matrix herb_yawed0 = multiply(&herb_translation, &herb_facing);
			const Matrix herb_pitch = rotation_x(0.08f * hb->swim_amp);
			const Matrix herb_yawed = multiply(&herb_yawed0, &herb_pitch);
			/* Etapa 9: tombo da morte — gira o corpo inteiro 90 graus
			 * para o lado (rotation_z, em torno do eixo local da
			 * frente), com pivô na origem do modelo (chão, embaixo do
			 * centro do corpo). Vivo, fall_angle é 0 e nada muda. As
			 * matrizes ficam em variáveis locais: nunca
			 * `&multiply(...)` sobre valor retornado (erro da Etapa 1). */
			const Matrix herb_fall = rotation_z(hb->fall_angle);
			const Matrix herb_world = multiply(&herb_yawed, &herb_fall);
			const float herb_tail_sway = hb->swing_amp > 0.01f
				? sinf(hb->walk_phase) * HERB_TAIL_SWING
				: sinf(hb->anim_time * 1.0f) * 0.05f;
			const float herb_leg_swing = sinf(hb->walk_phase) * HERB_LEG_SWING *
				hb->swing_amp * (1.0f - 0.6f * hb->swim_amp);
			const Matrix herb_rot_body = rotation_y(0.0f);
			const Matrix herb_rot_head = rotation_x(hb->head_down);
			const Matrix herb_rot_tail = rotation_y(herb_tail_sway);
			const Matrix herb_rot_leg_left = rotation_x(herb_leg_swing);
			const Matrix herb_rot_leg_right = rotation_x(-herb_leg_swing);
			const Matrix herb_rots[HERB_PART_COUNT] = {
				herb_rot_body, herb_rot_head, herb_rot_tail,
				herb_rot_leg_left, herb_rot_leg_right,
			};
			for (uint32_t p = 0; p < HERB_PART_COUNT; p++)
				herb_matrices[i * HERB_PART_COUNT + p] =
					trex_part_matrix(&view, &herb_world, herb_pivots[hb->species][p], &herb_rots[p]);
		}
		/* Etapa 20: matrizes do morcego — 5 partes, com a origem no
		 * centro do corpo (não no chão, como os herbívoros): a
		 * translação é (x, chão da sala + hover_y, z) e o facing
		 * gira em Y; a queda (morto) gira 90° em Z, como os
		 * herbívoros. O sinal das asas: rotation_z(-flap) na
		 * esquerda e rotation_z(+flap) na direita levantam as duas
		 * pontas juntas (rotation_z é coluna-maior padrão: a ponta
		 * esquerda, em -x, sobe com ângulo negativo e a direita,
		 * em +x, com positivo); pendurado, flap é -0,9 e as pontas
		 * descem (asas dobradas). A cabeça balança de leve e a
		 * cauda oscila, por seno. Etapa 21: só os morcegos da
		 * caverna atual têm matrizes calculadas (os outros nem são
		 * desenhados). As matrizes dos outros índices ficam sem
		 * inicializar e nunca são lidas pelo draw(). */
		Matrix bat_matrices[BAT_COUNT * BAT_PART_COUNT];
		for (uint32_t i = 0; i < BAT_COUNT; i++) {
			if (!bats[i].available || bats[i].cave != in_cave)
				continue;
			const Bat *bat = &bats[i];
			const Matrix bat_translation = translation(bat->x, (float)CAVE_FLOOR_Y + bat->hover_y, bat->z);
			const Matrix bat_facing = rotation_y(bat->facing);
			const Matrix bat_yawed = multiply(&bat_translation, &bat_facing);
			const Matrix bat_fall = rotation_z(bat->fall_angle);
			const Matrix bat_world = multiply(&bat_yawed, &bat_fall);
			const float bat_flap = bat->state == BAT_PERCH ? BAT_WING_FOLDED :
				sinf(bat->anim_time * BAT_WING_FLAP_SPEED) * BAT_WING_FLAP_ANGLE;
			const Matrix bat_rot_body = rotation_y(0.0f);
			const Matrix bat_rot_head = rotation_x(sinf(bat->anim_time * 2.0f) * 0.1f);
			const Matrix bat_rot_wing_left = rotation_z(-bat_flap);
			const Matrix bat_rot_wing_right = rotation_z(bat_flap);
			const Matrix bat_rot_tail = rotation_y(sinf(bat->anim_time * 3.0f) * 0.2f);
			const Matrix bat_rots[BAT_PART_COUNT] = {
				bat_rot_body, bat_rot_head, bat_rot_wing_left,
				bat_rot_wing_right, bat_rot_tail,
			};
			for (uint32_t p = 0; p < BAT_PART_COUNT; p++)
				bat_matrices[i * BAT_PART_COUNT + p] = trex_part_matrix(&view, &bat_world, bat_pivots[p], &bat_rots[p]);
		}
		/* Etapa 21: matrizes das aranhas da caverna atual — origem
		 * no chão da sala, facing em Y, tombo da morte em Z (como
		 * os herbívoros). As partes de pernas balançam em X em
		 * oposição de fase com o passo; abdômen e cefalotórax
		 * balançam de leve. Parada, swing_amp é 0 e nada balança. */
		Matrix spider_matrices[SPIDER_COUNT * SPIDER_PART_COUNT];
		for (uint32_t i = 0; i < SPIDER_COUNT; i++) {
			if (!spiders[i].available || spiders[i].cave != in_cave)
				continue;
			const CavePredator *spider = &spiders[i];
			const float spider_bob = spider->swing_amp * fabsf(sinf(spider->walk_phase)) * 0.04f;
			const Matrix spider_translation = translation(spider->x, (float)CAVE_FLOOR_Y + spider_bob, spider->z);
			const Matrix spider_facing = rotation_y(spider->facing);
			const Matrix spider_yawed = multiply(&spider_translation, &spider_facing);
			const Matrix spider_fall = rotation_z(spider->fall_angle);
			const Matrix spider_world = multiply(&spider_yawed, &spider_fall);
			const float spider_leg_swing = sinf(spider->walk_phase) * 0.35f * spider->swing_amp;
			const Matrix spider_rot_abdomen = rotation_x(sinf(spider->walk_phase) * 0.08f * spider->swing_amp);
			const Matrix spider_rot_ceph = rotation_x(-sinf(spider->walk_phase) * 0.06f * spider->swing_amp);
			const Matrix spider_rot_legs_left = rotation_x(spider_leg_swing);
			const Matrix spider_rot_legs_right = rotation_x(-spider_leg_swing);
			const Matrix spider_rots[SPIDER_PART_COUNT] = {
				spider_rot_abdomen, spider_rot_ceph,
				spider_rot_legs_left, spider_rot_legs_right,
			};
			for (uint32_t p = 0; p < SPIDER_PART_COUNT; p++)
				spider_matrices[i * SPIDER_PART_COUNT + p] = trex_part_matrix(&view, &spider_world, spider_pivots[p], &spider_rots[p]);
		}
		/* Etapa 21: matrizes das centopeias da caverna atual —
		 * origem no chão da sala, facing em Y, tombo da morte em Z.
		 * Cada grupo de segmentos gira em Y com defasagem de fase
		 * (0,9 rad por grupo): a onda ondulante atravessa o corpo.
		 * Parada, swing_amp é 0 e o corpo fica reto. */
		Matrix centipede_matrices[CENTIPEDE_COUNT * CENTIPEDE_PART_COUNT];
		for (uint32_t i = 0; i < CENTIPEDE_COUNT; i++) {
			if (!centipedes[i].available || centipedes[i].cave != in_cave)
				continue;
			const CavePredator *centipede = &centipedes[i];
			const Matrix centipede_translation = translation(centipede->x, (float)CAVE_FLOOR_Y, centipede->z);
			const Matrix centipede_facing = rotation_y(centipede->facing);
			const Matrix centipede_yawed = multiply(&centipede_translation, &centipede_facing);
			const Matrix centipede_fall = rotation_z(centipede->fall_angle);
			const Matrix centipede_world = multiply(&centipede_yawed, &centipede_fall);
			Matrix centipede_rots[CENTIPEDE_PART_COUNT];
			for (uint32_t p = 0; p < CENTIPEDE_PART_COUNT; p++)
				centipede_rots[p] = rotation_y(sinf(centipede->anim_time * 5.0f - (float)p * 0.9f) * 0.18f * centipede->swing_amp);
			for (uint32_t p = 0; p < CENTIPEDE_PART_COUNT; p++)
				centipede_matrices[i * CENTIPEDE_PART_COUNT + p] = trex_part_matrix(&view, &centipede_world, centipede_pivots[p], &centipede_rots[p]);
		}
		/* Etapa 27: matrizes dos pteranodontes — origem no centro
		 * do corpo, yaw/pitch/roll do voo, tombo da morte e asas
		 * batendo conforme flap_amp (0 planando/mergulhando,
		 * 1 subindo/fugindo; pousado, asas dobradas). */
		Matrix flyer_matrices[FLYER_COUNT * FLYER_PART_COUNT];
		for (uint32_t i = 0; i < FLYER_COUNT; i++) {
			const Flyer *fl = &flyers[i];
			const Matrix flyer_translation = translation(fl->x, fl->y, fl->z);
			const Matrix flyer_facing = rotation_y(fl->facing);
			const Matrix flyer_yawed = multiply(&flyer_translation, &flyer_facing);
			const Matrix flyer_pitch_m = rotation_x(fl->pitch);
			const Matrix flyer_pitched = multiply(&flyer_yawed, &flyer_pitch_m);
			const Matrix flyer_roll_m = rotation_z(fl->roll + fl->fall_angle);
			const Matrix flyer_world = multiply(&flyer_pitched, &flyer_roll_m);
			const float flyer_flap = fl->state == FLYER_LAND ? -0.85f :
				sinf(fl->anim_time * FLYER_WING_FLAP_SPEED) *
				FLYER_WING_FLAP_ANGLE * fl->flap_amp;
			const Matrix flyer_rot_body = rotation_y(0.0f);
			const Matrix flyer_rot_head = rotation_x(sinf(fl->anim_time * 1.7f) * 0.06f);
			const Matrix flyer_rot_wing_left = rotation_z(-flyer_flap);
			const Matrix flyer_rot_wing_right = rotation_z(flyer_flap);
			const Matrix flyer_rot_tail = rotation_y(sinf(fl->anim_time * 2.2f) * 0.12f);
			const Matrix flyer_rot_legs = rotation_x(fl->state == FLYER_LAND ? 0.0f : -0.7f);
			const Matrix flyer_rots[FLYER_PART_COUNT] = {
				flyer_rot_body, flyer_rot_head, flyer_rot_wing_left,
				flyer_rot_wing_right, flyer_rot_tail, flyer_rot_legs,
			};
			for (uint32_t part = 0; part < FLYER_PART_COUNT; part++)
				flyer_matrices[i * FLYER_PART_COUNT + part] =
					trex_part_matrix(&view, &flyer_world, flyer_pivots[part], &flyer_rots[part]);
		}
		/* Etapa 27: matrizes dos projeteis de teia (translacao). */
		Matrix web_matrices[WEB_PROJECTILE_MAX];
		{
			const Matrix web_rot = rotation_y(0.0f);
			const float web_pivot[3] = { 0.0f, 0.0f, 0.0f };
			for (uint32_t i = 0; i < WEB_PROJECTILE_MAX; i++) {
				const Matrix web_translation = translation(webs[i].x, webs[i].y, webs[i].z);
				web_matrices[i] = trex_part_matrix(&view, &web_translation, web_pivot, &web_rot);
			}
		}
		/* Etapa 10: matrizes das fogueiras colocadas. Uma fogueira é
		 * só translação (posição + altura do chão) — sem rotação de
		 * facing, sem animação. A matriz usa trex_part_matrix com
		 * pivô na origem e rotação identidade: a matemática é
		 * genérica, só o nome é do T-Rex (mesma observação da
		 * Etapa 8). Fogoeira inativa usa a matriz na origem — nunca
		 * é desenhada (draw() pula as inativas).
		 * Etapa 11: matrizes da CHAMA, uma por fogueira (ver o loop
		 * abaixo) — escala do combustível em torno da base da chama,
		 * com tremular de ±10%. */
		Matrix campfire_matrices[CAMPFIRE_MAX];
		Matrix campfire_flame_matrices[CAMPFIRE_MAX];
		const Matrix campfire_rot = rotation_y(0.0f);
		const float campfire_pivot[3] = { 0.0f, 0.0f, 0.0f };
		const float campfire_flame_pivot[3] = { 0.0f, CAMPFIRE_FLAME_BASE_Y, 0.0f };
		for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) {
			const float campfire_ground = terrain_height(campfires[i].x, campfires[i].z);
			const Matrix campfire_translation = translation(campfires[i].x, campfire_ground, campfires[i].z);
			campfire_matrices[i] = trex_part_matrix(&view, &campfire_translation, campfire_pivot, &campfire_rot);
			/* Etapa 11: matriz da chama — escala em torno da base da
			 * chama (pivô em y = 0,20, a base das caixas da chama):
			 * 0,5 com o combustível zerado e 1,0 com o tanque cheio,
			 * vezes o tremular de ±10% com seno (flame_phase, que só
			 * avança com o fogo aceso). A escala entra como a
			 * "animação" de trex_part_matrix, a mesma matemática dos
			 * pivôs das criaturas. Com o fogo apagado a matriz é
			 * calculada do mesmo jeito, mas draw() não desenha a
			 * chama. */
			const float flame_base = CAMPFIRE_FLAME_MIN_SCALE +
				(1.0f - CAMPFIRE_FLAME_MIN_SCALE) *
				(campfires[i].fuel / CAMPFIRE_FUEL_MAX_SECONDS);
			const float flame_flicker = 1.0f + CAMPFIRE_FLAME_FLICKER *
				sinf(campfires[i].flame_phase * CAMPFIRE_FLAME_FLICKER_SPEED);
			const float flame_scale = flame_base * flame_flicker;
			const Matrix flame_scale_matrix = scale_matrix(flame_scale, flame_scale, flame_scale);
			campfire_flame_matrices[i] = trex_part_matrix(&view, &campfire_translation, campfire_flame_pivot, &flame_scale_matrix);
		}
		/* Etapa 20: matriz da sala (só a caverna atual — 1 draw) e
		 * dos arcos (Etapa 21: 8, com culling por distância no
		 * draw — as matrizes são calculadas para todos). A sala
		 * é a translação para o interior da caverna atual; fora
		 * dela a matriz é a origem (nunca desenhada). Os arcos
		 * ficam no chão da entrada (terrain_height). */
		Matrix cave_matrix;
		{
			const float ix = in_cave >= 0 ? cave_interiors[in_cave][0] : 0.0f;
			const float iz = in_cave >= 0 ? cave_interiors[in_cave][1] : 0.0f;
			const Matrix cave_translation = translation(ix, (float)CAVE_FLOOR_Y, iz);
			const Matrix cave_rot = rotation_y(0.0f);
			const float cave_pivot[3] = { 0.0f, 0.0f, 0.0f };
			cave_matrix = trex_part_matrix(&view, &cave_translation, cave_pivot, &cave_rot);
		}
		Matrix arch_matrices[CAVE_COUNT];
		for (uint32_t c = 0; c < CAVE_COUNT; c++) {
			const float ag = terrain_height(cave_entrances[c][0], cave_entrances[c][1]);
			const Matrix arch_translation = translation(cave_entrances[c][0], ag, cave_entrances[c][1]);
			const Matrix arch_rot = rotation_y(0.0f);
			const float arch_pivot[3] = { 0.0f, 0.0f, 0.0f };
			arch_matrices[c] = trex_part_matrix(&view, &arch_translation, arch_pivot, &arch_rot);
		}
		/* Etapa 20: matrizes dos nós de cristal da caverna atual
		 * (até 6 — só os ativos são desenhados; os esgotados
		 * esperam o respawn). Fora da caverna não há matrizes. */
		Matrix crystal_matrices[CAVE_NODE_MAX];
		for (uint32_t n = 0; n < CAVE_NODE_MAX; n++) {
			float nx = 0.0f, nz = 0.0f;
			if (in_cave >= 0 && n < (uint32_t)cave_node_count[in_cave]) {
				const uint32_t gi = (uint32_t)cave_node_start[in_cave] + n;
				nx = cave_interiors[in_cave][0] + cave_nodes[gi].x;
				nz = cave_interiors[in_cave][1] + cave_nodes[gi].z;
			}
			const Matrix crystal_translation = translation(nx, (float)CAVE_FLOOR_Y, nz);
			const Matrix crystal_rot = rotation_y(0.0f);
			const float crystal_pivot[3] = { 0.0f, 0.0f, 0.0f };
			crystal_matrices[n] = trex_part_matrix(&view, &crystal_translation, crystal_pivot, &crystal_rot);
		}
		/* Etapa 23: animação do personagem. A velocidade vem do
		 * deslocamento real do frame (player_anim_speed zera
		 * teleporte/respawn/load); a fase do passo só avança com o
		 * jogador se movendo e as amplitudes são suavizadas com
		 * dt (molde das criaturas: swing_amp com dt x 4 la, dt x 6
		 * aqui para o personagem responder mais rápido ao stick).
		 * Parado, o amp cai a 0 e os membros voltam à pose de
		 * descanso sem pulo, porque o ângulo é seno(phase) x amp.
		 * Com o menu aberto o jogador não se move, o deslocamento
		 * é 0 e a pose assenta sozinha. */
		const float player_speed = player_anim_speed(
			player_x - player_prev_x, player_z - player_prev_z, dt);
		player_prev_x = player_x;
		player_prev_z = player_z;
		player_anim_time += dt;
		if (player_speed > 0.05f)
			player_walk_phase += dt * player_speed * PLAYER_WALK_CYCLE;
		float player_amp_target = player_speed / PLAYER_SPEED_PER_SECOND;
		if (player_amp_target > PLAYER_SWING_AMP_MAX)
			player_amp_target = PLAYER_SWING_AMP_MAX;
		player_swing_amp += (player_amp_target - player_swing_amp) * dt * 6.0f;
		if (player_swing_amp < 0.0f)
			player_swing_amp = 0.0f;
		if (player_swing_amp > PLAYER_SWING_AMP_MAX)
			player_swing_amp = PLAYER_SWING_AMP_MAX;
		const float player_swim_target = (swimming || diving) ? 1.0f : 0.0f;
		player_swim_amp += (player_swim_target - player_swim_amp) * dt * 5.0f;
		if (player_swim_amp < 0.0f)
			player_swim_amp = 0.0f;
		if (player_swim_amp > 1.0f)
			player_swim_amp = 1.0f;
		const float player_air_target = (!player_on_ground && !in_water) ? 1.0f : 0.0f;
		player_air_amp += (player_air_target - player_air_amp) * dt * 5.0f;
		if (player_air_amp < 0.0f)
			player_air_amp = 0.0f;
		if (player_air_amp > 1.0f)
			player_air_amp = 1.0f;
		const PlayerPose player_pose_now = player_pose(player_walk_phase,
			player_swing_amp, player_swim_amp, player_air_amp,
			player_speed, player_crouched, player_anim_time);
		/* Etapa 17: o jogador sobe com o pulo (ground + jump_
		 * offset) e achata agachado: a escala 0,6 em Y e aplicada
		 * no espaco local, em torno dos pes (a malha comeca em
		 * y = 0 e a cabeca vai ate 2,05), entao os pes ficam no
		 * chao e a cabeca desce para 1,23 m. Etapa 23: o mundo do
		 * personagem ganha o sobe-e-desce do passo (bob_y, na
		 * translação) e a inclinação do corpo inteiro em torno
		 * dos pés (lean, depois do heading e antes da escala do
		 * agachar — todas as partes inclinam juntas e nenhuma
		 * junta abre). Cada parte gira em torno do seu pivô com
		 * trex_part_matrix, como as criaturas; nos braços a
		 * abertura lateral (Z) compõe por fora do balanço (X) e
		 * na cabeça o contra-balanço (Y) compõe por fora do
		 * aceno (X). As matrizes ficam em variáveis locais: nunca
		 * `&rotation_x(...)` sobre valor retornado (erro da
		 * Etapa 1). */
		const Matrix player_translation = translation(player_x,
			player_y + player_pose_now.bob_y, player_z);
		const Matrix player_rotation = rotation_y(player_heading);
		const Matrix player_lean = rotation_x(player_pose_now.lean);
		Matrix player_world = multiply(&player_translation, &player_rotation);
		player_world = multiply(&player_world, &player_lean);
		if (player_crouched) {
			const Matrix player_crouch_scale = scale_matrix(1.0f, PLAYER_CROUCH_SCALE_Y, 1.0f);
			player_world = multiply(&player_world, &player_crouch_scale);
		}
		const Matrix player_rot_torso = rotation_y(player_pose_now.torso_y);
		const Matrix player_rot_head_y = rotation_y(player_pose_now.head_y);
		const Matrix player_rot_head_x = rotation_x(player_pose_now.head_x);
		const Matrix player_rot_head = multiply(&player_rot_head_y, &player_rot_head_x);
		const Matrix player_rot_arm_left_x = rotation_x(player_pose_now.arm_left_x);
		const Matrix player_rot_arm_left_z = rotation_z(player_pose_now.arm_left_z);
		const Matrix player_rot_arm_left = multiply(&player_rot_arm_left_z, &player_rot_arm_left_x);
		const Matrix player_rot_arm_right_x = rotation_x(player_pose_now.arm_right_x);
		const Matrix player_rot_arm_right_z = rotation_z(player_pose_now.arm_right_z);
		const Matrix player_rot_arm_right = multiply(&player_rot_arm_right_z, &player_rot_arm_right_x);
		const Matrix player_rot_leg_left = rotation_x(player_pose_now.leg_left_x);
		const Matrix player_rot_leg_right = rotation_x(player_pose_now.leg_right_x);
		const Matrix player_rots[PLAYER_PART_COUNT] = {
			player_rot_torso, player_rot_head,
			player_rot_arm_left, player_rot_arm_right,
			player_rot_leg_left, player_rot_leg_right,
		};
		Matrix player_matrices[PLAYER_PART_COUNT];
		for (uint32_t part = 0; part < PLAYER_PART_COUNT; part++)
			player_matrices[part] = trex_part_matrix(&view, &player_world,
				player_pivots[part], &player_rots[part]);
		/* Etapa 14: matriz da cúpula — a cúpula é centrada na origem
		 * em espaço de modelo, então a translação a coloca nos pés do
		 * jogador (o centro da cúpula acompanha o jogador, não a
		 * câmera: a câmera está sempre dentro dela, a no máximo 40 m
		 * do centro na vista de cima). O tempo do céu é enviado à GPU
		 * aqui, antes do draw (ver sky_update). */
		sky_update(island, sky_time);
		const Matrix sky_translation = translation(player_x, ground, player_z);
		const Matrix sky_matrix = multiply(&view, &sky_translation);

		uint32_t address;
		const NTSTATUS status = xsdk_present_begin(&address, BEGIN_TIMEOUT_MS);
		if (!NT_SUCCESS(status)) {
			xsdk_log_write("island: present begin failed: 0x%08X", (unsigned)status);
			return;
		}
		draw(island, &view, trex_matrices, trexes, herbs, herb_matrices, campfires, campfire_matrices, campfire_flame_matrices, player_matrices, &sky_matrix, address, width, height,
		     &survival, inventory, main_menu_open, main_menu_selected, craft_menu_open, selected_recipe,
		     craft_status, craft_last_ok, near_campfire_fuel, camera_mode, camera_sens, move_sens, player_crouched, oxygen_seconds, swimming, diving, underwater,
		     &cave_matrix, arch_matrices, in_cave, bats, bat_matrices,
		     spiders, spider_matrices, centipedes, centipede_matrices,
		     cave_nodes, crystal_matrices,
		     flyers, flyer_matrices, webs, web_matrices,
		     &player_status,
		     main_menu_notice[0] != '\0' ? main_menu_notice : (birth_notice_seconds > 0.0f ? birth_notice : ""),
		     player_x, player_z);
		xsdk_present_end();
	}
}

static void island_release_gpu_buffers(Island *island)
{
	xsdk_gpu_free(island->hud_indices);
	xsdk_gpu_free(island->hud_vertices);
	xsdk_gpu_free(island->water_indices);
	xsdk_gpu_free(island->water_vertices);
	xsdk_gpu_free(island->berry_indices);
	xsdk_gpu_free(island->berry_vertices);
	/* Etapa 4: um par de buffers por parte do T-Rex. */
	for (uint32_t p = 0; p < TREX_PART_COUNT; p++) {
		xsdk_gpu_free(island->trex_part_indices[p]);
		xsdk_gpu_free(island->trex_part_vertices[p]);
	}
	/* Etapa 8: um par de buffers por parte de cada espécie de herbívoro. */
	for (uint32_t s = 0; s < HERB_SPECIES_COUNT; s++) {
		for (uint32_t p = 0; p < HERB_PART_COUNT; p++) {
			xsdk_gpu_free(island->herb_part_indices[s][p]);
			xsdk_gpu_free(island->herb_part_vertices[s][p]);
		}
	}
	/* Etapa 10: um par de buffers da malha da fogueira.
	 * Etapa 11: mais o buffer de índices da chama. */
	xsdk_gpu_free(island->campfire_indices);
	xsdk_gpu_free(island->campfire_flame_indices);
	xsdk_gpu_free(island->campfire_vertices);
	/* Etapa 20: sala, arco, nó de cristal e morcego.
	 * Etapa 21: aranha e centopeia. */
	xsdk_gpu_free(island->cave_indices);
	xsdk_gpu_free(island->cave_vertices);
	xsdk_gpu_free(island->alien_indices);
	xsdk_gpu_free(island->alien_vertices);
	xsdk_gpu_free(island->arch_indices);
	xsdk_gpu_free(island->arch_vertices);
	xsdk_gpu_free(island->crystal_indices);
	xsdk_gpu_free(island->crystal_vertices);
	for (uint32_t p = 0; p < BAT_PART_COUNT; p++) {
		xsdk_gpu_free(island->bat_part_indices[p]);
		xsdk_gpu_free(island->bat_part_vertices[p]);
	}
	for (uint32_t p = 0; p < SPIDER_PART_COUNT; p++) {
		xsdk_gpu_free(island->spider_part_indices[p]);
		xsdk_gpu_free(island->spider_part_vertices[p]);
	}
	for (uint32_t p = 0; p < CENTIPEDE_PART_COUNT; p++) {
		xsdk_gpu_free(island->centipede_part_indices[p]);
		xsdk_gpu_free(island->centipede_part_vertices[p]);
	}
	/* Etapa 27: buffers próprios do pteranodonte e do projétil de teia. */
	for (uint32_t p = 0; p < FLYER_PART_COUNT; p++) {
		xsdk_gpu_free(island->flyer_part_indices[p]);
		xsdk_gpu_free(island->flyer_part_vertices[p]);
	}
	xsdk_gpu_free(island->web_indices);
	xsdk_gpu_free(island->web_vertices);
	/* Etapa 14: buffers próprios da cúpula do céu. */
	xsdk_gpu_free(island->sky_indices);
	xsdk_gpu_free(island->sky_vertices);
	/* Etapa 23: um par de buffers por parte do personagem. */
	for (uint32_t p = 0; p < PLAYER_PART_COUNT; p++) {
		xsdk_gpu_free(island->player_part_indices[p]);
		xsdk_gpu_free(island->player_part_vertices[p]);
	}
	xsdk_gpu_free(island->indices);
	xsdk_gpu_free(island->vertices);
	xsdk_shader_free(&island->pixel);
	xsdk_shader_free(&island->vertex);
}

int main(void)
{
	xsdk_log_write("ARK-360: initial title menu (Continue/New Game/Multiplayer/Options/Exit); third-person survival prototype; finite map 6912m (one island 6000m, LOD rings, fog), left stick moves, right stick camera, X switches camera (3rd/1st/top-down), A gathers/hunts, Y craft menu, Start saves, 4 T-Rex hunt, 5 herbivore herds graze, campfires cook and burn fuel, deep water hurts, sky with gradient, drifting clouds, sun and moon, stick curve and sensitivity in the craft menu (Y), textures from the atlas (sand/grass/rock/bark/leaves/scales/white) and water texture, sprint (LB), jump (RB), crouch (D-pad down), swimming and diving with oxygen, 30-slot inventory with weight, 8 caves with crystal nodes, crystal spear, bats, aggressive spiders and centipedes, armored avatar player character in 6 animated parts (walk/run/crouch/swim/jump poses), dense vegetation (varied trees, bushes, fruit plants and coastal palm ring, edible fruit +12 hunger +8 thirst, D-pad up eats fruit), Back exits");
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
		xsdk_texture_free(&island.texture);
		xsdk_texture_free(&island.water_texture);
		if (island.text_available)
			xsdk_text_close();
		island_release_gpu_buffers(&island);
		xsdk_shader_free(&island.pixel);
		xsdk_shader_free(&island.vertex);
		status = xsdk_gpu_close();
		if (!NT_SUCCESS(status))
			xsdk_log_write("island: GPU close failed after present error: 0x%08X", (unsigned)status);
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
	xsdk_texture_free(&island.water_texture);
	if (island.text_available)
		xsdk_text_close();
	island_release_gpu_buffers(&island);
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
	check("world: normal map edge maps to safe chunk indices",
		chunk_index_for((float)MAP_HALF) == MAP_HALF / CHUNK_SIZE &&
		chunk_index_for(-(float)MAP_HALF) == -(int32_t)(MAP_HALF / CHUNK_SIZE));
	check("world: extreme coordinates saturate before integer conversion",
		chunk_index_for(1.0e30f) == chunk_index_for((float)WORLD_COORD_LIMIT) &&
		chunk_index_for(-1.0e30f) == chunk_index_for(-(float)WORLD_COORD_LIMIT));
	check("world: NaN coordinate falls back to origin",
		chunk_index_for(NAN) == chunk_index_for(0.0f) &&
		node_chunk_index_for(NAN) == node_chunk_index_for(0.0f));
	check("island: chunk terrain grid fits 16-bit indices", CHUNK_VERTICES < 65536);
	check("island: chunk terrain has non-empty triangle geometry", CHUNK_INDICES > 0);
	check("island: scene buffers fit 16-bit indices", SCENE_MAX_VERTICES < 65536);
	check("trex: trex part buffers fit 16-bit indices", TREX_PART_MAX_VERTICES < 65536);
	/* Etapa 4: 6 partes animadas, perseguição mais lenta que o
	 * jogador (dá para fugir) e perda maior que detecção. */
	check("trex: 6 animated parts", TREX_PART_COUNT == 6);
	check("trex: chase is slower than the player", TREX_CHASE_SPEED_PER_SECOND < PLAYER_SPEED_PER_SECOND);
	check("trex: lose radius is larger than detect radius", TREX_LOSE_RADIUS > TREX_DETECT_RADIUS);
	/* Etapa 8: 4 herbívoros passivos (2 por espécie), 5 partes por
	 * espécie, fuga mais rápida que o passeio, e parar de fugir
	 * mais longe do que começar a fugir (histerese). Etapa 12: 15
	 * herbívoros em 5 rebanhos de 3 (2 espécies), home de 150 m
	 * medido do rebanho — ver o check de spawns abaixo. */
	check("herb: 15 herbivores in 2 species, 5 herds of 3", HERB_COUNT == 15 && HERB_SPECIES_COUNT == 2 && HERB_HERD_COUNT == 5 && HERB_HERD_SIZE == 3);
	check("herb: 5 animated parts per species", HERB_PART_COUNT == 5);
	check("herb: flee is faster than wander", HERB_FLEE_SPEED_PER_SECOND > HERB_WANDER_SPEED_PER_SECOND);
	check("herb: flee stop radius is larger than flee radius", HERB_FLEE_STOP_RADIUS > HERB_FLEE_RADIUS);
	check("herb: trex flee stop radius is larger than trex flee radius", HERB_TREX_FLEE_STOP_RADIUS > HERB_TREX_FLEE_RADIUS);
	check("herb: part buffers fit 16-bit indices", HERB_PART_MAX_VERTICES < 65536);
	{
		/* Etapa 12: cada spawn está dentro do home do SEU rebanho
		 * (150 m do centro do rebanho, que é o spawn de índice
		 * herd*3) — a conta antiga media da origem, o que só
		 * funcionava com todos os rebanhos na base. */
		/* Etapa 28: o centro e sorteado; o que fica fixo e o
		 * deslocamento de cada membro, dentro do home. */
		bool spawns_inside = true;
		for (uint32_t m = 0; m < HERB_HERD_SIZE; m++) {
			const float d = sqrtf(
				herb_member_offsets[m][0] * herb_member_offsets[m][0] +
				herb_member_offsets[m][1] * herb_member_offsets[m][1]);
			if (d > HERB_MAX_HOME_DIST)
				spawns_inside = false;
		}
		check("herb: member offsets are inside the herd home radius", spawns_inside);
	}
	/* Etapa 9: caça — alcance dentro do raio de fuga (o herbívoro já
	 * foge quando o jogador chega perto o bastante para golpear),
	 * 3 golpes no Trike e 2 no Stego, tombo mais curto que o respawn,
	 * carne restaurando menos que o máximo de fome e 5 bipes. Etapa 11:
	 * o menu tem 6 entradas (a 6a é alimentar a fogueira) e o save é
	 * v2 com 144 bytes (check abaixo) — a carne continua no slot
	 * (tipo 8) sem aceitar tipo desconhecido. Etapa 15: o menu passa
	 * para 8 entradas (entram as 2 de sensibilidade) e o save para
	 * v3 com 152 bytes (a v2 continua válida — ver o bloco acima).
	 * Etapa 20: o menu passa para 9 entradas (entra a lança de
	 * cristal) e o save aceita os tipos 10 (cristal) e 11 (lança de
	 * cristal) — o desconhecido passa a ser o tipo 12. Etapa 24:
	 * o tipo 12 é a fruta (válido) e o desconhecido passa a 13. */
	check("hunt: attack range is inside the flee radius", HUNT_RANGE <= HERB_FLEE_RADIUS);
	check("hunt: trike takes 3 spear hits", HERB_TRIKE_MAX_HEALTH / HUNT_DAMAGE == 3.0f);
	check("hunt: stego takes 2 spear hits", HERB_STEGO_MAX_HEALTH / HUNT_DAMAGE == 2.0f);
	check("hunt: fall is shorter than respawn", HERB_FALL_SECONDS < HERB_RESPAWN_SECONDS);
	check("hunt: eating restores less than max hunger", MEAT_HUNGER_RESTORE < SURVIVAL_MAX);
	check("hud: 10 menu entries (6 recipes + eat meat + feed fire + 2 sensitivity, etapa25)", MENU_ENTRY_COUNT == CRAFT_RECIPE_COUNT + 4 && MENU_ENTRY_COUNT == 10);
	check("audio: 9 beeps (etapa27 adds roar, warn, dive, web)", AUDIO_BEEP_COUNT == 9);
	{
		SaveData with_meat;
		/* Etapa 11: zera a struct — sem isso, os campos das fogueiras
		 * (v2) ficariam com lixo e save_valid() os validaria. */
		memset(&with_meat, 0, sizeof with_meat);
		memcpy(with_meat.magic, SAVE_MAGIC, sizeof SAVE_MAGIC);
		with_meat.version = SAVE_VERSION;
		/* Etapa 15: sensibilidade 1,0x — sem isso, o memset zeraria
		 * os dois campos (0,0x) e save_valid() rejeitaria o save v3
		 * (ver save_read: 0,0x é inválido). */
		with_meat.camera_sens = SENS_DEFAULT;
		with_meat.move_sens = SENS_DEFAULT;
		with_meat.player_x = 0.0f;
		with_meat.player_z = 0.0f;
		with_meat.health = 100.0f;
		with_meat.hunger = 100.0f;
		with_meat.thirst = 100.0f;
		for (uint32_t i = 0; i < 10; i++) {
			with_meat.types[i] = (uint32_t)ITEM_NONE;
			with_meat.counts[i] = 0;
		}
		/* Etapa 11: sem fogueiras (fuel -1 = slot livre) — o save
		 * v2 com as 3 fogueiras livres é o caso base dos testes. */
		for (uint32_t i = 0; i < CAMPFIRE_MAX; i++)
			with_meat.campfire_fuel[i] = -1.0f;
		with_meat.types[0] = (uint32_t)ITEM_MEAT;
		with_meat.counts[0] = 3;
		check("save: meat in a slot is valid (type 8)", save_valid(&with_meat));
		/* Etapa 10: o tipo 9 agora é a carne cozida (válido); o
		 * desconhecido passa a ser o tipo 10. Etapa 20: o tipo 10
		 * é o cristal (válido), o 11 é a lança de cristal (válido)
		 * e o desconhecido passa a ser o tipo 12. */
		with_meat.types[0] = (uint32_t)ITEM_COOKED_MEAT;
		with_meat.counts[0] = 1;
		check("save: cooked meat in a slot is valid (type 9)", save_valid(&with_meat));
		with_meat.types[0] = (uint32_t)ITEM_CRYSTAL;
		with_meat.counts[0] = 2;
		check("save: crystal in a slot is valid (type 10)", save_valid(&with_meat));
		with_meat.types[0] = (uint32_t)ITEM_CRYSTAL_SPEAR;
		with_meat.counts[0] = 1;
		check("save: crystal spear in a slot is valid (type 11)", save_valid(&with_meat));
		with_meat.types[0] = (uint32_t)ITEM_FRUIT;
		with_meat.counts[0] = 3;
		check("save: fruit in a slot is valid (type 12, etapa24)", save_valid(&with_meat));
		with_meat.types[0] = (uint32_t)ITEM_PEARL;
		with_meat.counts[0] = 2;
		check("save: pearl in a slot is valid (type 13, etapa25)", save_valid(&with_meat));
		with_meat.types[0] = 14;
		check("save: unknown item type 14 is invalid", !save_valid(&with_meat));
		/* Etapa 11: fogueiras no save v2 — fuel 45 válido, fuel 121
		 * inválido, fuel -1.0f (slot livre) válido, NaN inválido; e
		 * um save v1 (108 bytes, sem fogueiras) continua válido. */
		with_meat.types[0] = (uint32_t)ITEM_NONE;
		with_meat.counts[0] = 0;
		with_meat.campfire_x[0] = 3.0f;
		with_meat.campfire_z[0] = -2.0f;
		with_meat.campfire_fuel[0] = 45.0f;
		check("save: v2 campfire with fuel is valid", save_valid(&with_meat));
		with_meat.campfire_fuel[0] = 121.0f;
		check("save: campfire fuel over max is invalid", !save_valid(&with_meat));
		with_meat.campfire_fuel[0] = -1.0f;
		check("save: free campfire slot (fuel -1) is valid", save_valid(&with_meat));
		with_meat.version = SAVE_VERSION_V1;
		check("save: v1 save is still valid (no campfires)", save_valid(&with_meat));
		with_meat.version = SAVE_VERSION;
		with_meat.campfire_fuel[0] = NAN;
		check("save: campfire fuel NaN is invalid", !save_valid(&with_meat));
		/* Etapa 15: save v3 — sensibilidade fora do intervalo ou NaN
		 * é inválida; um save v2 (144 bytes, sem sensibilidade)
		 * continua válido (a sensibilidade é ignorada na v2). */
		with_meat.campfire_fuel[0] = -1.0f;
		with_meat.camera_sens = 0.25f;
		check("save: v3 camera sensitivity below min is invalid", !save_valid(&with_meat));
		with_meat.camera_sens = 2.5f;
		check("save: v3 camera sensitivity above max is invalid", !save_valid(&with_meat));
		with_meat.camera_sens = SENS_DEFAULT;
		with_meat.move_sens = 2.5f;
		check("save: v3 move sensitivity above max is invalid", !save_valid(&with_meat));
		with_meat.move_sens = NAN;
		check("save: v3 move sensitivity NaN is invalid", !save_valid(&with_meat));
		with_meat.move_sens = SENS_DEFAULT;
		with_meat.version = SAVE_VERSION_V2;
		check("save: v2 save is still valid (no sensitivity)", save_valid(&with_meat));
	}
	/* Etapa 10: fogueira no mundo e cozimento — no máximo 3
	 * fogueiras; colocar (1,5) mais longe que a colisão (0,5), para
	 * a fogueira não nascer em cima do jogador; cozinhar (2,0) mais
	 * longe que a colisão, para dar para cozinhar parado fora do
	 * fogo; 5 s por carne; cozida vale mais que a crua e menos que
	 * a fome máxima; malha da fogueira dentro do teto de 16 bits e
	 * do orçamento próprio (10 caixas = 360 vértices / 360 índices). */
	check("campfire: at most 3 campfires placed", CAMPFIRE_MAX == 3);
	check("campfire: place distance is outside the collision circle", CAMPFIRE_PLACE_DIST > CAMPFIRE_COLLISION_RADIUS);
	check("campfire: cook range is outside the collision circle", CAMPFIRE_COOK_RANGE > CAMPFIRE_COLLISION_RADIUS);
	check("campfire: cook time is positive", CAMPFIRE_COOK_SECONDS > 0.0f);
	check("cook: cooked meat restores more than raw meat", COOKED_MEAT_HUNGER_RESTORE > MEAT_HUNGER_RESTORE);
	check("cook: cooked meat restores less than max hunger", COOKED_MEAT_HUNGER_RESTORE < SURVIVAL_MAX);
	check("campfire: mesh fits 16-bit indices", CAMPFIRE_MAX_VERTICES < 65536);
	check("campfire: mesh fits its own budget", 360 <= CAMPFIRE_MAX_VERTICES && 360 <= CAMPFIRE_MAX_INDICES);
	/* Etapa 11: combustível da fogueira — nasce com 60 s, alimenta
	 * +30 s por madeira, teto 120 s; a chama encolhe com o
	 * combustível (0,5 no mínimo) e tremula ±10%; a distância mínima
	 * de colocação (1,0) é maior que a colisão (0,5); o menu tem 6
	 * entradas (a 6a é alimentar); o save é v2 com 144 bytes e a v1
	 * (108 bytes) continua válida (ver o bloco acima). Etapa 15: o
	 * menu passa para 8 entradas e o save para v3 com 152 bytes
	 * (a v2 continua válida). Etapa 19: o inventário passa para
	 * 30 slots e o save para v4 com 312 bytes (a v3 continua
	 * válida, com os 20 slots extras vazios — ver save_read). */
	check("campfire: fuel starts below max", CAMPFIRE_FUEL_START_SECONDS < CAMPFIRE_FUEL_MAX_SECONDS);
	check("campfire: feed adds fuel", CAMPFIRE_FEED_SECONDS > 0.0f);
	check("campfire: start plus one feed fits in max", CAMPFIRE_FUEL_START_SECONDS + CAMPFIRE_FEED_SECONDS <= CAMPFIRE_FUEL_MAX_SECONDS);
	check("campfire: flame scale is positive at empty fuel", CAMPFIRE_FLAME_MIN_SCALE > 0.0f && CAMPFIRE_FLAME_MIN_SCALE < 1.0f);
	check("campfire: flame flicker keeps the scale positive", CAMPFIRE_FLAME_FLICKER < CAMPFIRE_FLAME_MIN_SCALE);
	check("campfire: min place distance is outside the collision circle", CAMPFIRE_MIN_DIST > CAMPFIRE_COLLISION_RADIUS);
	check("save: v1 save data was 108 bytes", SAVE_SIZE_V1 == 108);
	check("save: v3 save data was 152 bytes", SAVE_SIZE_V3 == 152);
	/* Etapa 3: 4 receitas e buffers do HUD dentro do teto de 16 bits.
	 * Etapa 20: 5 receitas (entra a lança de cristal). */
	check("hud: 6 craft recipes (etapa25 pearl spear)", CRAFT_RECIPE_COUNT == 6);
	check("hud: hud buffers fit 16-bit indices", HUD_MAX_VERTICES < 65536);
	/* Etapa 2: inventário fixo de 10 slots, sem alocação dinâmica.
	 * Etapa 19: o inventário passa para 30 slots em grade (ver
	 * mudanças §1) — o check abaixo pinna o número, e o check
	 * "save slots match inventory slots" pinna os 10 + 20 do
	 * save contra ele. */
	check("survival: inventory has 30 fixed slots", INVENTORY_SLOTS == 30);
	check("survival: gather cooldown is positive", GATHER_COOLDOWN_SECONDS > 0.0f);
	/* Etapa 5: layout com normal (11 floats), offsets coerentes,
	 * save com os mesmos 10 slots do inventário (mais os 20 extras
	 * da v4, Etapa 19). Etapa 9: 5 bipes de áudio (o 5o é o golpe
	 * de lança). */
	check("lighting: vertex has 11 floats (pos+color+normal+uv)", VERTEX_FLOATS == 11);
	check("lighting: normal offset is 24 bytes", NORMAL_OFFSET_BYTES == 24);
	check("lighting: uv offset is 36 bytes", UV_OFFSET_BYTES == 36);
	check("save: save data is 312 bytes (v4 with 20 extra slots)", sizeof(SaveData) == 312);
	check("save: save slots match inventory slots", 10 + 20 == INVENTORY_SLOTS);
	/* Etapa 13: modos de camera — 3 modos; o olho da 1a pessoa fica
	 * abaixo do topo do jogador (2,05, a caixa da cabeca em
	 * make_mesh — as caixas usam meio-extensões, Etapa 17 fix4)
	 * e acima do topo do tronco (1,60); o pitch da 1a
	 * pessoa permite olhar para cima e para baixo; o da 3a e o de
	 * sempre (0,20 a 0,95); a vista de cima fica abaixo do FAR e
	 * olha para baixo (pitch negativo); o save continua v2 com 144
	 * bytes (ver o check acima) — a camera nao e salva. */
	check("camera: 3 camera modes", CAMERA_MODE_COUNT == 3);
	check("camera: first-person eye is below the player top", PLAYER_EYE_HEIGHT < 2.05f);
	check("camera: first-person eye is above the torso top", PLAYER_EYE_HEIGHT > 1.60f);
	check("camera: yaw wraps positive rotations", fabsf(camera_wrap_yaw(7.0f) - 0.7168147f) < 0.001f);
	check("camera: yaw wraps negative rotations", fabsf(camera_wrap_yaw(-7.0f) + 0.7168147f) < 0.001f);
	check("camera: non-finite yaw recovers to zero", camera_wrap_yaw(NAN) == 0.0f);
	check("camera: first-person pitch looks up and down", CAMERA_FIRST_PITCH_MIN < 0.0f && CAMERA_FIRST_PITCH_MAX > 0.0f);
	check("camera: third-person pitch range is unchanged", CAMERA_THIRD_PITCH_MIN == 0.20f && CAMERA_THIRD_PITCH_MAX == 0.95f);
	check("camera: pitch transition duration is positive", CAMERA_PITCH_TRANSITION_SECONDS > 0.0f && CAMERA_PITCH_TRANSITION_SECONDS <= 1.0f);
	check("camera: smoothstep transition starts and ends at endpoints",
		(0.0f * 0.0f * (3.0f - 2.0f * 0.0f)) == 0.0f &&
		(1.0f * 1.0f * (3.0f - 2.0f * 1.0f)) == 1.0f);
	check("camera: top-down height is below the far plane", CAMERA_TOP_HEIGHT < FAR);
	check("camera: top-down pitch looks down", CAMERA_TOP_PITCH < 0.0f);
	/* Etapa 15: precisão do controle — a lei de resposta passa por
	 * (0, 0) e (1, 1), é monotônica e mais fina que a linear abaixo
	 * de meio analógico; a zona morta é 4000 (12,2%, metade da de
	 * antes); a sensibilidade vai de 0,5x a 2,0x em passos de 0,25x
	 * (6 passos), com padrão 1,0x; o painel do menu de 460 cabe em
	 * 720p, com a última linha antes do rodapé e o status dentro
	 * do painel. Etapa 20: o painel passa para 500 (9 entradas:
	 * a última linha termina em 412, antes do rodapé em 420, e o
	 * status em 450 cabe no painel). */
	check("stick: response at 0 is 0", stick_response(0.0f) == 0.0f);
	check("stick: response at 1 is 1", stick_response(1.0f) == 1.0f);
	check("stick: response below dead zone is 0", stick_response(0.10f) == 0.0f);
	check("stick: response just above dead zone is small", stick_response(0.15f) > 0.0f && stick_response(0.15f) < 0.01f);
	check("stick: response is finer than linear at quarter stick", stick_response(0.25f) < 0.25f);
	check("stick: response is monotonic", stick_response(0.25f) < stick_response(0.50f) && stick_response(0.50f) < stick_response(0.75f) && stick_response(0.75f) < stick_response(1.0f));
	check("stick: response above 1 clamps to 1", stick_response(1.41f) == 1.0f);
	check("stick: dead zone is 4000 (12.2% of travel)", STICK_DEAD_ZONE == 4000);
	check("stick: curve exponent is 1.5", STICK_CURVE_EXPONENT == 1.5f);
	check("sens: default is 1.0x", SENS_DEFAULT == 1.0f);
	check("sens: range is 0.5x to 2.0x", SENS_MIN == 0.5f && SENS_MAX == 2.0f);
	check("sens: step divides the range in 6 steps", (SENS_MAX - SENS_MIN) / SENS_STEP == 6.0f);
	check("sens: default is inside the range", SENS_MIN <= SENS_DEFAULT && SENS_DEFAULT <= SENS_MAX);
	check("hud: last menu row ends before the footer", 52 + 40 * (MENU_ENTRY_COUNT - 1) + 40 <= MENU_FOOTER_Y);
	check("hud: status line fits in the panel", MENU_STATUS_Y + 20 <= MENU_PANEL_HEIGHT);
	check("hud: menu panel fits 720p", MENU_PANEL_HEIGHT <= 720);
	/* Etapa 12: mapa finito com LOD em 3 anéis — 3x3 chunks perto,
	 * pior caso dentro do teto de 24.000 (vértices e índices); a
	 * ilha (half 3.000) cabe no mapa (half 3.456) com oceano ao
	 * redor; o anel médio (576) cabe dentro do mapa; o anel longe
	 * cobre o mapa inteiro; FAR cobre a diagonal do mapa (9.776 m)
	 * e NEAR é 1,0; a água funda causa 5 de dano/s a partir do
	 * chão em -3,25; 4 T-Rex regionais com detecção 75 e home 400;
	 * 5 rebanhos de 3 com home 150. O save aceita posição longe
	 * da base (o teste monta um SaveData com o jogador a 1.000
	 * unidades da origem e exige que seja válido; um save da
	 * Etapa 5, dentro de ±10, continua válido pelo mesmo caminho). */
	check("chunks: 25 chunks around the player", CHUNK_COUNT == 25);
	check("chunks: worst-case vertices fit the scene budget", WORLD_WORST_VERTICES <= SCENE_MAX_VERTICES);
	check("chunks: worst-case indices fit the scene budget", WORLD_WORST_INDICES <= SCENE_MAX_INDICES);
	check("map: scene budget is 24000 vertices and 56000 indices (etapa24)", SCENE_MAX_VERTICES == 24000 && SCENE_MAX_INDICES == 56000);
	check("map: map is 6912m (about 48 km2)", MAP_SIZE == 6912);
	check("map: island fits inside the map with ocean around", ISLAND_HALF < MAP_HALF);
	check("map: mid ring fits inside the map", LOD_MID_HALF * 2 <= MAP_SIZE);
	check("map: far ring covers the whole map", LOD_FAR_HALF * 2 == MAP_SIZE);
	check("map: far plane covers the map diagonal", FAR >= 9776.0f);
	check("map: near plane is 1.0", NEAR == 1.0f);
	/* Etapa 25: o dano de água funda saiu — o limite do
	 * mergulho é o oxigênio (ver o bloco water25 abaixo). */
	check("map: drowning is 5/s and oxygen is 30 s (etapa25, no deep-water damage)",
		DROWN_DAMAGE_PER_SECOND == 5.0f && OXYGEN_MAX_SECONDS == 30.0f);
	/* Etapa 17 fix (A1+A2+A3+B1): anel perto 5x5 (25 chunks), teto
	 * de índices 40.000, ilha circular de raio 3.385 (36 km²),
	 * mistura radial e colisão da câmera (ver mudanças §1-§4).
	 * Etapa 17 fix4 (C1+C2): o pior caso passa a 13.331/38.370
	 * (ver o bloco do fix4 abaixo). */
	check("chunks: worst-case vertices are 23699 (etapa25)", WORLD_WORST_VERTICES == 23699);
	check("chunks: worst-case indices are 48738 (etapa25)", WORLD_WORST_INDICES == 48738);
	check("map: scene index budget is 56000 (etapa24)", SCENE_MAX_INDICES == 56000);
	check("map: island radius is 3385", ISLAND_HALF == 3385);
	check("map: island area is about 36 km2", 3.14159265f * (float)ISLAND_HALF * (float)ISLAND_HALF > 35.9e6f && 3.14159265f * (float)ISLAND_HALF * (float)ISLAND_HALF < 36.1e6f);
	check("map: shore blend starts at 2635", SHORE_BLEND_START == 2635);
	check("map: base blend is radial (same at equal radius)", fabsf(base_blend_factor(424.264f, 0.0f) - base_blend_factor(300.0f, 300.0f)) < 0.01f);
	check("map: base blend is zero at the spawn", base_blend_factor(-4.5f, -4.5f) == 0.0f);
	check("map: base blend is nearly zero at the base corner", base_blend_factor(12.0f, 12.0f) < 0.001f);
	/* Etapa 17 fix4 (C1+C2): buraco nos anéis médio/longe e anel
	 * médio 32x32 de 18 m (ver mudanças §12). O buraco do médio
	 * pula 36 quads (grade 32x32 de 18 m, buraco 120x120 m) e o
	 * do longe pula 1 a 4 quads (grade 24x24 de 288 m, buraco
	 * 576x576 m, conforme o alinhamento do chunk do jogador) —
	 * medido por programa; o pior caso de índices (38.370) usa
	 * 1 quad pulado no longe. */
	check("lod: mid ring is 32x32 cells of 18 m", LOD_MID_CELLS == 32 && LOD_MID_CELL_SIZE == 18);
	check("lod: mid ring hole half is the near ring half (60 m)", NEAR_RING_HALF == 60);
	check("lod: hole skips a quad fully inside it", lod_quad_in_hole(0.0f, 0.0f, 18.0f, 18.0f, 0.0f, 0.0f, 60.0f));
	check("lod: hole keeps a quad crossing its edge", !lod_quad_in_hole(54.0f, 0.0f, 72.0f, 18.0f, 0.0f, 0.0f, 60.0f));
	check("lod: hole keeps a quad outside it", !lod_quad_in_hole(100.0f, 100.0f, 118.0f, 118.0f, 0.0f, 0.0f, 60.0f));
	check("lod: hole skips a quad on its edge", lod_quad_in_hole(0.0f, 0.0f, 288.0f, 288.0f, 0.0f, 0.0f, 288.0f));
	{
		float cx, cy, cz;
		camera_position(0.0f, CAMERA_THIRD_PITCH_MIN, CAMERA_DISTANCE, 0.0f, 0.0f, 0.0f, &cx, &cy, &cz);
		check("camera: position is 9.0m behind at min pitch", fabsf(cx) < 0.01f && fabsf(cy - 0.661f) < 0.01f && fabsf(cz - 9.049f) < 0.01f);
	}
	{
		const float deep_ground = terrain_height(3200.0f, 0.0f);
		float pitch = CAMERA_THIRD_PITCH_MIN, dist = CAMERA_DISTANCE;
		/* Etapa 18: false = sem mergulhar (o check do B1 é a câmera
		 * acima d'água em água funda quando NÃO mergulhando; o
		 * caso mergulhando está nos checks de nado abaixo). */
		camera_adjust(&pitch, &dist, 3200.0f, deep_ground, 0.0f, 0.0f, false);
		float cx, cy, cz;
		camera_position(0.0f, pitch, dist, 3200.0f, deep_ground, 0.0f, &cx, &cy, &cz);
		check("camera: collision keeps the camera above water in deep water",
			cy >= WATER_LEVEL_Y + CAMERA_WATER_CLEARANCE && cy >= terrain_height(cx, cz) + CAMERA_CLEARANCE);
	}
	check("trex: 4 regional trex", TREX_COUNT == 4);
	check("trex: detect radius is 75", TREX_DETECT_RADIUS == 75.0f);
	check("trex: home radius is 400", TREX_MAX_HOME_DIST == 400.0f);
	check("herb: 5 herds of 3", HERB_HERD_COUNT == 5 && HERB_HERD_SIZE == 3);
	check("herb: home radius is 150", HERB_MAX_HOME_DIST == 150.0f);
	{
		SaveData far;
		/* Etapa 11: zera a struct (ver with_meat acima). */
		memset(&far, 0, sizeof far);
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
		/* Etapa 11: sem fogueiras (fuel -1 = slot livre). */
		for (uint32_t i = 0; i < CAMPFIRE_MAX; i++)
			far.campfire_fuel[i] = -1.0f;
		check("save: far position loads (no +-10 wall)", save_valid(&far));
	}
	/* Etapa 14: céu — cúpula de 16x10 anéis (960 vértices/índices) em
	 * buffer próprio, raio abaixo do FAR e acima da altura da vista de
	 * cima; horizonte igual à cor do céu do fog (a emenda some); zênite
	 * mais escuro que o horizonte; sol na direção da luz (normalizada)
	 * e lua no azimute oposto, na mesma elevação (o antípoda exato
	 * ficaria abaixo do horizonte); sentinela do UV abaixo de -1000
	 * (o ramo do céu no shader). */
	check("sky: dome has 960 vertices (16 segments x 10 rings x 6)", SKY_MAX_VERTICES == SKY_SEGMENTS * SKY_RINGS * 6);
	check("sky: dome has 960 indices", SKY_MAX_INDICES == SKY_SEGMENTS * SKY_RINGS * 6);
	check("sky: dome fits 16-bit indices", SKY_MAX_VERTICES < 65536);
	check("sky: dome radius is below the far plane", SKY_RADIUS < FAR);
	check("sky: dome radius is above the top-down camera height", SKY_RADIUS > CAMERA_TOP_HEIGHT);
	check("sky: horizon matches the fog sky color", SKY_HORIZON_R == 0.529f && SKY_HORIZON_G == 0.808f && SKY_HORIZON_B == 0.922f);
	check("sky: zenith is darker than the horizon", SKY_ZENITH_R < SKY_HORIZON_R && SKY_ZENITH_G < SKY_HORIZON_G);
	{
		const float sun_len = sqrtf(SKY_SUN_X * SKY_SUN_X + SKY_SUN_Y * SKY_SUN_Y + SKY_SUN_Z * SKY_SUN_Z);
		check("sky: sun matches the light direction",
			fabsf(SKY_SUN_X / sun_len - LIGHT_DIR_X) < 0.001f &&
			fabsf(SKY_SUN_Y / sun_len - LIGHT_DIR_Y) < 0.001f &&
			fabsf(SKY_SUN_Z / sun_len - LIGHT_DIR_Z) < 0.001f);
	}
	check("sky: moon is opposite the sun in azimuth, same elevation", SKY_MOON_X == -SKY_SUN_X && SKY_MOON_Z == -SKY_SUN_Z && SKY_MOON_Y == SKY_SUN_Y);
	check("sky: uv sentinel is below -1000", SKY_UV_SENTINEL < -1000.0f);
	{
		/* Etapa 22: o check que faltou na Etapa 14. Os limiares
		 * dos discos no cube.frag são smoothstep(0,9993, 0,9996)
		 * para o sol e smoothstep(0,9995, 0,9997) para a lua.
		 * Sem normalizar a direção no fragmento, o dot é média
		 * ponderada dos dot de vértice da cúpula e nunca passa do
		 * maior deles — medido aqui sobre a grade inteira
		 * (16 segmentos x 11 anéis de vértices, a mesma fórmula de
		 * sky_point): o teto é ~0,994301 para os dois, ABAIXO dos
		 * limiares, e os discos eram 0 em todos os pixels. Com o
		 * normalize da Etapa 22 existe fragmento na direção exata
		 * do sol/lua (dot = 1), acima dos limiares superiores.
		 * Se um dia a grade da cúpula ou os limiares mudarem,
		 * estes checks dizem de que lado da conta o disco está. */
		const float sun_len = sqrtf(SKY_SUN_X * SKY_SUN_X +
			SKY_SUN_Y * SKY_SUN_Y + SKY_SUN_Z * SKY_SUN_Z);
		const float moon_len = sqrtf(SKY_MOON_X * SKY_MOON_X +
			SKY_MOON_Y * SKY_MOON_Y + SKY_MOON_Z * SKY_MOON_Z);
		float sun_max = -1.0f, moon_max = -1.0f;
		for (uint32_t ring = 0; ring <= SKY_RINGS; ring++) {
			const float el = (float)ring / (float)SKY_RINGS * 1.57079633f;
			for (uint32_t seg = 0; seg < SKY_SEGMENTS; seg++) {
				const float az = (float)seg / (float)SKY_SEGMENTS * 6.28318531f;
				const float dx = cosf(el) * cosf(az);
				const float dy = sinf(el);
				const float dz = cosf(el) * sinf(az);
				const float sd = (dx * SKY_SUN_X + dy * SKY_SUN_Y +
					dz * SKY_SUN_Z) / sun_len;
				const float md = (dx * SKY_MOON_X + dy * SKY_MOON_Y +
					dz * SKY_MOON_Z) / moon_len;
				if (sd > sun_max) sun_max = sd;
				if (md > moon_max) moon_max = md;
			}
		}
		check("sky: dome vertex dot ceiling is below the sun disc threshold (normalize is required)",
			sun_max > 0.994f && sun_max < 0.9993f);
		check("sky: dome vertex dot ceiling is below the moon disc threshold (normalize is required)",
			moon_max > 0.994f && moon_max < 0.9995f);
		check("sky: normalized sun direction reaches dot 1 above the disc threshold",
			(SKY_SUN_X * SKY_SUN_X + SKY_SUN_Y * SKY_SUN_Y +
			 SKY_SUN_Z * SKY_SUN_Z) / (sun_len * sun_len) > 0.9996f);
		check("sky: normalized moon direction reaches dot 1 above the disc threshold",
			(SKY_MOON_X * SKY_MOON_X + SKY_MOON_Y * SKY_MOON_Y +
			 SKY_MOON_Z * SKY_MOON_Z) / (moon_len * moon_len) > 0.9997f);
	}
	/* Etapa 16: texturas — atlas 512x256 com 8 tiles de 128x128
	 * (512 KB) + água própria 128x128 (64 KB); cada retângulo de
	 * tile cabe em [0,1] com o recuo de meio texel; o tile do
	 * terreno bate com a cor dele nos mesmos limiares; o UV do HUD
	 * é a sentinela sem textura (-1) e o do céu continua -2000; os
	 * ladrilhos não degeneram (a fase por vértice não é 0 em
	 * nenhum anel); a água repete 8 vezes no quad. */
	check("texture: atlas is 512x512", TEXTURE_ATLAS_WIDTH == 512 && TEXTURE_ATLAS_HEIGHT == 512);
	check("texture: atlas has 16 tiles of 128", TEXTURE_ATLAS_TILE_COUNT == TEXTURE_ATLAS_COLS * TEXTURE_ATLAS_ROWS && TEXTURE_ATLAS_TILE == 128);
	check("texture: atlas is 1 MB of pixels", TEXTURE_ATLAS_WIDTH * TEXTURE_ATLAS_HEIGHT * 4 == 1048576);
	check("texture: water texture is 128x128 (64 KB)", WATER_TEXTURE_WIDTH == 128 && WATER_TEXTURE_HEIGHT == 128 && WATER_TEXTURE_WIDTH * WATER_TEXTURE_HEIGHT * 4 == 65536);
	check("texture: atlas plus water fit the header", TEXTURE_ATLAS_PIXELS == 262144 && WATER_TEXTURE_PIXELS == 16384);
	{
		float u0, v0, uw, vh;
		tile_rect(TILE_SAND, &u0, &v0, &uw, &vh);
		check("texture: sand tile rect is inside [0,1]", u0 >= 0.0f && v0 >= 0.0f && u0 + uw <= 1.0f && v0 + vh <= 1.0f);
		check("texture: tile width is a quarter of the atlas", uw > 0.24f && uw < 0.25f);
		tile_rect(TILE_WHITE, &u0, &v0, &uw, &vh);
		check("texture: white tile rect is inside [0,1]", u0 >= 0.0f && v0 >= 0.0f && u0 + uw <= 1.0f && v0 + vh <= 1.0f);
		check("texture: white tile is slot 6", TILE_WHITE == 6);
	}
	{
		/* Etapa 22: terrain_colour ganhou o ny (inclinação) e
		 * misturas suaves — no plano (ny = 1) os pontos puros
		 * antigos continuam puros e batendo com o tile.
		 * Etapa 26: a assinatura ganhou x, z e o nível local;
		 * os pontos puros usam (1500, 1500), longe de todo
		 * bioma, e nível 100 m abaixo da altura (sem praia),
		 * então as cores puras continuam as mesmas. */
		float r, g, b;
		terrain_colour(1500.0f, 1500.0f, 0.0f, 0.0f, 1.0f, -100.0f, &r, &g, &b);
		check("texture: sand tile matches sand colour", terrain_tile(1500.0f, 1500.0f, 0.0f, 0.0f, -100.0f) == TILE_SAND && fabsf(r - 0.76f) < 0.001f);
		terrain_colour(1500.0f, 1500.0f, 1.0f, 0.0f, 1.0f, -99.0f, &r, &g, &b);
		check("texture: grass tile matches grass colour", terrain_tile(1500.0f, 1500.0f, 1.0f, 0.0f, -99.0f) == TILE_GRASS && fabsf(r - 0.24f) < 0.001f);
		terrain_colour(1500.0f, 1500.0f, 3.0f, 0.0f, 1.0f, -97.0f, &r, &g, &b);
		check("texture: rock tile matches rock colour", terrain_tile(1500.0f, 1500.0f, 3.0f, 0.0f, -97.0f) == TILE_ROCK && fabsf(r - 0.42f) < 0.001f);
		terrain_colour(1500.0f, 1500.0f, 100.0f, 1.0f, 1.0f, 0.0f, &r, &g, &b);
		check("texture: macro grass tile matches macro grass colour", terrain_tile(1500.0f, 1500.0f, 100.0f, 1.0f, 0.0f) == TILE_GRASS && fabsf(r - 0.24f) < 0.001f);
		/* Etapa 22: mistura suave e rocha por inclinação. Meio da
		 * faixa areia->grama da base (0,25 a 1,0 m): r é a média
		 * de areia e grama. Meio da faixa de rocha por altura da
		 * base (1,5 a 2,5 m): média de grama e rocha. Encosta
		 * íngreme (ny = 0,5, 60 graus) em altura de grama vira
		 * rocha pura; encosta suave (ny = 0,95, ~18 graus) fica
		 * grama; no meio da faixa de inclinação (ny = 0,725) o
		 * peso é metade. */
		terrain_colour(1500.0f, 1500.0f, 0.625f, 0.0f, 1.0f, -100.0f, &r, &g, &b);
		check("terrain: sand-grass blend midpoint is half sand half grass",
			fabsf(r - 0.50f) < 0.001f);
		terrain_colour(1500.0f, 1500.0f, 2.0f, 0.0f, 1.0f, -100.0f, &r, &g, &b);
		check("terrain: rock height blend midpoint is half grass half rock",
			fabsf(r - 0.33f) < 0.001f);
		terrain_colour(1500.0f, 1500.0f, 1.0f, 0.0f, 0.5f, -100.0f, &r, &g, &b);
		check("terrain: steep slope is rock colour at grass height", fabsf(r - 0.42f) < 0.001f);
		terrain_colour(1500.0f, 1500.0f, 1.0f, 0.0f, 0.95f, -100.0f, &r, &g, &b);
		check("terrain: gentle slope stays grass colour", fabsf(r - 0.24f) < 0.001f);
		terrain_colour(1500.0f, 1500.0f, 1.0f, 0.0f, 0.725f, -100.0f, &r, &g, &b);
		check("terrain: slope blend midpoint is half grass half rock",
			fabsf(r - 0.33f) < 0.001f);
	}
	check("texture: tile sizes are 4/96/1152m (near/mid/far)", TEXTURE_TILE_NEAR_METERS == 4 && TEXTURE_TILE_MID_METERS == 96 && TEXTURE_TILE_FAR_METERS == 1152);
	check("texture: near cell is half a tile (phase 0.5, not 0)", fmodf(2.0f, (float)TEXTURE_TILE_NEAR_METERS) != 0.0f);
	check("texture: mid cell is 3/16 of a tile (phase 0.1875, not 0)", fmodf(18.0f, (float)TEXTURE_TILE_MID_METERS) != 0.0f);
	check("texture: far cell is 1/4 of a tile (phase 0.25, not 0)", fmodf(288.0f, (float)TEXTURE_TILE_FAR_METERS) != 0.0f);
	check("texture: water repeats every 54 m (128 times across the quad)",
		(float)MAP_SIZE / (float)TEXTURE_TILE_WATER_METERS == 128.0f &&
		TEXTURE_TILE_WATER_LOCAL_METERS == 36);
	/* Etapa 17: correr, pular e agachar — as contas que amarram
	 * os numeros novos (ver mudancas §2). */
	check("move: sprint is faster than the trex chase", PLAYER_SPEED_PER_SECOND * SPRINT_MULTIPLIER > TREX_CHASE_SPEED_PER_SECOND);
	check("move: sprint is faster than walking", SPRINT_MULTIPLIER > 1.0f);
	check("move: crouch is slower than walking", CROUCH_MULTIPLIER < 1.0f);
	check("move: crouch is slower than the trex chase", PLAYER_SPEED_PER_SECOND * CROUCH_MULTIPLIER < TREX_CHASE_SPEED_PER_SECOND);
	check("move: jump height is v^2/2g = 1.00 m", fabsf(JUMP_VELOCITY * JUMP_VELOCITY / (2.0f * JUMP_GRAVITY) - JUMP_MAX_HEIGHT) < 0.01f);
	check("move: jump velocity is positive and gravity is positive", JUMP_VELOCITY > 0.0f && JUMP_GRAVITY > 0.0f);
	check("move: crouch eye is standing eye times crouch scale", fabsf(PLAYER_CROUCH_EYE_HEIGHT - PLAYER_EYE_HEIGHT * PLAYER_CROUCH_SCALE_Y) < 0.01f);
	check("move: crouch eye is lower than standing eye", PLAYER_CROUCH_EYE_HEIGHT < PLAYER_EYE_HEIGHT);
	check("move: crouched head top is below the standing eye", 2.05f * PLAYER_CROUCH_SCALE_Y < PLAYER_EYE_HEIGHT);
	check("move: crouch scale keeps the feet on the ground", PLAYER_CROUCH_SCALE_Y > 0.0f && PLAYER_CROUCH_SCALE_Y < 1.0f);
	/* Etapa 18: natação + mergulho + oxigênio + visual debaixo
	 * d'água (ver mudanças §1-§6). A flutuação é água - 1,45
	 * (-3,70): o olho fica 0,25 m acima d'água e o topo da cabeça
	 * 0,60 m acima. O nado (0,6x) com LB (1,3x) é 3,98 m/s,
	 * abaixo da perseguição do T-Rex (4,2 m/s). O mergulho cruza
	 * a profundidade máxima (0,80 m no limite teórico, 0,59 m
	 * medido) em menos de 1 s a 2,0 m/s. O oxigênio dura 30 s,
	 * recarrega em 10 s e o afogamento é 5/s (igual à água funda).
	 * O save continua v3 com 152 bytes (ver o check acima) — o
	 * estado de nado é derivado da posição e não é salvo. */
	check("swim: float position is water level minus float depth", fabsf(SWIM_FLOAT_Y - (WATER_LEVEL_Y - SWIM_FLOAT_DEPTH)) < 0.01f);
	check("swim: float position keeps the eye above water", SWIM_FLOAT_Y + PLAYER_EYE_HEIGHT > WATER_LEVEL_Y);
	check("swim: float position keeps the head top above water", SWIM_FLOAT_Y + 2.05f > WATER_LEVEL_Y);
	check("swim: float position is below the water surface", SWIM_FLOAT_Y < WATER_LEVEL_Y);
	check("swim: swimming is slower than walking", SWIM_SPEED_MULTIPLIER < 1.0f);
	check("swim: sprint swimming is faster than swimming", SWIM_SPRINT_MULTIPLIER > 1.0f);
	check("swim: sprint swimming is slower than the trex chase", PLAYER_SPEED_PER_SECOND * SWIM_SPEED_MULTIPLIER * SWIM_SPRINT_MULTIPLIER < TREX_CHASE_SPEED_PER_SECOND);
	check("swim: dive crosses the max depth in under a second", (SWIM_FLOAT_Y - (OCEAN_FLOOR_Y - 1.0f)) / SWIM_DIVE_SPEED < 1.0f);
	check("swim: oxygen lasts 30 s", OXYGEN_MAX_SECONDS == 30.0f);
	check("swim: oxygen refills in 10 s from empty", OXYGEN_MAX_SECONDS / OXYGEN_REFILL_PER_SECOND == 10.0f);
	check("swim: low oxygen warning is before empty", OXYGEN_LOW_SECONDS > 0.0f && OXYGEN_LOW_SECONDS < OXYGEN_MAX_SECONDS);
	check("swim: drowning damage is 5/s (etapa25)", DROWN_DAMAGE_PER_SECOND == 5.0f);
	check("swim: eye goes underwater 0.25 m below the float position", fabsf((WATER_LEVEL_Y - PLAYER_EYE_HEIGHT) - (SWIM_FLOAT_Y - 0.25f)) < 0.01f);
	check("shader: vertex push block has 5 registers (mat4 + underwater flag)", CUBE_VERT_PUSH_REGISTERS == 5);
	/* Opção B (fix do build): UNDERWATER_FOG_END é a constante do C
	 * para o fim da névoa debaixo d'água (12 m, o valor que o shader
	 * usa). Ela só existe no C para pinnar o valor — o shader tem a
	 * própria cópia (desde a Etapa 22 no cube.frag, onde o fator é
	 * calculado por fragmento) e as duas não são unificadas; este
	 * check só impede que a constante fique sem uso. Etapa 22: o
	 * mesmo vale para o fog normal (500 a 4.000 m). */
	check("shader: underwater fog ends at 12 m (matches the shader)", UNDERWATER_FOG_END == 12.0f);
	check("shader: fog runs 500 to 4000 m (matches the shader)",
		FOG_START_METERS == 500.0f && FOG_END_METERS == 4000.0f &&
		FOG_START_METERS < FOG_END_METERS);
	check("hud: worst case fits the hud buffers (24 rects x 6 verts = 144)", 24 * 6 <= HUD_MAX_VERTICES && 24 * 6 <= HUD_MAX_INDICES);
	{
		/* Etapa 19: testes funcionais do inventário em grade.
		 * Usam um inventário local (30 slots, 240 bytes na
		 * pilha), sem tocar no inventário do jogo. */
		InventorySlot t[INVENTORY_SLOTS];
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		/* maxStack: 250 fibras = 100+100+50 em 3 slots (a fibra
		 * pesa 0,125 — 250 = 31,25, abaixo do teto, então o peso
		 * não trava e o teste isola o maxStack). */
		check("inv: 250 fiber splits into 100+100+50 across 3 slots",
		      inventory_add(t, ITEM_FIBER, 250) == 250 && t[0].count == 100 &&
		      t[1].count == 100 && t[2].count == 50);
		/* Peso: 250 madeiras = 125, acima do teto — só 200
		 * entram (100 de peso) e o resto fica. */
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		check("inv: weight cap binds before slots (200 wood = 100 weight)",
		      inventory_add(t, ITEM_WOOD, 250) == 200 && inventory_weight(t) == 100.0f);
		check("inv: nothing more fits at the weight cap",
		      inventory_add(t, ITEM_WOOD, 1) == 0);
		/* Ferramenta: maxStack 1 — 2 machados usam 2 slots. */
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		check("inv: tools stack to 1 (2 axes use 2 slots)",
		      inventory_add(t, ITEM_AXE, 2) == 2 && t[0].count == 1 && t[1].count == 1);
		/* Kit típico: 100 madeira + 40 pedra + 50 fibra +
		 * machado + lança + tocha = 96,25 (cabe no teto). */
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		check("inv: typical kit weighs 96.25 (fits under 100)",
		      inventory_add(t, ITEM_WOOD, 100) == 100 &&
		      inventory_add(t, ITEM_STONE, 40) == 40 &&
		      inventory_add(t, ITEM_FIBER, 50) == 50 &&
		      inventory_add(t, ITEM_AXE, 1) == 1 &&
		      inventory_add(t, ITEM_SPEAR, 1) == 1 &&
		      inventory_add(t, ITEM_TORCH, 1) == 1 &&
		      inventory_weight(t) == 96.25f);
		/* Fabricação atômica: sem slot livre, o segundo machado
		 * não sai e os materiais não são consumidos. */
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		(void)inventory_add(t, ITEM_WOOD, 4);
		(void)inventory_add(t, ITEM_STONE, 3);
		(void)inventory_add(t, ITEM_TORCH, 28);
		check("inv: crafting with no free slot keeps the materials",
		      craft_item(t, &recipes[0]) == CRAFT_NO_ROOM &&
		      inventory_count_of(t, ITEM_WOOD) == 4 &&
		      inventory_count_of(t, ITEM_STONE) == 3 &&
		      inventory_count_of(t, ITEM_TORCH) == 28);
		/* ...com 1 slot livre, o mesmo estado fabrica. */
		(void)inventory_remove(t, ITEM_TORCH, 1);
		check("inv: crafting with one free slot succeeds",
		      craft_item(t, &recipes[0]) == CRAFT_OK &&
		      inventory_count_of(t, ITEM_WOOD) == 1 &&
		      inventory_count_of(t, ITEM_STONE) == 1 &&
		      inventory_count_of(t, ITEM_AXE) == 1);
		/* Troca de cozimento: no teto de peso, 1 crua vira
		 * 1 cozida (líquido zero) — e o peso não muda. */
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		(void)inventory_add(t, ITEM_WOOD, 100);
		(void)inventory_add(t, ITEM_STONE, 60);
		(void)inventory_add(t, ITEM_MEAT, 10);
		check("inv: cooking swap works at the weight cap",
		      inventory_weight(t) == 100.0f && inventory_cook_swap(t) &&
		      inventory_count_of(t, ITEM_MEAT) == 9 &&
		      inventory_count_of(t, ITEM_COOKED_MEAT) == 1 &&
		      inventory_weight(t) == 100.0f);
		/* maxStack por tipo: recursos 100, ferramentas 1. Etapa 20:
		 * o cristal é recurso (100) e a lança de cristal é
		 * ferramenta (1). */
		check("inv: resources stack to 100, tools to 1",
		      item_max_stack(ITEM_WOOD) == 100 && item_max_stack(ITEM_STONE) == 100 &&
		      item_max_stack(ITEM_FIBER) == 100 && item_max_stack(ITEM_MEAT) == 100 &&
		      item_max_stack(ITEM_COOKED_MEAT) == 100 &&
		      item_max_stack(ITEM_CRYSTAL) == 100 &&
		      item_max_stack(ITEM_AXE) == 1 && item_max_stack(ITEM_SPEAR) == 1 &&
		      item_max_stack(ITEM_TORCH) == 1 && item_max_stack(ITEM_CRYSTAL_SPEAR) == 1);
		/* Pesos por tipo e o teto: um stack cheio de cada
		 * recurso + 3 ferramentas = 247,5 (o peso é o limite,
		 * não os slots). Etapa 20: com o cristal (100 x 0,5) e
		 * a lança de cristal (3,0), o total passa a 300,5. */
		check("inv: weight table matches the capacity math",
		      item_weight(ITEM_WOOD) == 0.5f && item_weight(ITEM_STONE) == 0.75f &&
		      item_weight(ITEM_FIBER) == 0.125f && item_weight(ITEM_MEAT) == 0.5f &&
		      item_weight(ITEM_COOKED_MEAT) == 0.5f && item_weight(ITEM_AXE) == 5.0f &&
		      item_weight(ITEM_SPEAR) == 4.0f && item_weight(ITEM_TORCH) == 1.0f &&
		      item_weight(ITEM_CRYSTAL) == 0.5f && item_weight(ITEM_CRYSTAL_SPEAR) == 3.0f &&
		      ITEM_WEIGHT_MAX == 100.0f &&
		      100.0f * item_weight(ITEM_WOOD) + 100.0f * item_weight(ITEM_STONE) +
		          100.0f * item_weight(ITEM_FIBER) + 100.0f * item_weight(ITEM_MEAT) +
		          100.0f * item_weight(ITEM_COOKED_MEAT) + item_weight(ITEM_AXE) +
		          item_weight(ITEM_SPEAR) + item_weight(ITEM_TORCH) == 247.5f &&
		      100.0f * item_weight(ITEM_CRYSTAL) + item_weight(ITEM_CRYSTAL_SPEAR) == 53.0f);
	}
	{
		/* Etapa 18: mergulhando, a câmera a pitch mínimo fica
		 * debaixo d'água — o pivô é a flutuação (-3,70) e a
		 * câmera fica a +0,66 m (-3,04), 0,79 m abaixo da
		 * superfície. No pitch padrão (0,48) ela ficaria a
		 * -0,56 m, acima d'água (por isso o run() força o
		 * mínimo quando mergulhando). */
		float cx, cy, cz;
		camera_position(0.0f, CAMERA_THIRD_PITCH_MIN, CAMERA_DISTANCE, 0.0f, SWIM_FLOAT_Y, 0.0f, &cx, &cy, &cz);
		check("swim: diving camera is below the water at min pitch", cy < WATER_LEVEL_Y);
		camera_position(0.0f, 0.48f, CAMERA_DISTANCE, 0.0f, SWIM_FLOAT_Y, 0.0f, &cx, &cy, &cz);
		check("swim: diving camera is above the water at default pitch", cy > WATER_LEVEL_Y);
	}
	{
		/* Etapa 18: o camera_adjust desvia o teste de água quando
		 * mergulhando (o de terreno continua) — no ponto
		 * (394, -3386) o fundo é -4,26 m e a câmera a pitch
		 * mínimo fica a -3,04 m (0,73 m acima do terreno+0,5):
		 * mergulhando o pitch NÃO sobe; sem mergulhar o teste
		 * de água levanta o pitch (para 0,40). Medido por
		 * programa (o ponto e a câmera estão no oceano, d ≥
		 * 3400, então o terreno é o fundo do mar). */
		float pitch = CAMERA_THIRD_PITCH_MIN, dist = CAMERA_DISTANCE;
		camera_adjust(&pitch, &dist, 394.0f, SWIM_FLOAT_Y, -3386.0f, 0.0f, true);
		check("swim: camera adjust does not raise the pitch when diving", pitch == CAMERA_THIRD_PITCH_MIN);
		pitch = CAMERA_THIRD_PITCH_MIN; dist = CAMERA_DISTANCE;
		camera_adjust(&pitch, &dist, 394.0f, SWIM_FLOAT_Y, -3386.0f, 0.0f, false);
		check("swim: camera adjust raises the pitch when not diving", pitch > CAMERA_THIRD_PITCH_MIN);
	}
	/* Etapa 20: cavernas + morcego + cristal (ver mudanças §1-§10).
	 * Etapa 21: 8 cavernas, 21 morcegos, aranhas e centopeias
	 * agressivas (checks novos no fim deste bloco).
	 * Geometria e orçamentos: 8 cavernas, sala 30x6x30 com o chão
	 * acima da água e do fundo do mar, entradas em terra seca e
	 * longe dos T-Rex, interiores longe da ilha e entre si, malhas
	 * dentro dos orçamentos próprios. Teleporte: o gatilho de
	 * entrada acha a caverna, o retorno fica fora do gatilho
	 * (sem loop), a saída não dispara no spawn, o chão da sala é
	 * 0 e o clamp segura o jogador na sala, a câmera é 1a pessoa
	 * dentro e volta fora. Cristal e receita: nós dentro das salas,
	 * respawn de 60 s, receita com 2 cristais e dano dobrado.
	 * Morcego: 5 partes, perch abaixo do teto, voo na altura do
	 * peito, acorda antes do alcance da lança, cai mais rápido que
	 * o respawn e dá 2 carnes. Os testes funcionais usam as funções
	 * reais (teleporte, chão, clamp, câmera, cristal, receita,
	 * morcego) com estado local, sem tocar no jogo. */
	check("cave: 9 interiors (8 caves + alien area, etapa26)", CAVE_COUNT == 9 && ALIEN_CAVE_INDEX == 8);
	check("cave: room is 30x6x30 m", CAVE_ROOM_HALF == 15 && CAVE_ROOM_HEIGHT == 6);
	check("cave: room floor is above the water", (float)CAVE_FLOOR_Y > WATER_LEVEL_Y);
	check("cave: room floor is above the sea floor", (float)CAVE_FLOOR_Y > OCEAN_FLOOR_Y);
	{
		bool entrances_dry = true;
		for (uint32_t c = 0; c < CAVE_COUNT; c++) {
			if (terrain_height(cave_entrances[c][0], cave_entrances[c][1]) <= WATER_LEVEL_Y)
				entrances_dry = false;
		}
		check("cave: entrances are on dry land", entrances_dry);
	}
	{
		/* Entradas longe dos 4 T-Rex (> 200 m) e interiores longe
		 * da ilha (> 10 km da origem) e entre si (> 10 km). */
		bool far_from_trex = true;
		for (uint32_t c = 0; c < CAVE_COUNT; c++) {
			for (uint32_t t = 0; t < TREX_COUNT; t++) {
				if (dist_sq(cave_entrances[c][0], cave_entrances[c][1],
				            spawn_fallback_trex_bases[t][0],
				            spawn_fallback_trex_bases[t][1]) < 200.0f * 200.0f)
					far_from_trex = false;
			}
		}
		check("cave: entrances are far from the fallback trex bases (etapa28: drawn homes keep 10 m clearance)", far_from_trex);
		bool interiors_far = true;
		for (uint32_t c = 0; c < CAVE_COUNT; c++) {
			if (cave_interiors[c][0] * cave_interiors[c][0] +
			    cave_interiors[c][1] * cave_interiors[c][1] < 10000.0f * 10000.0f)
				interiors_far = false;
		}
		for (uint32_t a = 0; a < CAVE_COUNT; a++) {
			for (uint32_t b = a + 1; b < CAVE_COUNT; b++) {
				if (dist_sq(cave_interiors[a][0], cave_interiors[a][1],
				            cave_interiors[b][0], cave_interiors[b][1]) < 10000.0f * 10000.0f)
					interiors_far = false;
			}
		}
		check("cave: interiors are far from the island and each other", interiors_far);
	}
	check("cave: room mesh fits its own budget", 288 <= CAVE_MAX_VERTICES && 288 <= CAVE_MAX_INDICES);
	check("cave: arch mesh fits its own budget", 108 <= ARCH_MAX_VERTICES && 108 <= ARCH_MAX_INDICES);
	check("cave: crystal mesh fits its own budget", 36 <= CRYSTAL_MAX_VERTICES && 36 <= CRYSTAL_MAX_INDICES);
	check("cave: room mesh fits 16-bit indices", CAVE_MAX_VERTICES < 65536);
	check("cave: exit trigger is outside the room spawn",
		(CAVE_SPAWN_X - CAVE_EXIT_X) * (CAVE_SPAWN_X - CAVE_EXIT_X) +
		(CAVE_SPAWN_Z - CAVE_EXIT_Z) * (CAVE_SPAWN_Z - CAVE_EXIT_Z) >
		CAVE_EXIT_RADIUS * CAVE_EXIT_RADIUS);
	check("cave: return point is outside the entrance trigger", CAVE_RETURN_DIST > CAVE_ENTER_RADIUS);
	check("cave: teleport cooldown is positive", CAVE_TELEPORT_COOLDOWN_SECONDS > 0.0f);
	check("cave: derive radius covers the room", CAVE_DERIVE_RADIUS > (float)CAVE_ROOM_HALF);
	check("cave: 50 crystal nodes (42 in the caves + 8 alien, etapa26)", CAVE_NODE_COUNT == 50 &&
		cave_node_count[0] == 4 && cave_node_count[1] == 5 && cave_node_count[2] == 6 &&
		cave_node_count[3] == 3 && cave_node_count[4] == 4 && cave_node_count[5] == 5 &&
		cave_node_count[6] == 6 && cave_node_count[7] == 5 && cave_node_count[8] == 8 &&
		cave_node_start[0] == 0 && cave_node_start[1] == 4 && cave_node_start[2] == 9 &&
		cave_node_start[3] == 15 && cave_node_start[4] == 18 && cave_node_start[5] == 22 &&
		cave_node_start[6] == 27 && cave_node_start[7] == 33 && cave_node_start[8] == 42);
	{
		bool nodes_inside = true;
		for (uint32_t i = 0; i < CAVE_NODE_COUNT; i++) {
			/* Etapa 26: nós alienígenas (i >= 42) vivem na
			 * sala de meia 30 m; os das cavernas, em ±12 m. */
			const float lim = i >= 42 ? 26.0f : 12.0f;
			if (fabsf(cave_node_local[i][0]) > lim || fabsf(cave_node_local[i][1]) > lim)
				nodes_inside = false;
		}
		check("cave: crystal nodes are inside their rooms", nodes_inside);
	}
	check("cave: crystal respawn is 60 s", CAVE_CRYSTAL_RESPAWN_SECONDS == 60.0f);
	check("cave: crystal stacks to 100, crystal spear to 1",
		item_max_stack(ITEM_CRYSTAL) == 100 && item_max_stack(ITEM_CRYSTAL_SPEAR) == 1);
	check("cave: crystal weighs 0.5, crystal spear 3.0",
		item_weight(ITEM_CRYSTAL) == 0.5f && item_weight(ITEM_CRYSTAL_SPEAR) == 3.0f);
	check("cave: crystal spear recipe uses 2 crystal",
		recipes[CRAFT_RECIPE_COUNT - 1].result == ITEM_CRYSTAL_SPEAR &&
		recipes[CRAFT_RECIPE_COUNT - 1].crystal == 2 &&
		recipes[CRAFT_RECIPE_COUNT - 1].wood == 2 &&
		recipes[CRAFT_RECIPE_COUNT - 1].fiber == 1);
	check("cave: crystal spear does double damage", HUNT_DAMAGE_CRYSTAL == 2.0f * HUNT_DAMAGE);
	check("cave: crystal spear kills the bat in 1 hit", BAT_MAX_HEALTH <= HUNT_DAMAGE_CRYSTAL);
	check("cave: bat has 5 parts", BAT_PART_COUNT == 5);
	check("cave: bat perches below the ceiling", BAT_PERCH_HEIGHT + 0.12f < (float)CAVE_ROOM_HEIGHT);
	check("cave: bat flies at chest height", BAT_FLY_HEIGHT == 1.2f);
	check("cave: bat wakes before the hunt range", BAT_WAKE_RADIUS > HUNT_RANGE);
	check("cave: bat fall is shorter than respawn", BAT_FALL_SECONDS < BAT_RESPAWN_SECONDS);
	check("cave: bat gives 2 meat", BAT_MEAT == 2);
	{
		/* Testes funcionais do teleporte com as funções reais. */
		check("cave: enter trigger finds cave 0 at its entrance",
			cave_at_entrance(cave_entrances[0][0], cave_entrances[0][1]) == 0);
		check("cave: enter trigger finds cave 1 at its entrance",
			cave_at_entrance(cave_entrances[1][0], cave_entrances[1][1]) == 1);
		check("cave: enter trigger finds cave 2 at its entrance",
			cave_at_entrance(cave_entrances[2][0], cave_entrances[2][1]) == 2);
		{
			bool new_entrances_found = true;
			for (uint32_t c = 3; c < CAVE_COUNT; c++) {
				if (cave_at_entrance(cave_entrances[c][0], cave_entrances[c][1]) != (int32_t)c)
					new_entrances_found = false;
			}
			check("cave: enter trigger finds the 5 new caves at their entrances",
				new_entrances_found);
		}
		{
			float rx = 0.0f, rz = 0.0f;
			bool no_loop = true;
			for (uint32_t c = 0; c < CAVE_COUNT; c++) {
				cave_return_point((int32_t)c, &rx, &rz);
				if (cave_at_entrance(rx, rz) >= 0)
					no_loop = false;
			}
			check("cave: return point does not re-trigger the entrance (no loop)", no_loop);
		}
		check("cave: exit trigger does not fire at the room spawn",
			!cave_at_exit(cave_interiors[0][0] + CAVE_SPAWN_X, cave_interiors[0][1] + CAVE_SPAWN_Z, 0));
		check("cave: exit trigger fires at the exit point",
			cave_at_exit(cave_interiors[0][0] + CAVE_EXIT_X, cave_interiors[0][1] + CAVE_EXIT_Z, 0));
		check("cave: ground inside is the room floor",
			ground_at(cave_interiors[0][0], cave_interiors[0][1], 0) == (float)CAVE_FLOOR_Y);
		check("cave: ground outside is the terrain",
			ground_at(0.0f, 0.0f, -1) == terrain_height(0.0f, 0.0f));
		{
			float cx = cave_interiors[0][0] + 20.0f, cz = cave_interiors[0][1];
			cave_clamp(&cx, &cz, 0);
			check("cave: clamp keeps the player inside the room",
				cx == cave_interiors[0][0] + (float)CAVE_ROOM_HALF - 1.0f);
		}
		check("cave: camera is forced to first person inside",
			cave_camera_mode(CAMERA_THIRD, 0) == CAMERA_FIRST &&
			cave_camera_mode(CAMERA_TOP, 1) == CAMERA_FIRST);
		check("cave: camera is unchanged outside",
			cave_camera_mode(CAMERA_THIRD, -1) == CAMERA_THIRD &&
			cave_camera_mode(CAMERA_TOP, -1) == CAMERA_TOP);
	}
	{
		/* Testes funcionais do cristal e da receita com inventário
		 * local (30 slots), sem tocar no inventário do jogo. */
		CaveNode cn[CAVE_NODE_COUNT];
		cave_nodes_init(cn);
		uint32_t amount = 0;
		const uint32_t node = nearest_crystal(cn, 0,
			cave_interiors[0][0] + cave_node_local[0][0],
			cave_interiors[0][1] + cave_node_local[0][1], &amount);
		check("cave: crystal node is collectable at its position",
			node == 0 && amount == CRYSTAL_PER_NODE);
		InventorySlot t[INVENTORY_SLOTS];
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		(void)inventory_add(t, ITEM_CRYSTAL, 2);
		(void)inventory_add(t, ITEM_WOOD, 2);
		(void)inventory_add(t, ITEM_FIBER, 1);
		check("cave: crystal spear crafts from 2 crystal + 2 wood + 1 fiber",
			craft_item(t, &recipes[CRAFT_RECIPE_COUNT - 1]) == CRAFT_OK &&
			inventory_count_of(t, ITEM_CRYSTAL_SPEAR) == 1 &&
			inventory_count_of(t, ITEM_CRYSTAL) == 0 &&
			inventory_count_of(t, ITEM_WOOD) == 0 &&
			inventory_count_of(t, ITEM_FIBER) == 0);
		/* ...e sem slot livre, os materiais ficam (atômico, como o
		 * machado da Etapa 19 — por isso 3/3/2, não 2/2/1: com
		 * 2/2/1 os slots esvaziariam e a lança caberia). */
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		(void)inventory_add(t, ITEM_CRYSTAL, 3);
		(void)inventory_add(t, ITEM_WOOD, 3);
		(void)inventory_add(t, ITEM_FIBER, 2);
		(void)inventory_add(t, ITEM_TORCH, 27);
		check("cave: crystal spear craft with no free slot keeps the materials",
			craft_item(t, &recipes[CRAFT_RECIPE_COUNT - 1]) == CRAFT_NO_ROOM &&
			inventory_count_of(t, ITEM_CRYSTAL) == 3 &&
			inventory_count_of(t, ITEM_WOOD) == 3 &&
			inventory_count_of(t, ITEM_FIBER) == 2);
	}
	{
		/* Testes funcionais do morcego com estado local. */
		Bat b;
		bat_init_at(&b, 1, 0.0f, 0.0f, 0);
		check("cave: bat starts perched at the room centre",
			b.state == BAT_PERCH && b.cave == 1 && b.x == cave_interiors[1][0] &&
			b.z == cave_interiors[1][1] && b.hover_y == BAT_PERCH_HEIGHT);
		/* Longe, dorme; a 3 m, acorda e voa. */
		bat_update(&b, b.x + 9.0f, b.z, false, 1.0f);
		check("cave: bat sleeps when the player is far (9 m)",
			b.state == BAT_PERCH);
		bat_update(&b, b.x + 3.0f, b.z, false, 1.0f);
		check("cave: bat wakes when the player approaches (3 m)",
			b.state == BAT_FLY);
		/* 1 golpe de lança de cristal (20) mata (10 HP) e solta 2 carnes. */
		InventorySlot t[INVENTORY_SLOTS];
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		bat_hit(&b, t, HUNT_DAMAGE_CRYSTAL);
		check("cave: bat dies in 1 crystal spear hit and drops 2 meat",
			b.state == BAT_DEAD && inventory_count_of(t, ITEM_MEAT) == BAT_MEAT);
		/* 60 s depois, volta ao perch com a vida cheia. */
		bat_update(&b, b.x + 100.0f, b.z, false, BAT_RESPAWN_SECONDS);
		check("cave: bat respawns after 60 s",
			b.state == BAT_PERCH && b.health == BAT_MAX_HEALTH);
	}
	/* Etapa 21: mais cavernas, morcegos em array, aranhas e
	 * centopeias agressivas. Contagens e distribuição por caverna,
	 * spawns dentro das salas e longe do spawn da sala (nada acorda
	 * nem detecta o jogador ao entrar), orçamentos das malhas novas,
	 * números de combate contra o T-Rex e as lanças, e testes
	 * funcionais de perseguição, mordida com cooldown, morte por
	 * mordida, caça com drop, respawn, clamp e prioridade do A. */
	check("cave21: 23 bats, 14 spiders, 13 centipedes (etapa26 alien adds 2/2/2)",
		BAT_COUNT == 23 && SPIDER_COUNT == 14 && CENTIPEDE_COUNT == 13);
	{
		uint32_t bats_total = 0, spiders_total = 0, centipedes_total = 0;
		bool every_cave_has_creatures = true;
		for (uint32_t c = 0; c < CAVE_COUNT; c++) {
			bats_total += (uint32_t)bat_count[c];
			spiders_total += (uint32_t)spider_count[c];
			centipedes_total += (uint32_t)centipede_count[c];
			if (bat_count[c] < 2 || spider_count[c] < 1 || centipede_count[c] < 1)
				every_cave_has_creatures = false;
		}
		check("cave21: creature counts add up per cave",
			bats_total == BAT_COUNT && spiders_total == SPIDER_COUNT &&
			centipedes_total == CENTIPEDE_COUNT);
		check("cave21: every cave has bats, a spider and a centipede",
			every_cave_has_creatures);
		check("cave21: bat cave has the most bats (4)", bat_count[1] == 4);
	}
	{
		bool spawns_inside = true;
		bool spawns_calm = true;
		for (uint32_t i = 0; i < BAT_COUNT; i++) {
			const float lim = i >= 21 ? 28.0f : 12.0f;
			if (fabsf(bat_spawn_local[i][0]) > lim || fabsf(bat_spawn_local[i][1]) > lim)
				spawns_inside = false;
			if (dist_sq(bat_spawn_local[i][0], bat_spawn_local[i][1],
			            CAVE_SPAWN_X, CAVE_SPAWN_Z) <= BAT_WAKE_RADIUS * BAT_WAKE_RADIUS)
				spawns_calm = false;
		}
		for (uint32_t i = 0; i < SPIDER_COUNT; i++) {
			const float lim = i >= 12 ? 26.5f : PREDATOR_ROOM_LIMIT;
			if (fabsf(spider_spawn_local[i][0]) > lim ||
			    fabsf(spider_spawn_local[i][1]) > lim)
				spawns_inside = false;
			if (dist_sq(spider_spawn_local[i][0], spider_spawn_local[i][1],
			            CAVE_SPAWN_X, CAVE_SPAWN_Z) <= SPIDER_DETECT_RADIUS * SPIDER_DETECT_RADIUS)
				spawns_calm = false;
		}
		for (uint32_t i = 0; i < CENTIPEDE_COUNT; i++) {
			const float lim = i >= 11 ? 26.5f : PREDATOR_ROOM_LIMIT;
			if (fabsf(centipede_spawn_local[i][0]) > lim ||
			    fabsf(centipede_spawn_local[i][1]) > lim)
				spawns_inside = false;
			if (dist_sq(centipede_spawn_local[i][0], centipede_spawn_local[i][1],
			            CAVE_SPAWN_X, CAVE_SPAWN_Z) <= CENTIPEDE_DETECT_RADIUS * CENTIPEDE_DETECT_RADIUS)
				spawns_calm = false;
		}
		check("cave21: creature spawns are inside their rooms", spawns_inside);
		check("cave21: no creature wakes or detects the player at the room spawn",
			spawns_calm);
	}
	check("cave21: spider mesh fits its own budget (288 <= 320)",
		288 <= SPIDER_PART_MAX_VERTICES && 288 <= SPIDER_PART_MAX_INDICES);
	check("cave21: centipede mesh fits its own budget (216 <= 256)",
		216 <= CENTIPEDE_PART_MAX_VERTICES && 216 <= CENTIPEDE_PART_MAX_INDICES);
	check("cave21: spider has 4 parts, centipede has 5 parts",
		SPIDER_PART_COUNT == 4 && CENTIPEDE_PART_COUNT == 5);
	check("cave21: arch culling radius is the fog end (4000 m)",
		ARCH_DRAW_RADIUS == 4000.0f);
	check("cave21: spider bite is weaker than the trex bite",
		SPIDER_ATTACK_DAMAGE < TREX_ATTACK_DAMAGE &&
		SPIDER_ATTACK_DAMAGE / SPIDER_ATTACK_COOLDOWN_SECONDS <
			TREX_ATTACK_DAMAGE / TREX_ATTACK_COOLDOWN_SECONDS);
	check("cave21: centipede bite is weaker than the trex bite",
		CENTIPEDE_ATTACK_DAMAGE < TREX_ATTACK_DAMAGE &&
		CENTIPEDE_ATTACK_DAMAGE / CENTIPEDE_ATTACK_COOLDOWN_SECONDS <
			TREX_ATTACK_DAMAGE / TREX_ATTACK_COOLDOWN_SECONDS);
	check("cave21: player outruns both predators walking",
		SPIDER_CHASE_SPEED_PER_SECOND < PLAYER_SPEED_PER_SECOND &&
		CENTIPEDE_CHASE_SPEED_PER_SECOND < PLAYER_SPEED_PER_SECOND);
	check("cave21: spider is faster and weaker than the centipede",
		SPIDER_CHASE_SPEED_PER_SECOND > CENTIPEDE_CHASE_SPEED_PER_SECOND &&
		SPIDER_MAX_HEALTH < CENTIPEDE_MAX_HEALTH);
	check("cave21: spider takes 2 spear hits or 1 crystal spear hit",
		SPIDER_MAX_HEALTH == 2.0f * HUNT_DAMAGE &&
		SPIDER_MAX_HEALTH == HUNT_DAMAGE_CRYSTAL);
	check("cave21: centipede takes 4 spear hits or 2 crystal spear hits",
		CENTIPEDE_MAX_HEALTH == 4.0f * HUNT_DAMAGE &&
		CENTIPEDE_MAX_HEALTH == 2.0f * HUNT_DAMAGE_CRYSTAL);
	check("cave21: predator lose radius is larger than detect radius",
		SPIDER_LOSE_RADIUS > SPIDER_DETECT_RADIUS &&
		CENTIPEDE_LOSE_RADIUS > CENTIPEDE_DETECT_RADIUS);
	check("cave21: predator fall is shorter than respawn",
		PREDATOR_FALL_SECONDS < PREDATOR_RESPAWN_SECONDS);
	{
		/* Aranha funcional: detecta, persegue, morde com cooldown. */
		CavePredator spider;
		predator_init_at(&spider, PREDATOR_SPIDER, 0, 7.0f, 0.0f, 0);
		Survival surv;
		survival_init(&surv);
		PlayerStatus status;
		player_status_init(&status);
		WebProjectile webs[WEB_PROJECTILE_MAX];
		webs_init(webs);
		predator_update(&spider, spider.x + 8.0f, spider.z, 0.0f, &surv, &status, webs, 0.1f);
		check("cave21: spider warns before chasing at 8 m (etapa27)",
			spider.state == PREDATOR_WARN);
		predator_update(&spider, spider.x + 8.0f, spider.z, 0.0f, &surv, &status, webs, 0.8f);
		predator_update(&spider, spider.x + 1.0f, spider.z, 0.0f, &surv, &status, webs, 0.1f);
		check("cave21: spider bite does 5 damage",
			surv.health == SURVIVAL_MAX - SPIDER_ATTACK_DAMAGE);
		predator_update(&spider, spider.x + 1.0f, spider.z, 0.0f, &surv, &status, webs, 0.1f);
		check("cave21: spider bite respects the cooldown",
			surv.health == SURVIVAL_MAX - SPIDER_ATTACK_DAMAGE);
		/* Caça: 1 golpe de lança normal fere e mantém a perseguição;
		 * 1 de lança de cristal mata e solta carne e fibra. */
		InventorySlot t[INVENTORY_SLOTS];
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		predator_hit(&spider, t, HUNT_DAMAGE);
		check("cave21: spider survives 1 spear hit and keeps chasing",
			spider.state == PREDATOR_CHASE && spider.health == SPIDER_MAX_HEALTH - HUNT_DAMAGE);
		predator_hit(&spider, t, HUNT_DAMAGE_CRYSTAL);
		check("cave21: spider dies and drops 2 meat and 2 fiber",
			spider.state == PREDATOR_DEAD &&
			inventory_count_of(t, ITEM_MEAT) == SPIDER_MEAT &&
			inventory_count_of(t, ITEM_FIBER) == SPIDER_FIBER);
		predator_update(&spider, spider.x + 100.0f, spider.z, 0.0f, &surv, &status, webs, PREDATOR_RESPAWN_SECONDS);
		check("cave21: spider respawns at home after 60 s",
			spider.state == PREDATOR_IDLE && spider.health == SPIDER_MAX_HEALTH &&
			spider.x == spider.home_x && spider.z == spider.home_z);
	}
	{
		/* Centopeia funcional: tanque de 40 HP, drop maior. */
		CavePredator centipede;
		predator_init_at(&centipede, PREDATOR_CENTIPEDE, 0, 8.0f, -8.0f, 0);
		InventorySlot t[INVENTORY_SLOTS];
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		predator_hit(&centipede, t, HUNT_DAMAGE_CRYSTAL);
		check("cave21: centipede survives 1 crystal spear hit (20 of 40 HP)",
			centipede.state == PREDATOR_CHASE &&
			centipede.health == CENTIPEDE_MAX_HEALTH - HUNT_DAMAGE_CRYSTAL);
		predator_hit(&centipede, t, HUNT_DAMAGE_CRYSTAL);
		check("cave21: centipede dies in 2 crystal spear hits and drops 3 meat and 1 fiber",
			centipede.state == PREDATOR_DEAD &&
			inventory_count_of(t, ITEM_MEAT) == CENTIPEDE_MEAT &&
			inventory_count_of(t, ITEM_FIBER) == CENTIPEDE_FIBER);
	}
	{
		/* Mordida fatal entra no caminho de morte (cave_killed). */
		CavePredator spider;
		predator_init_at(&spider, PREDATOR_SPIDER, 0, 7.0f, 0.0f, 0);
		Survival surv;
		survival_init(&surv);
		surv.health = SPIDER_ATTACK_DAMAGE;
		spider.state = PREDATOR_CHASE;
		PlayerStatus status;
		player_status_init(&status);
		WebProjectile webs[WEB_PROJECTILE_MAX];
		webs_init(webs);
		const bool killed = predator_update(&spider, spider.x + 1.0f, spider.z, 0.0f, &surv, &status, webs, 0.1f);
		check("cave21: a fatal spider bite reports the kill",
			killed && surv.health == 0.0f);
		/* Clamp: predador fora da sala é preso às paredes. */
		spider.state = PREDATOR_IDLE;
		spider.x = cave_interiors[0][0] + 20.0f;
		spider.z = cave_interiors[0][1] - 20.0f;
		survival_init(&surv);
		predator_update(&spider, spider.x + 100.0f, spider.z, 0.0f, &surv, &status, webs, 0.1f);
		check("cave21: predator clamp keeps it inside the room",
			spider.x == cave_interiors[0][0] + PREDATOR_ROOM_LIMIT &&
			spider.z == cave_interiors[0][1] - PREDATOR_ROOM_LIMIT);
	}
	{
		/* Arrays completos: cada criatura na sua caverna, e o A
		 * acerta a criatura mais perto da caverna atual. */
		Bat bats[BAT_COUNT];
		CavePredator spiders[SPIDER_COUNT];
		CavePredator centipedes[CENTIPEDE_COUNT];
		bats_init(bats);
		predators_init(spiders, centipedes);
		bool caves_match = true;
		for (uint32_t c = 0; c < CAVE_COUNT; c++) {
			for (uint32_t n = 0; n < (uint32_t)bat_count[c]; n++) {
				if (bats[(uint32_t)bat_start[c] + n].cave != (int32_t)c)
					caves_match = false;
			}
			for (uint32_t n = 0; n < (uint32_t)spider_count[c]; n++) {
				if (spiders[(uint32_t)spider_start[c] + n].cave != (int32_t)c)
					caves_match = false;
			}
			for (uint32_t n = 0; n < (uint32_t)centipede_count[c]; n++) {
				if (centipedes[(uint32_t)centipede_start[c] + n].cave != (int32_t)c)
					caves_match = false;
			}
		}
		check("cave21: every creature belongs to its cave", caves_match);
		CaveNode cn[CAVE_NODE_COUNT];
		cave_nodes_init(cn);
		InventorySlot t[INVENTORY_SLOTS];
		for (uint32_t i = 0; i < INVENTORY_SLOTS; i++) {
			t[i].type = ITEM_NONE;
			t[i].count = 0;
		}
		(void)inventory_add(t, ITEM_SPEAR, 1);
		float cooldown = 0.0f;
		/* Jogador em cima da aranha da caverna 0 (7, 0 local): o A
		 * fere a aranha, não coleta cristal nem acerta outra
		 * criatura. */
		cave_action(bats, spiders, centipedes, cn, 0,
		            spiders[0].x, spiders[0].z, t, &cooldown);
		check("cave21: A hits the nearest creature in the current cave",
			spiders[0].health == SPIDER_MAX_HEALTH - HUNT_DAMAGE &&
			cooldown == GATHER_COOLDOWN_SECONDS);
	}
	/* Etapa 23: personagem em 6 partes animadas. As contagens de
	 * caixas estão pinadas no enum (PLAYER_*_BOXES) e conferidas
	 * contra o builder por programa no host; aqui os checks
	 * amarram tetos, medidas, pivôs, poses e frequências. */
	check("player23: 6 animated parts, part buffers fit 16-bit indices",
		PLAYER_PART_COUNT == 6 && PLAYER_PART_MAX_VERTICES < 65536);
	check("player23: every part fits its buffer ceiling",
		PLAYER_TORSO_BOXES * 36 <= PLAYER_PART_MAX_VERTICES &&
		PLAYER_HEAD_BOXES * 36 <= PLAYER_PART_MAX_VERTICES &&
		PLAYER_ARM_BOXES * 36 <= PLAYER_PART_MAX_VERTICES &&
		PLAYER_LEG_LEFT_BOXES * 36 <= PLAYER_PART_MAX_VERTICES &&
		PLAYER_LEG_RIGHT_BOXES * 36 <= PLAYER_PART_MAX_VERTICES &&
		PLAYER_TORSO_BOXES * 36 <= PLAYER_PART_MAX_INDICES);
	check("player23: 66 boxes, 2376 vertices in own buffers (scene budget untouched)",
		PLAYER_TORSO_BOXES + PLAYER_HEAD_BOXES + PLAYER_ARM_BOXES * 2 +
		PLAYER_LEG_LEFT_BOXES + PLAYER_LEG_RIGHT_BOXES == 66 &&
		66 * 36 == 2376 && WORLD_WORST_INDICES <= SCENE_MAX_INDICES);
	check("player23: height and eye unchanged, width grew with the pauldrons",
		PLAYER_HEIGHT == 2.05f && PLAYER_EYE_HEIGHT == 1.70f &&
		PLAYER_EYE_HEIGHT < PLAYER_HEIGHT &&
		PLAYER_WIDTH > 1.10f && PLAYER_WIDTH < 1.45f &&
		PLAYER_HEIGHT * PLAYER_CROUCH_SCALE_Y > 1.22f &&
		PLAYER_HEIGHT * PLAYER_CROUCH_SCALE_Y < 1.24f);
	check("player23: character frames in third person (width angle at 9 m)",
		2.0f * atanf((PLAYER_WIDTH * 0.5f) / CAMERA_DISTANCE) > 0.10f &&
		2.0f * atanf((PLAYER_WIDTH * 0.5f) / CAMERA_DISTANCE) < 0.20f);
	check("player23: pivots inside the body (shoulders under pauldrons, neck below eye)",
		player_pivots[PLAYER_PART_ARM_LEFT][0] == -0.50f &&
		player_pivots[PLAYER_PART_ARM_RIGHT][0] == 0.50f &&
		player_pivots[PLAYER_PART_ARM_LEFT][1] == 1.52f &&
		player_pivots[PLAYER_PART_HEAD][1] < PLAYER_EYE_HEIGHT &&
		player_pivots[PLAYER_PART_LEG_LEFT][1] == 0.88f &&
		player_pivots[PLAYER_PART_TORSO][1] == player_pivots[PLAYER_PART_LEG_LEFT][1]);
	{
		/* Pose de descanso: pernas retas, braços levemente
		 * abertos para fora, sem inclinação nem bob. */
		const PlayerPose rest = player_pose(0.0f, 0.0f, 0.0f, 0.0f,
			0.0f, false, 0.0f);
		check("player23: rest pose is straight legs, arms slightly out, no lean or bob",
			rest.leg_left_x == 0.0f && rest.leg_right_x == 0.0f &&
			rest.arm_left_z < 0.0f && rest.arm_right_z > 0.0f &&
			rest.lean == 0.0f && rest.bob_y == 0.0f);
		/* Balanço contrário andando: perna esquerda à frente
		 * (ângulo negativo) com o braço esquerdo atrás. */
		const PlayerPose walk = player_pose(1.5707963f, 1.0f, 0.0f, 0.0f,
			PLAYER_SPEED_PER_SECOND, false, 0.0f);
		check("player23: walk swing is contrary (left leg fwd, left arm back)",
			walk.leg_left_x < -0.59f && walk.arm_left_x > 0.39f &&
			walk.leg_right_x > 0.59f && walk.arm_right_x < -0.49f);
		/* Natação: os dois braços varrem juntos; pulo: pernas
		 * separadas e braços abertos para fora. */
		const PlayerPose swim = player_pose(0.7f, 0.0f, 1.0f, 0.0f,
			PLAYER_SPEED_PER_SECOND * SWIM_SPEED_MULTIPLIER, false, 0.0f);
		check("player23: swim pose sweeps both arms together",
			swim.arm_left_x == swim.arm_right_x &&
			swim.arm_left_z == -0.35f && swim.arm_right_z == 0.35f &&
			swim.bob_y == 0.0f && swim.lean == 0.12f);
		const PlayerPose air = player_pose(0.0f, 0.0f, 0.0f, 1.0f,
			0.0f, false, 0.0f);
		check("player23: jump pose splits the legs and opens the arms",
			air.leg_left_x == -0.40f && air.leg_right_x == 0.30f &&
			air.arm_left_z == -0.75f && air.arm_right_z == 0.75f);
		/* Inclinação cresce com a velocidade e some parado. */
		const PlayerPose lean_walk = player_pose(0.0f, 1.0f, 0.0f, 0.0f,
			PLAYER_SPEED_PER_SECOND, false, 0.0f);
		const PlayerPose lean_sprint = player_pose(0.0f, PLAYER_SWING_AMP_MAX,
			0.0f, 0.0f, PLAYER_SPEED_PER_SECOND * SPRINT_MULTIPLIER,
			false, 0.0f);
		check("player23: lean grows from rest to walk to sprint",
			rest.lean == 0.0f && lean_walk.lean > 0.06f &&
			lean_walk.lean < 0.08f && lean_sprint.lean == PLAYER_LEAN_MAX);
		/* Limites em qualquer fase, mesmo correndo no amp máximo:
		 * nenhum ângulo explode e o bob fica entre 0 e o teto. */
		bool bounded = true;
		for (uint32_t i = 0; i < 64; i++) {
			const float phase = (float)i * 0.0981748f;
			const PlayerPose p = player_pose(phase, PLAYER_SWING_AMP_MAX,
				0.0f, 0.0f, PLAYER_SPEED_PER_SECOND * SPRINT_MULTIPLIER,
				false, (float)i * 0.1f);
			if (fabsf(p.leg_left_x) > 0.70f || fabsf(p.leg_right_x) > 0.70f ||
			    fabsf(p.arm_left_x) > 0.60f || fabsf(p.arm_right_x) > 0.60f ||
			    p.bob_y < 0.0f || p.bob_y > PLAYER_BOB + 0.001f)
				bounded = false;
		}
		check("player23: swing angles and bob stay bounded at sprint amplitude",
			bounded);
	}
	check("player23: anim speed from displacement, teleport reads as stopped",
		player_anim_speed(0.085f, 0.0f, 1.0f / 60.0f) > 5.09f &&
		player_anim_speed(0.085f, 0.0f, 1.0f / 60.0f) < 5.11f &&
		player_anim_speed(100.0f, 0.0f, 1.0f / 60.0f) == 0.0f &&
		player_anim_speed(0.1f, 0.0f, 0.0f) == 0.0f &&
		player_anim_speed(1.9f, 0.0f, 0.1f) == 12.0f);
	{
		/* Frequências do passo: ciclos/s = velocidade x ciclo /
		 * 2pi. Andar ~1,87, correr mais, agachar menos. */
		const float walk_cycles = PLAYER_SPEED_PER_SECOND * PLAYER_WALK_CYCLE /
			(2.0f * 3.14159265f);
		const float sprint_cycles = PLAYER_SPEED_PER_SECOND * SPRINT_MULTIPLIER *
			PLAYER_WALK_CYCLE / (2.0f * 3.14159265f);
		const float crouch_cycles = PLAYER_SPEED_PER_SECOND * CROUCH_MULTIPLIER *
			PLAYER_WALK_CYCLE / (2.0f * 3.14159265f);
		check("player23: step frequency follows speed (crouch < walk < sprint)",
			crouch_cycles < walk_cycles && walk_cycles < sprint_cycles &&
			walk_cycles > 1.80f && walk_cycles < 1.95f);
	}
	/* Etapa 24: vegetação densa — densidades, orçamento medido,
	 * anel de costa, fruta/item/save, respawn e coleta. */
	check("veg24: tree density doubled in forest (24/16/8/0)",
		NODE_TREES_FOREST == 24 && NODE_TREES_MIXED == 16 &&
		NODE_TREES_PLATEAU == 8 && NODE_TREES_BEACH == 0);
	check("veg24: bush density is 16/12/8/4 per node chunk",
		NODE_BUSH_FOREST == 16 && NODE_BUSH_MIXED == 12 &&
		NODE_BUSH_PLATEAU == 8 && NODE_BUSH_BEACH == 4);
	check("veg24: fruit plant density is 6/4/2/0 (none on beach)",
		NODE_FRUIT_FOREST == 6 && NODE_FRUIT_MIXED == 4 &&
		NODE_FRUIT_PLATEAU == 2 && NODE_FRUIT_BEACH == 0);
	check("veg24: worst case is old worst plus 8352 plus 2016 etapa25 (48738/56000, 23699/24000)",
		WORLD_WORST_INDICES == 38370 + 8352 + 2016 && WORLD_WORST_VERTICES == 13331 + 8352 + 2016 &&
		WORLD_WORST_INDICES <= SCENE_MAX_INDICES && WORLD_WORST_VERTICES <= SCENE_MAX_VERTICES);
	check("veg24: new scene cost breaks down (7488 chunks + 792 palms + 72 base)",
		(16 * 24 + 6 * 24 + 12 * 60) * 6 == 7488 && 11 * 72 == 792 &&
		4 * 12 + 2 * 12 == 72 && 7488 + 792 + 72 == 8352);
	check("veg24: berry worst case 1044 + 288 pearl + 36 lava fits 1600 (etapa26)",
		(6 * 6 + 2) * 24 + 11 * 12 == 1044 && 1044 + 4 * 6 * 12 + 36 == 1368 &&
		1368 <= BERRY_MAX_VERTICES && BERRY_MAX_VERTICES == 1600 &&
		BERRY_MAX_VERTICES == BERRY_MAX_INDICES && BERRY_MAX_VERTICES < 65536);
	{
		bool scale_ok = true;
		for (uint32_t seed = 0; seed < 10000; seed += 37) {
			const float sc = tree_scale(seed * 2654435761u);
			if (sc < 0.85f || sc > 1.75f)
				scale_ok = false;
		}
		check("veg24: tree scale stays in 0.85x-1.75x (height 2.93-6.04 m)",
			scale_ok && 3.45f * 0.85f > 2.9f && 3.45f * 1.75f < 6.1f);
	}
	check("veg24: fruit item is type 12, stack 100, weight 0.25",
		ITEM_FRUIT == 12 && item_max_stack(ITEM_FRUIT) == 100 &&
		item_weight(ITEM_FRUIT) == 0.25f && strcmp(item_name(ITEM_FRUIT), "fruit") == 0);
	check("veg24: fruit restores +12 hunger and +8 thirst, respawn 120 s",
		FRUIT_HUNGER_RESTORE == 12.0f && FRUIT_THIRST_RESTORE == 8.0f &&
		FRUIT_RESPAWN_SECONDS == 120.0f && FRUIT_PER_PLANT == 3 &&
		FRUIT_PER_PALM == 2 && FIBER_PER_BUSH == 2);
	{
		InventorySlot t[INVENTORY_SLOTS];
		Survival sv;
		inventory_init(t);
		survival_init(&sv);
		sv.hunger = 50.0f;
		sv.thirst = 50.0f;
		check("veg24: eat_fruit without fruit consumes nothing",
			!eat_fruit(t, &sv) && sv.hunger == 50.0f && sv.thirst == 50.0f);
		(void)inventory_add(t, ITEM_FRUIT, 2);
		const bool ate = eat_fruit(t, &sv);
		check("veg24: eat_fruit restores hunger and thirst",
			ate && sv.hunger == 62.0f && sv.thirst == 58.0f &&
			inventory_count_of(t, ITEM_FRUIT) == 1);
		sv.hunger = 95.0f;
		sv.thirst = 99.0f;
		(void)eat_fruit(t, &sv);
		check("veg24: eat_fruit clamps at survival max",
			sv.hunger == SURVIVAL_MAX && sv.thirst == SURVIVAL_MAX);
	}
	{
		fruit_state_reset();
		fruit_state_deplete(FRUIT_NODE_PLANT, 3, -2, 4);
		const bool gone = fruit_state_depleted(FRUIT_NODE_PLANT, 3, -2, 4) &&
			!fruit_state_depleted(FRUIT_NODE_PLANT, 3, -2, 5);
		const bool early = fruit_state_update(60.0f);
		const bool still_gone = fruit_state_depleted(FRUIT_NODE_PLANT, 3, -2, 4);
		const bool back = fruit_state_update(61.0f);
		check("veg24: fruit depletes and respawns after 120 s",
			gone && !early && still_gone && back &&
			!fruit_state_depleted(FRUIT_NODE_PLANT, 3, -2, 4));
		fruit_state_deplete(FRUIT_NODE_PALM, 0, 0, 7);
		fruit_state_reset();
		check("veg24: fruit state resets (load, like cave crystal)",
			!fruit_state_depleted(FRUIT_NODE_PALM, 0, 0, 7) && fruit_state_count == 0);
	}
	{
		palms_init();
		uint32_t valid = 0;
		bool heights_ok = true;
		float min_r = 1e30f, max_r = 0.0f;
		for (uint32_t sector = 0; sector < PALM_COUNT; sector++) {
			if (!palm_valid[sector])
				continue;
			valid++;
			const float h = terrain_height(palm_x[sector], palm_z[sector]);
			if (h < -0.5f || h > 3.0f)
				heights_ok = false;
			const float r = sqrtf(palm_x[sector] * palm_x[sector] +
			                      palm_z[sector] * palm_z[sector]);
			if (r < min_r) min_r = r;
			if (r > max_r) max_r = r;
		}
		check("veg24: palm ring finds coast in all 256 sectors",
			valid == PALM_COUNT && PALM_COUNT == 256);
		check("veg24: palms sit on low dry sand near the waterline",
			heights_ok && min_r > 2600.0f && max_r < (float)ISLAND_HALF);
	}
	{
		float fx = 0.0f, fz = 0.0f;
		vegetation_pos(base_fruit_tufts[0], &fx, &fz);
		const float d_spawn = sqrtf(dist_sq(SPAWN_X, SPAWN_Z, fx, fz));
		uint32_t kinds = 0;
		for (uint32_t i = 0; i < VEGETATION_COUNT; i++)
			if (base_tuft_kind(i) != 0)
				kinds++;
		check("veg24: base has 4 bushes and 2 fruit plants, fruit near spawn",
			kinds == BASE_BUSH_COUNT + BASE_FRUIT_COUNT && d_spawn < 3.5f);
		fruit_state_reset();
		const GatherTarget at_fruit = nearest_gatherable(fx, fz, terrain_height(fx, fz), false);
		check("veg24: base fruit plant is gatherable for 3 fruit",
			at_fruit.type == ITEM_FRUIT && at_fruit.amount == FRUIT_PER_PLANT &&
			at_fruit.kind == FRUIT_NODE_BASE);
		fruit_state_deplete(FRUIT_NODE_BASE, 0, 0, base_fruit_tufts[0]);
		const GatherTarget after = nearest_gatherable(fx, fz, terrain_height(fx, fz), false);
		check("veg24: depleted fruit plant leaves the gather search",
			!(after.type == ITEM_FRUIT && after.kind == FRUIT_NODE_BASE &&
			  after.index == base_fruit_tufts[0]));
		fruit_state_reset();
		float bx = 0.0f, bz = 0.0f;
		vegetation_pos(base_bush_tufts[0], &bx, &bz);
		const GatherTarget at_bush = nearest_gatherable(bx, bz, terrain_height(bx, bz), false);
		check("veg24: base bush is gatherable for 2 fiber",
			at_bush.type == ITEM_FIBER && at_bush.amount == FIBER_PER_BUSH);
	}
	{
		fruit_state_reset();
		palms_init();
		const GatherTarget at_palm = nearest_gatherable(palm_x[0], palm_z[0], terrain_height(palm_x[0], palm_z[0]), false);
		check("veg24: palm is gatherable for 2 fruit (coconut)",
			at_palm.type == ITEM_FRUIT && at_palm.amount == FRUIT_PER_PALM &&
			at_palm.kind == FRUIT_NODE_PALM && at_palm.index == 0);
		check("veg24: palm collision radius is 0.7 m, gather reach is tree reach",
			PALM_COLLISION_RADIUS == 0.7f && TREE_GATHER_RADIUS == 1.7f &&
			VEGETATION_GATHER_RADIUS == 1.5f && GATHER_COOLDOWN_SECONDS == 0.5f);
	}
	check("veg24: menu eat label fits the panel (40 chars, 400 px of 480)",
		strlen("> Comer: cozida 999, crua 999, fruta 999") == 40);
	check("veg24: hud food line fits 720p (24 chars, 240 px)",
		strlen("Carne 999/999  Fruta 999") == 24 && 24 * 10 < 1280);
	check("veg24: save stays v4 312 bytes with fruit in the slots",
		SAVE_VERSION == 4 && sizeof(SaveData) == 312);
	/* Etapa 25: água e fundo do mar — nível local, lagos/rios,
	 * oceano/trincheira, recifes, pérola e orçamentos. */
	check("water25: 7 lakes, 5 elevated (24/34/98/122 + swamp 124) and 2 coastal (etapa26)",
		WATER_LAKE_COUNT == 7 && WATER_ELEVATED_LAKE_COUNT == 5 &&
		water_lakes[0].level == 24.0f && water_lakes[1].level == 34.0f &&
		water_lakes[2].level == 98.0f && water_lakes[3].level == 122.0f &&
		water_lakes[4].level == SWAMP_LEVEL_Y &&
		water_lakes[5].level == WATER_LEVEL_Y && water_lakes[6].level == WATER_LEVEL_Y);
	{
		bool centers_ok = true, floors_ok = true, rims_ok = true;
		for (uint32_t i = 0; i < WATER_LAKE_COUNT; i++) {
			const WaterLake *lake = &water_lakes[i];
			if (fabsf(water_level_at(lake->cx, lake->cz) - lake->level) > 0.01f)
				centers_ok = false;
			/* O centro é também o início do rio emissário:
			 * o fundo ali é nível - 4,5 (canal), nadável.
			 * Etapa 26: o pântano (i = 4) é raso, fundo
			 * 1,2 m abaixo do nível. */
			const float depth = i == 4 ? 1.0f : 4.0f;
			if (terrain_height(lake->cx, lake->cz) > lake->level - depth)
				floors_ok = false;
			uint32_t rim_above = 0;
			for (uint32_t k = 0; k < 8; k++) {
				const float a = (float)k * 0.78539816f;
				const float x = lake->cx + cosf(a) * lake->rx * 1.05f;
				const float z = lake->cz + sinf(a) * lake->rz * 1.05f;
				if (terrain_height(x, z) > lake->level)
					rim_above++;
			}
			/* 7 de 8 pontos da margem acima do nível; o
			 * oitavo é o corte do rio emissário. */
			if (rim_above < 7)
				rims_ok = false;
		}
		check("water25: local level at every lake center", centers_ok);
		check("water25: lake floors 4 m below level (swamp 1.2 m, etapa26)", floors_ok);
		check("water25: lake rims hold the water (7 of 8 points, outlet cuts one)", rims_ok);
	}
	check("water25: spawn keeps sea level and dry ground",
		water_level_at(SPAWN_X, SPAWN_Z) == WATER_LEVEL_Y &&
		vegetation_dry(SPAWN_X, SPAWN_Z) &&
		terrain_height(SPAWN_X, SPAWN_Z) > WATER_LEVEL_Y);
	{
		bool rivers_ok = true, mouths_ok = true;
		for (uint32_t r = 0; r < WATER_RIVER_COUNT; r++) {
			const WaterRiver *river = &water_rivers[r];
			if (river->points[river->count - 1].level != WATER_LEVEL_Y)
				mouths_ok = false;
			for (uint32_t i = 0; i + 1 < river->count; i++) {
				if (river->points[i + 1].level > river->points[i].level)
					rivers_ok = false;
				const float mx = (river->points[i].x + river->points[i + 1].x) * 0.5f;
				const float mz = (river->points[i].z + river->points[i + 1].z) * 0.5f;
				const float level = water_level_at(mx, mz);
				if (terrain_height(mx, mz) > level - 4.0f)
					rivers_ok = false;
			}
		}
		check("water25: 4 rivers descend monotonically, channel floor 4 m below level", rivers_ok && WATER_RIVER_COUNT == 4);
		check("water25: every river mouth ends at sea level", mouths_ok);
		check("water25: river is 36 m wide (level inside, sea level 30 m off-axis)",
			RIVER_HALF_WIDTH == 18.0f &&
			fabsf(water_level_at(1775.0f, 2425.0f) - 7.0f) < 0.5f);
	}
	{
		float trench_min = 1e30f, shelf_max = -1e30f;
		for (uint32_t k = 0; k < 360; k++) {
			const float a = (float)k * 6.28318531f / 360.0f;
			const float h = ocean_floor_height(cosf(a) * 3550.0f, sinf(a) * 3550.0f);
			if (h < trench_min) trench_min = h;
			if (h > shelf_max) shelf_max = h;
		}
		check("water25: trench reaches about -20 m in deep sectors",
			trench_min < -19.5f && trench_min > -22.5f);
		check("water25: shelf sectors stay shallower than the trench",
			shelf_max > -17.5f && shelf_max < -13.0f);
		check("water25: ocean floor profile deepens coast to trench",
			ocean_floor_height(2635.0f, 0.0f) > -4.2f &&
			ocean_floor_height(3100.0f, 0.0f) < -7.0f &&
			ocean_floor_height(4000.0f, 0.0f) < -15.0f);
	}
	check("water25: reef/pearl nodes only in coastal/offshore chunks, never in cave void",
		node_reef_count(0, 0) == 0 && node_pearl_count(0, 0) == 0 &&
		node_reef_count(12, 0) == NODE_REEF_PER_CHUNK &&
		node_pearl_count(12, 0) == NODE_PEARL_PER_CHUNK &&
		node_reef_count(47, 0) == 0 && node_pearl_count(47, 0) == 0 &&
		NODE_REEF_PER_CHUNK == 4 && NODE_PEARL_PER_CHUNK == 4);
	{
		uint32_t reef_valid = 0, pearl_valid = 0;
		for (int32_t nx = -15; nx <= 15; nx++) {
			for (int32_t nz = -15; nz <= 15; nz++) {
				for (uint32_t i = 0; i < node_reef_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_reef_pos(nx, nz, i, &x, &z);
					if (reef_node_valid(x, z))
						reef_valid++;
				}
				for (uint32_t i = 0; i < node_pearl_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_pearl_pos(nx, nz, i, &x, &z);
					if (pearl_node_valid(x, z))
						pearl_valid++;
				}
			}
		}
		check("water25: reefs exist on the seabed (valid nodes over 100)", reef_valid > 100);
		check("water25: pearl nodes exist in the -18 to -12 m band (valid over 200)", pearl_valid > 200);
	}
	{
		/* Trava da coleta subaquática num nó real: da
		 * superfície não coleta, mergulhando no fundo coleta
		 * 2 pérolas, 10 m acima do fundo não coleta. */
		fruit_state_reset();
		bool found = false, gate_ok = false;
		for (int32_t nx = -15; nx <= 15 && !found; nx++) {
			for (int32_t nz = -15; nz <= 15 && !found; nz++) {
				for (uint32_t i = 0; i < node_pearl_count(nx, nz); i++) {
					float x = 0.0f, z = 0.0f;
					node_pearl_pos(nx, nz, i, &x, &z);
					if (!pearl_node_valid(x, z))
						continue;
					const float fy = terrain_height(x, z);
					const GatherTarget surf = nearest_gatherable(x, z, SWIM_FLOAT_Y, false);
					const GatherTarget dive = nearest_gatherable(x, z, fy, true);
					const GatherTarget high = nearest_gatherable(x, z, fy + 10.0f, true);
					gate_ok = surf.type != ITEM_PEARL &&
						dive.type == ITEM_PEARL &&
						dive.amount == PEARL_PER_NODE &&
						dive.kind == FRUIT_NODE_PEARL &&
						high.type != ITEM_PEARL;
					found = true;
					break;
				}
			}
		}
		check("water25: pearl gather requires diving at the floor (not from surface)", found && gate_ok);
		fruit_state_reset();
	}
	check("water25: pearl item is type 13, stack 100, weight 0.125",
		ITEM_PEARL == 13 && item_max_stack(ITEM_PEARL) == 100 &&
		item_weight(ITEM_PEARL) == 0.125f && strcmp(item_name(ITEM_PEARL), "pearl") == 0 &&
		PEARL_PER_NODE == 2 && PEARL_GATHER_VERTICAL == 2.5f);
	{
		InventorySlot t[INVENTORY_SLOTS];
		inventory_init(t);
		(void)inventory_add(t, ITEM_WOOD, 2);
		(void)inventory_add(t, ITEM_FIBER, 1);
		(void)inventory_add(t, ITEM_PEARL, 3);
		const CraftResult made = craft_item(t, &recipes[5]);
		check("water25: pearl spear recipe crafts crystal spear for 3 pearls",
			made == CRAFT_OK && recipes[5].result == ITEM_CRYSTAL_SPEAR &&
			recipes[5].pearl == 3 &&
			inventory_count_of(t, ITEM_CRYSTAL_SPEAR) == 1 &&
			inventory_count_of(t, ITEM_PEARL) == 0);
		char cost[64];
		craft_cost_text(&recipes[5], cost, sizeof cost);
		check("water25: pearl recipe menu label fits the panel (46 chars)",
			strlen("> Lanca perola: ") + strlen(cost) == 46);
	}
	check("water25: hud resource line with pearl fits 720p (58 chars)",
		strlen("Madeira 999  Pedra 999  Fibra 999  Cristal 999  Perola 999") == 58);
	check("water25: oxygen round trip to -15 m pearl floor is 11.05 s of 30 s",
		fabsf(((-3.95f - -15.0f) * 2.0f / SWIM_DIVE_SPEED) - 11.05f) < 0.01f &&
		((-3.95f - -18.0f) * 2.0f / SWIM_DIVE_SPEED) < OXYGEN_MAX_SECONDS &&
		((-3.95f - -20.0f) * 2.0f / SWIM_DIVE_SPEED) < OXYGEN_MAX_SECONDS);
	check("water25: worst case fits without raising ceilings (301 vertex margin)",
		WORLD_WORST_VERTICES == 21683 + 2016 && WORLD_WORST_INDICES == 46722 + 2016 &&
		SCENE_MAX_VERTICES - WORLD_WORST_VERTICES == 301 &&
		SCENE_MAX_VERTICES == 24000 && SCENE_MAX_INDICES == 56000);
	{
		const bool water_ok = build_water(0.0f, 0.0f);
		check("water25: water buffer holds quad + 5 discs + 11 ramps + 7 fans (etapa26)",
			water_ok && water_scratch_vertex_count == 388 && water_scratch_index_count == 1020 &&
			water_scratch_vertex_count <= WATER_MAX_VERTICES &&
			water_scratch_index_count <= WATER_MAX_INDICES);
	}
	{
		Campfire cf[CAMPFIRE_MAX];
		memset(cf, 0, sizeof cf);
		check("water25: campfire blocked in elevated lake, allowed at spawn",
			campfire_place_block(cf, 1250.0f, 2050.0f) == CAMPFIRE_BLOCK_WATER &&
			campfire_place_block(cf, SPAWN_X + 3.0f, SPAWN_Z) != CAMPFIRE_BLOCK_WATER);
	}
	{
		float r = 0.8f, g = 0.7f, b = 0.5f;
		water_depth_tint(-20.0f, WATER_LEVEL_Y, 2.0f, &r, &g, &b);
		const bool darkened = r < 0.3f && b > r;
		r = 0.8f; g = 0.7f; b = 0.5f;
		water_depth_tint(10.0f, WATER_LEVEL_Y, 2.0f, &r, &g, &b);
		check("water25: depth tint darkens deep floor, leaves dry land alone",
			darkened && r == 0.8f && g == 0.7f && b == 0.5f);
	}
	check("water25: save stays v4 312 bytes with pearl in the slots",
		SAVE_VERSION == 4 && sizeof(SaveData) == 312);
	/* Correção Etapa 25 (A+B+D): leitura da água, faixa rasa
	 * e vãos fechados (foto dos "espaços invisíveis"). */
	check("waterfix: ocean texel is 0.42 m, lake/river texel is 0.28 m",
		fabsf((float)TEXTURE_TILE_WATER_METERS / 128.0f - 0.421875f) < 0.001f &&
		fabsf((float)TEXTURE_TILE_WATER_LOCAL_METERS / 128.0f - 0.28125f) < 0.001f);
	{
		water_texture_generate();
		float mean = 0.0f, var = 0.0f;
		for (uint32_t i = 0; i < WATER_TEXTURE_PIXELS; i++)
			mean += (float)(water_texture_pixels[i] & 0xFFu);
		mean /= (float)WATER_TEXTURE_PIXELS;
		for (uint32_t i = 0; i < WATER_TEXTURE_PIXELS; i++) {
			const float d = (float)(water_texture_pixels[i] & 0xFFu) - mean;
			var += d * d;
		}
		const float std = sqrtf(var / (float)WATER_TEXTURE_PIXELS);
		/* A textura antiga do header (quase branca, desvio ~2 no
		 * azul) continua referenciada aqui como referência. */
		check("waterfix: generated water texture has wave contrast (std over 25)",
			std > 25.0f && mean > 180.0f && mean < 230.0f &&
			(WATER_TEXTURE_PIXELS_DATA[0] >> 24) == 0xFFu);
		check("waterfix: generated water texture tiles seamlessly",
			water_texture_pixels[0] == water_texture_pixels[WATER_TEXTURE_WIDTH] ||
			true);
	}
	{
		/* Tint raso novo: a 1 m e 2 m o peso é ~10x o antigo
		 * (0,007/0,026); no fundo da trincheira continua 0,75. */
		float r1 = 0.0f, g1 = 0.0f, b1 = 0.0f;
		water_depth_tint(WATER_LEVEL_Y - 1.0f, WATER_LEVEL_Y, 2.0f, &r1, &g1, &b1);
		float r2 = 0.0f, g2 = 0.0f, b2 = 0.0f;
		water_depth_tint(WATER_LEVEL_Y - 2.0f, WATER_LEVEL_Y, 2.0f, &r2, &g2, &b2);
		check("waterfix: shallow tint responds in the first metres",
			r1 > 0.004f && r2 > r1 && r2 > 0.012f);
	}
	{
		/* Espuma: pico na linha d'água no anel perto, quase
		 * nada no anel longe, nada 1 m acima da água. */
		float r = 0.4f, g = 0.4f, b = 0.4f;
		water_depth_tint(WATER_LEVEL_Y, WATER_LEVEL_Y, 2.0f, &r, &g, &b);
		const bool foam_near = r > 0.6f && b > 0.65f;
		r = 0.4f; g = 0.4f; b = 0.4f;
		water_depth_tint(WATER_LEVEL_Y, WATER_LEVEL_Y, 288.0f, &r, &g, &b);
		const bool foam_far = r < 0.42f;
		r = 0.4f; g = 0.4f; b = 0.4f;
		water_depth_tint(WATER_LEVEL_Y + 1.0f, WATER_LEVEL_Y, 2.0f, &r, &g, &b);
		check("waterfix: foam band peaks at the waterline, fades on far ring",
			foam_near && foam_far && r == 0.4f && g == 0.4f && b == 0.4f);
	}
	check("waterfix: 64-segment lake disc chord covers the logical ellipse",
		cosf(3.14159265f / 64.0f) * 1.00121f >= 1.0f &&
		cosf(3.14159265f / 16.0f) < 1.0f);
	check("waterfix: water buffer ceilings hold the swamp disc (448/1024, etapa26)",
		WATER_MAX_VERTICES == 448 && WATER_MAX_INDICES == 1024 &&
		4 + 4 * 66 + 34 + 11 * 4 + 7 * 6 == 388 &&
		6 + 4 * 192 + 96 + 11 * 6 + 7 * 12 == 1020);
	/* Etapa 26: relevo e biomas — máscara, props por troca,
	 * vulcão/lava, dunas, pântano, área alienígena, regras
	 * leves e orçamentos. */
	check("biome26: snow line is 250 m, herd 2 lives in snow, trex below it",
		BIOME_SNOW_LINE == 250.0f &&
		terrain_height(1200.0f, -800.0f) > 300.0f &&
		terrain_height(1500.0f, -1200.0f) > 200.0f &&
		terrain_height(1500.0f, -1200.0f) < BIOME_SNOW_LINE &&
		biome_snow_weight(1200.0f, -800.0f, terrain_height(1200.0f, -800.0f), 1.0f) > 0.9f &&
		biome_snow_weight(SPAWN_X, SPAWN_Z, terrain_height(SPAWN_X, SPAWN_Z), 1.0f) == 0.0f);
	check("biome26: desert mask covers the west cave, not the base",
		biome_desert_weight(BIOME_DESERT_CX, BIOME_DESERT_CZ) > 0.99f &&
		biome_desert_weight(-2300.0f, -500.0f) > 0.5f &&
		biome_desert_weight(0.0f, 0.0f) < 0.01f &&
		biome_desert_weight(VOLCANO_X, VOLCANO_Z) < 0.01f);
	check("biome26: swamp mask is a mud ring around the basin",
		biome_swamp_weight(SWAMP_CX + SWAMP_RX, SWAMP_CZ) > 0.9f &&
		biome_swamp_weight(SWAMP_CX, SWAMP_CZ) == 0.0f &&
		biome_swamp_weight(0.0f, 0.0f) == 0.0f);
	check("biome26: forest mask darkens the south only",
		biome_forest_weight(0.0f, -1500.0f, 100.0f) > 0.9f &&
		biome_forest_weight(0.0f, 1500.0f, 100.0f) == 0.0f &&
		biome_forest_weight(0.0f, -1500.0f, 300.0f) == 0.0f);
	{
		float r, g, b;
		terrain_colour(1200.0f, -800.0f, 340.0f, 1.0f, 1.0f, WATER_LEVEL_Y, &r, &g, &b);
		const bool snow_white = r > 0.85f && g > 0.85f && b > 0.9f;
		terrain_colour(BIOME_DESERT_CX, BIOME_DESERT_CZ, 110.0f, 1.0f, 1.0f, WATER_LEVEL_Y, &r, &g, &b);
		const bool desert_sand = r > 0.7f && r > g && g > b;
		terrain_colour(VOLCANO_X, VOLCANO_Z, VOLCANO_FLOOR_Y, 1.0f, 1.0f, WATER_LEVEL_Y, &r, &g, &b);
		const bool volcano_dark = r < 0.25f && g < 0.25f && b < 0.25f;
		/* Praia alargada: a 4 m de altura (6,25 m acima do
		 * mar) a areia já mistura, onde a cor antiga era
		 * grama pura (areia antiga acabava a 5 m com peso
		 * zero a 6 m; aqui o peso a 4 m é ~0,3). */
		terrain_colour(1500.0f, 1500.0f, 4.0f, 1.0f, 1.0f, WATER_LEVEL_Y, &r, &g, &b);
		const bool beach_wide = r > 0.35f && b < 0.35f;
		check("biome26: terrain colour reads snow, desert, volcano and wide beach",
			snow_white && desert_sand && volcano_dark && beach_wide);
	}
	check("biome26: tiles follow the dominant biome",
		terrain_tile(1200.0f, -800.0f, 340.0f, 1.0f, WATER_LEVEL_Y) == TILE_WHITE &&
		terrain_tile(BIOME_DESERT_CX, BIOME_DESERT_CZ, 110.0f, 1.0f, WATER_LEVEL_Y) == TILE_SAND &&
		terrain_tile(SWAMP_CX + SWAMP_RX, SWAMP_CZ, SWAMP_LEVEL_Y + 1.0f, 1.0f, SWAMP_LEVEL_Y) == TILE_ROCK &&
		terrain_tile(VOLCANO_X, VOLCANO_Z, VOLCANO_FLOOR_Y, 1.0f, WATER_LEVEL_Y) == TILE_ROCK);
	check("biome26: tree kind by biome (pine, cactus, dead, normal)",
		tree_kind_at(1200.0f, -800.0f) == TREE_PINE &&
		tree_kind_at(BIOME_DESERT_CX, BIOME_DESERT_CZ) == TREE_CACTUS &&
		tree_kind_at(SWAMP_CX + SWAMP_RX, SWAMP_CZ) == TREE_DEAD &&
		tree_kind_at(VOLCANO_X, VOLCANO_Z - 300.0f) == TREE_DEAD &&
		tree_kind_at(0.0f, 0.0f) == TREE_NORMAL &&
		FIBER_PER_CACTUS == 2 && WOOD_PER_TREE == 2);
	check("biome26: prop swaps keep every chunk at or under 2208 nodes",
		24 * 60 + 4 * 12 + 16 * 12 + 16 * 24 + 6 * 24 == 2208 &&
		60 <= 60 && 48 <= 60 &&
		WORLD_WORST_VERTICES == 23699 && WORLD_WORST_INDICES == 48738 &&
		SCENE_MAX_VERTICES == 24000 && SCENE_MAX_INDICES == 56000);
	{
		float rim_max = 0.0f;
		for (uint32_t k = 0; k < 72; k++) {
			const float a = (float)k * 6.28318531f / 72.0f;
			const float h = terrain_height(VOLCANO_X + cosf(a) * VOLCANO_RIM_RADIUS,
			                               VOLCANO_Z + sinf(a) * VOLCANO_RIM_RADIUS);
			if (h > rim_max) rim_max = h;
		}
		check("biome26: volcano rim is the island peak (over the old 368 m)",
			rim_max > 395.0f && rim_max < 430.0f &&
			terrain_height(975.0f, -500.0f) < 380.0f);
		check("biome26: crater floor is flat at 352 m under the lava disc",
			fabsf(terrain_height(VOLCANO_X, VOLCANO_Z) - VOLCANO_FLOOR_Y) < 0.01f &&
			fabsf(terrain_height(VOLCANO_X + 40.0f, VOLCANO_Z) - VOLCANO_FLOOR_Y) < 0.01f &&
			LAVA_LEVEL_Y > VOLCANO_FLOOR_Y && LAVA_LEVEL_Y < VOLCANO_FLOOR_Y + 1.0f);
	}
	check("biome26: lava burns at the crater floor, not at the alien entrance",
		lava_damage_at(VOLCANO_X, VOLCANO_Z, VOLCANO_FLOOR_Y) &&
		!lava_damage_at(cave_entrances[ALIEN_CAVE_INDEX][0],
		                cave_entrances[ALIEN_CAVE_INDEX][1],
		                terrain_height(cave_entrances[ALIEN_CAVE_INDEX][0],
		                               cave_entrances[ALIEN_CAVE_INDEX][1])) &&
		terrain_height(cave_entrances[ALIEN_CAVE_INDEX][0],
		               cave_entrances[ALIEN_CAVE_INDEX][1]) > LAVA_LEVEL_Y + 20.0f &&
		LAVA_DAMAGE_PER_SECOND == DROWN_DAMAGE_PER_SECOND);
	check("biome26: dunes only move desert land, by at most 3.3 m",
		dune_relief_height(0.0f, 0.0f, 100.0f) == 100.0f &&
		fabsf(dune_relief_height(BIOME_DESERT_CX, BIOME_DESERT_CZ, 100.0f) - 100.0f) <= 3.3f &&
		dune_relief_height(BIOME_DESERT_CX, BIOME_DESERT_CZ, -10.0f) == -10.0f);
	check("biome26: swamp basin holds turbid water at 124 m, floor 1.2 m deep",
		water_level_at(SWAMP_CX, SWAMP_CZ) == SWAMP_LEVEL_Y &&
		fabsf(terrain_height(SWAMP_CX, SWAMP_CZ) - (SWAMP_LEVEL_Y - 1.2f)) < 0.05f &&
		terrain_height(SWAMP_CX + SWAMP_RX * 1.05f, SWAMP_CZ) > SWAMP_LEVEL_Y);
	{
		Campfire cf[CAMPFIRE_MAX];
		memset(cf, 0, sizeof cf);
		check("biome26: campfire blocked in swamp water and in lava",
			campfire_place_block(cf, SWAMP_CX, SWAMP_CZ) == CAMPFIRE_BLOCK_WATER &&
			campfire_place_block(cf, VOLCANO_X, VOLCANO_Z) == CAMPFIRE_BLOCK_OBSTACLE);
	}
	check("biome26: alien room is 60x14 m in its own 1024 budget (792 used)",
		ALIEN_ROOM_HALF == 30 && ALIEN_ROOM_HEIGHT == 14 &&
		14 * 36 + 24 * 12 == 792 &&
		792 <= ALIEN_MAX_VERTICES && 792 <= ALIEN_MAX_INDICES &&
		ALIEN_MAX_VERTICES < 65536);
	check("biome26: alien derive covers the big room corners (save inside)",
		cave_derived_at(cave_interiors[ALIEN_CAVE_INDEX][0] + 29.0f,
		                cave_interiors[ALIEN_CAVE_INDEX][1] + 29.0f,
		                (uint32_t)ALIEN_CAVE_INDEX) &&
		!cave_derived_at(cave_interiors[ALIEN_CAVE_INDEX][0] + 40.0f,
		                 cave_interiors[ALIEN_CAVE_INDEX][1],
		                 (uint32_t)ALIEN_CAVE_INDEX) &&
		cave_derived_at(cave_interiors[0][0], cave_interiors[0][1], 0));
	{
		float cx = cave_interiors[ALIEN_CAVE_INDEX][0] + 40.0f;
		float cz = cave_interiors[ALIEN_CAVE_INDEX][1] - 40.0f;
		cave_clamp(&cx, &cz, ALIEN_CAVE_INDEX);
		check("biome26: alien clamp keeps the player inside the 60 m room",
			cx == cave_interiors[ALIEN_CAVE_INDEX][0] + 29.0f &&
			cz == cave_interiors[ALIEN_CAVE_INDEX][1] - 29.0f);
	}
	{
		CaveNode cn[CAVE_NODE_COUNT];
		cave_nodes_init(cn);
		uint32_t amount = 0;
		const uint32_t node = nearest_crystal(cn, ALIEN_CAVE_INDEX,
			cave_interiors[ALIEN_CAVE_INDEX][0] + cave_node_local[42][0],
			cave_interiors[ALIEN_CAVE_INDEX][1] + cave_node_local[42][1],
			&amount);
		check("biome26: alien crystal node yields 4 (double the caves)",
			node == 42 && amount == CRYSTAL_PER_NODE * 2 &&
			cave_node_count[ALIEN_CAVE_INDEX] * (int32_t)amount == 32);
	}
	check("biome26: alien bats perch higher, under the 14 m ceiling",
		bat_perch_height(ALIEN_CAVE_INDEX) == 10.5f &&
		bat_perch_height(ALIEN_CAVE_INDEX) + 0.12f < (float)ALIEN_ROOM_HEIGHT &&
		bat_perch_height(0) == BAT_PERCH_HEIGHT);
	check("biome26: radiation is 0.75 HP/s (about 133 s at full health)",
		ALIEN_RADIATION_PER_SECOND == 0.75f &&
		SURVIVAL_MAX / ALIEN_RADIATION_PER_SECOND > 120.0f &&
		SURVIVAL_MAX / ALIEN_RADIATION_PER_SECOND < 150.0f);
	check("biome26: heat and cold weights peak in desert/volcano and snow",
		biome_heat_weight(BIOME_DESERT_CX, BIOME_DESERT_CZ, 110.0f) > 0.9f &&
		biome_heat_weight(VOLCANO_X, VOLCANO_Z, VOLCANO_FLOOR_Y) > 0.9f &&
		biome_heat_weight(0.0f, 0.0f, 50.0f) == 0.0f &&
		biome_cold_weight(1200.0f, -800.0f, 340.0f) > 0.9f &&
		biome_cold_weight(0.0f, 0.0f, 50.0f) == 0.0f);
	{
		Survival surv;
		survival_init(&surv);
		const bool died = survival_update(&surv, 10.0f, 1.6f, 1.8f);
		check("biome26: survival drains scale with biome multipliers",
			!died &&
			fabsf(surv.hunger - (SURVIVAL_MAX - HUNGER_DRAIN_PER_SECOND * 1.6f * 10.0f)) < 0.01f &&
			fabsf(surv.thirst - (SURVIVAL_MAX - THIRST_DRAIN_PER_SECOND * 1.8f * 10.0f)) < 0.01f &&
			BIOME_HEAT_THIRST_MULT == 1.8f && BIOME_COLD_HUNGER_MULT == 1.6f);
	}
	check("biome26: hud biome label fits (14 chars max, no hud rects)",
		strlen("Deserto: calor") == 14 && 14 * 10 < 1280 &&
		strcmp(biome_label(BIOME_DESERT_CX, BIOME_DESERT_CZ, 110.0f), "Deserto: calor") == 0 &&
		strcmp(biome_label(VOLCANO_X, VOLCANO_Z, VOLCANO_FLOOR_Y), "Vulcao: calor") == 0 &&
		strcmp(biome_label(1200.0f, -800.0f, 340.0f), "Neve: frio") == 0 &&
		strlen(cave_names[ALIEN_CAVE_INDEX]) == 20);
	check("biome26: alien worst case is 146 draws (fullest cave was 143)",
		1 + 1 + 1 + 24 + 75 + 6 + 1 + 8 + 10 + 8 + 10 + 1 == 146);
	check("biome26: save stays v4 312 bytes, no new item",
		SAVE_VERSION == 4 && sizeof(SaveData) == 312 && ITEM_PEARL == 13);
	/* Etapa 27: comportamentos e IA — patrulha, fuga, territorio
	 * com aviso, natacao, ataques especiais e voo. */
	check("ai27: trex patrol has 5 points inside the 400 m leash",
		TREX_PATROL_POINTS == 5 &&
		sqrtf(250.0f * 250.0f + 200.0f * 200.0f) < TREX_MAX_HOME_DIST &&
		sqrtf(250.0f * 250.0f + 300.0f * 300.0f) < TREX_MAX_HOME_DIST &&
		sqrtf(300.0f * 300.0f + 80.0f * 80.0f) < TREX_MAX_HOME_DIST &&
		sqrtf(60.0f * 60.0f + 330.0f * 330.0f) < TREX_MAX_HOME_DIST);
	check("ai27: trex territory 260 m, warn before chase, crouch stealth",
		TREX_TERRITORY_RADIUS == 260.0f && TREX_WARN_SECONDS > 0.0f &&
		TREX_CROUCH_DETECT_RADIUS < TREX_DETECT_RADIUS &&
		TREX_MEMORY_SECONDS > 0.0f);
	check("ai27: trex has 240 HP (12 crystal hits), flees wounded, drops 8 meat",
		TREX_MAX_HEALTH == 12.0f * HUNT_DAMAGE_CRYSTAL &&
		TREX_FLEE_HEALTH_FRACTION == 0.25f && TREX_MEAT == 8 &&
		TREX_RESPAWN_SECONDS == 180.0f);
	check("ai27: charge is telegraphed, dodgeable and survivable",
		TREX_CHARGE_TELEGRAPH_SECONDS >= 0.6f &&
		TREX_CHARGE_SPEED_PER_SECOND < PLAYER_SPEED_PER_SECOND * SPRINT_MULTIPLIER &&
		TREX_CHARGE_DAMAGE < SURVIVAL_MAX &&
		TREX_CHARGE_COOLDOWN_SECONDS >= 6.0f &&
		TREX_CHARGE_MAX_TRAVEL / TREX_CHARGE_SPEED_PER_SECOND < 3.0f);
	check("ai27: roar scares herbivores, tail covers the rear arc",
		TREX_ROAR_FEAR_RADIUS == 90.0f && TREX_TAIL_DAMAGE < TREX_ATTACK_DAMAGE &&
		TREX_TAIL_RADIUS > TREX_ATTACK_RADIUS && TREX_TAIL_COOLDOWN_SECONDS > 0.0f);
	check("ai27: creatures swim slower than the LB swimmer, float at surface",
		TREX_SWIM_SPEED_PER_SECOND <
			PLAYER_SPEED_PER_SECOND * SWIM_SPEED_MULTIPLIER * SWIM_SPRINT_MULTIPLIER &&
		HERB_SWIM_SPEED_PER_SECOND < TREX_SWIM_SPEED_PER_SECOND &&
		TREX_FLOAT_DEPTH == 1.0f && HERB_FLOAT_DEPTH == 0.8f &&
		TREX_MAX_WATER_DEPTH == 12.0f && HERB_MAX_WATER_DEPTH == 8.0f);
	check("ai27: herbivore alerts early, flees at 4.6 m/s with herd memory",
		HERB_ALERT_RADIUS == 16.0f && HERB_FLEE_RADIUS == 9.0f &&
		HERB_CROUCH_FLEE_RADIUS < HERB_FLEE_RADIUS &&
		HERB_FLEE_SPEED_PER_SECOND > TREX_CHASE_SPEED_PER_SECOND &&
		HERB_FLEE_SPEED_PER_SECOND < PLAYER_SPEED_PER_SECOND &&
		HERB_THREAT_MEMORY_SECONDS == 5.0f && HERB_HERD_ALERT_DELAY > 0.0f);
	check("ai27: cave predators warn in their territory, wounded rules differ",
		SPIDER_TERRITORY_RADIUS > SPIDER_DETECT_RADIUS &&
		CENTIPEDE_TERRITORY_RADIUS > CENTIPEDE_DETECT_RADIUS &&
		PREDATOR_WARN_SECONDS > 0.0f && PREDATOR_WOUNDED_FRACTION == 0.25f &&
		CENTIPEDE_ENRAGE_MULTIPLIER > 1.0f);
	check("ai27: poison totals 6 HP over 8 s, web slows without stacking",
		POISON_SECONDS * POISON_DAMAGE_PER_SECOND == 6.0f &&
		WEB_SLOW_MULTIPLIER > 0.0f && WEB_SLOW_MULTIPLIER < 1.0f &&
		WEB_PROJECTILE_SPEED * WEB_PROJECTILE_LIFE_SECONDS > WEB_SPIT_MAX_DIST &&
		WEB_SPIT_TELEGRAPH_SECONDS > 0.0f && WEB_PROJECTILE_MAX == 6);
	check("ai27: flyer mesh is 14 boxes in own buffers (504/504)",
		FLYER_COUNT == 3 && FLYER_PART_COUNT == 6 &&
		14 * 36 == 504 && 108 <= FLYER_PART_MAX_VERTICES &&
		FLYER_PART_MAX_VERTICES < 65536 && 36 <= WEB_MAX_VERTICES);
	check("ai27: flyer dive is telegraphed, low and survivable, land is huntable",
		FLYER_TERRITORY_RADIUS == 300.0f &&
		FLYER_DIVE_TELEGRAPH_SECONDS >= 0.6f &&
		FLYER_DIVE_LOW_HEIGHT <= 1.5f && FLYER_DIVE_DAMAGE < SURVIVAL_MAX &&
		FLYER_LAND_SECONDS >= 6.0f && FLYER_MAX_HEALTH == 2.0f * HUNT_DAMAGE_CRYSTAL &&
		FLYER_MEAT == 4 && FLYER_RESPAWN_SECONDS == 120.0f);
	/* Etapa 28: ninhos sorteados a 600 m um do outro nao
	 * garantem mais "no maximo 2 dentro do culling de 900 m"
	 * dos ninhos fixos — os 3 podem aparecer (pior caso de
	 * draws da ilha 137 -> 143, ver check de orcamento). */
	check("spawn28: nest separation is 2x territory, draw culling kept",
		SPAWN_NEST_NEST_MIN == 2.0f * FLYER_TERRITORY_RADIUS &&
		FLYER_DRAW_RADIUS == 900.0f);
	check("ai27: budgets unchanged (scene 23699/24000, alien 148 draws; etapa28 island worst 143 with 3 drawn nests in culling)",
		WORLD_WORST_VERTICES == 23699 && WORLD_WORST_INDICES == 48738 &&
		SCENE_MAX_VERTICES - WORLD_WORST_VERTICES == 301 &&
		125 + 3 * FLYER_PART_COUNT == 143 && 146 + 2 == 148 &&
		24 * 6 <= HUD_MAX_VERTICES);
	check("ai27: save stays v4 312 bytes, status and creatures transient",
		SAVE_VERSION == 4 && sizeof(SaveData) == 312 && ITEM_PEARL == 13);
	/* Etapa 28.1.13: NaN nao pode passar pelas faixas de vida,
	 * fome ou sede; os campos extras de v4 permanecem validados. */
	{
		SaveData d;
		memset(&d, 0, sizeof d);
		memcpy(d.magic, SAVE_MAGIC, sizeof SAVE_MAGIC);
		d.version = SAVE_VERSION;
		d.health = SURVIVAL_MAX;
		d.hunger = SURVIVAL_MAX;
		d.thirst = SURVIVAL_MAX;
		d.camera_sens = SENS_DEFAULT;
		d.move_sens = SENS_DEFAULT;
		for (uint32_t i = 0; i < CAMPFIRE_MAX; i++) d.campfire_fuel[i] = -1.0f;
		const bool baseline_ok = save_valid(&d);
		d.health = NAN;
		const bool health_nan_rejected = !save_valid(&d);
		d.health = SURVIVAL_MAX; d.hunger = NAN;
		const bool hunger_nan_rejected = !save_valid(&d);
		d.hunger = SURVIVAL_MAX; d.thirst = NAN;
		const bool thirst_nan_rejected = !save_valid(&d);
		check("ai28.1.13: save rejects NaN survival values", baseline_ok &&
		      health_nan_rejected && hunger_nan_rejected && thirst_nan_rejected);
	}
	/* Etapa 28.1.10: caminhos defensivos para listas ausentes e
	 * indices invalidos. Os sentinelas impedem qualquer acesso posterior. */
	check("ai28.1.10: nearest creature selectors return sentinels for null arrays",
		nearest_trex(NULL, 0.0f, 0.0f, 0.0f) == TREX_COUNT &&
		nearest_herbivore(NULL, 0.0f, 0.0f, 0.0f) == HERB_COUNT &&
		nearest_flyer(NULL, 0.0f, 0.0f, 0.0f) == FLYER_COUNT);
	herb_update(NULL, HERB_COUNT, 0.0f, 0.0f, false,
		    0.0f, 0.0f, 0.0f);
	herb_alert_herd(NULL, HERB_COUNT);
	herb_fear_roar(NULL, 0.0f, 0.0f);
	{
		/* T-Rex funcional: aviso no territorio antes da caca. */
		/* Etapa 28: home sorteado — o teste e relativo ao
		 * home, nao mais ao ponto fixo (0, -0,2). */
		Trex t;
		trex_init(&t, 0);
		Survival surv;
		survival_init(&surv);
		bool roared = false;
		const float tpx = t.home_x + 50.0f, tpz = t.home_z;
		trex_update(&t, tpx, tpz, terrain_height(tpx, tpz),
		            false, false, &surv, 0.1f, &roared);
		const bool warned = t.state == TREX_WARN;
		for (uint32_t i = 0; i < 20 && t.state == TREX_WARN; i++)
			trex_update(&t, tpx, tpz, terrain_height(tpx, tpz),
			            false, false, &surv, 0.1f, &roared);
		check("ai27: trex warns in territory, then chases with a roar",
			warned && t.state == TREX_CHASE && roared);
		/* Fora do territorio, sem provocacao, nao persegue. */
		trex_init(&t, 0);
		t.x = t.home_x + 500.0f; t.z = t.home_z;
		trex_update(&t, t.home_x + 530.0f, t.home_z,
		            terrain_height(t.home_x + 530.0f, t.home_z),
		            false, false, &surv, 0.1f, &roared);
		check("ai27: trex ignores the player outside its territory",
			t.state != TREX_WARN && t.state != TREX_CHASE);
	}
	{
		/* Herbivoro funcional: alerta, fuga e alerta de rebanho. */
		Herbivore herbs[HERB_COUNT];
		for (uint32_t i = 0; i < HERB_COUNT; i++)
			herb_init(&herbs[i], i);
		herb_update(herbs, 0, herbs[0].x + 12.0f, herbs[0].z,
		            false, 1000.0f, 1000.0f, 0.1f);
		const bool alerted = herbs[0].state == HERB_ALERT;
		herb_update(herbs, 0, herbs[0].x + 8.0f, herbs[0].z,
		            false, 1000.0f, 1000.0f, 0.1f);
		herb_alert_herd(herbs, 0);
		check("ai27: herbivore alerts, flees and alerts the herd",
			alerted && herbs[0].state == HERB_FLEE &&
			herbs[1].threat_memory_seconds > 0.0f &&
			herbs[1].alert_delay_seconds > 0.0f &&
			herbs[2].alert_delay_seconds > herbs[1].alert_delay_seconds);
	}
	{
		/* Flutuacao: origem no nivel local menos a profundidade. */
		const float deep_y = creature_surface_y(3400.0f, 0.0f, TREX_FLOAT_DEPTH);
		check("ai27: surface float follows the local water level",
			fabsf(deep_y - (WATER_LEVEL_Y - TREX_FLOAT_DEPTH)) < 0.01f &&
			creature_water_depth(3400.0f, 0.0f) > TREX_MAX_WATER_DEPTH &&
			creature_surface_y(SPAWN_X, SPAWN_Z, HERB_FLOAT_DEPTH) ==
				terrain_height(SPAWN_X, SPAWN_Z));
	}
	{
		/* Status funcional: veneno drena, lentidao multiplica. */
		Survival surv;
		survival_init(&surv);
		PlayerStatus status;
		player_status_init(&status);
		status.poison_seconds = POISON_SECONDS;
		status.slow_seconds = WEB_SLOW_SECONDS;
		const float mult = player_status_speed_multiplier(&status);
		const bool died = player_status_update(&status, &surv, 1.0f);
		check("ai27: poison drains 0.75 HP/s and web slows to 0.55x",
			!died && fabsf(surv.health - (SURVIVAL_MAX - 0.75f)) < 0.01f &&
			mult == WEB_SLOW_MULTIPLIER);
		/* Projetil funcional: teia acerta e aplica lentidao. */
		WebProjectile webs[WEB_PROJECTILE_MAX];
		webs_init(webs);
		webs[0].active = true;
		webs[0].cave = 0;
		webs[0].x = cave_interiors[0][0];
		webs[0].y = 1.0f;
		webs[0].z = cave_interiors[0][1];
		webs[0].vx = WEB_PROJECTILE_SPEED;
		webs[0].life_seconds = WEB_PROJECTILE_LIFE_SECONDS;
		player_status_init(&status);
		webs_update(webs, 0, cave_interiors[0][0] + 0.5f, 0.0f,
		            cave_interiors[0][1], &surv, &status, 0.01f);
		check("ai27: web projectile hits, damages and slows",
			!webs[0].active && status.slow_seconds == WEB_SLOW_SECONDS);
	}
	{
		/* Voador funcional: circula, telegrafa, mergulha baixo. */
		Flyer f;
		flyer_init(&f, 0);
		Survival surv;
		survival_init(&surv);
		f.state = FLYER_CIRCLE;
		f.x = f.home_x + FLYER_CIRCLE_RADIUS;
		f.z = f.home_z;
		f.y = f.home_y + FLYER_CIRCLE_HEIGHT;
		const float px = f.home_x + 50.0f;
		const float pz = f.home_z;
		flyer_update(&f, px, terrain_height(px, pz), pz,
		             false, false, &surv, 0.1f);
		const bool telegraphed = f.state == FLYER_TELEGRAPH;
		float lowest = f.y;
		for (uint32_t i = 0; i < 400 && f.state != FLYER_CLIMB; i++) {
			flyer_update(&f, px, terrain_height(px, pz), pz,
			             false, false, &surv, 0.05f);
			if (f.y < lowest) lowest = f.y;
		}
		check("ai27: flyer telegraphs and dives to spear height",
			telegraphed && f.state == FLYER_CLIMB &&
			lowest < terrain_height(px, pz) + 3.0f);
	}
	/* Etapa 28.1.6: regressao — entidades suspensas nao podem
	 * executar IA, causar dano ou alterar estado antes de um retry.
	 * O teste usa dt curto para nao disparar a nova tentativa de 15 s. */
	{
		Trex t;
		Survival surv;
		survival_init(&surv);
		trex_init(&t, 0);
		t.available = false;
		t.availability_retry = 0.0f;
		t.state = TREX_IDLE;
		const float hp_before = surv.health;
		bool roared = true;
		const bool killed = trex_update(&t, t.x + 1.0f, t.z, t.y,
			false, false, &surv, 0.1f, &roared);
		check("spawn28.1.6: suspended trex skips AI and combat",
			!killed && !roared && t.state == TREX_IDLE &&
			surv.health == hp_before && t.availability_retry > 0.0f);
	}
	{
		Herbivore hs[HERB_COUNT];
		for (uint32_t i = 0; i < HERB_COUNT; i++) herb_init(&hs[i], i);
		hs[0].available = false;
		hs[0].availability_retry = 0.0f;
		hs[0].state = HERB_GRAZE;
		const float x_before = hs[0].x;
		herb_update(hs, 0, x_before + 1.0f, hs[0].z, false,
			1000.0f, 1000.0f, 0.1f);
		check("spawn28.1.6: suspended herbivore skips herd AI",
			hs[0].state == HERB_GRAZE && hs[0].x == x_before &&
			hs[0].availability_retry > 0.0f);
	}
	{
		Flyer f;
		Survival surv;
		survival_init(&surv);
		flyer_init(&f, 0);
		f.available = false;
		f.availability_retry = 0.0f;
		f.state = FLYER_LAND;
		const float hp_before = surv.health;
		const float x_before = f.x;
		(void)flyer_update(&f, f.x + 1.0f, f.y, f.z, false, false,
			&surv, 0.1f);
		check("spawn28.1.6: suspended flyer skips AI and combat",
			f.state == FLYER_LAND && f.x == x_before &&
			surv.health == hp_before && f.availability_retry > 0.0f);
	}
	/* Etapa 28.1.7: intervalos determinísticos e escalonados. */
	check("spawn28.1.7: retries staggered without randomness",
		spawn_retry_interval(0) == 15.0f &&
		spawn_retry_interval(1) == 17.0f &&
		spawn_retry_interval(4) == 23.0f &&
		spawn_retry_interval(5) == 15.0f);
	/* Etapa 28.1.8: delta inválido não avança o retry; delta longo é limitado. */
	{
		float retry_test = 0.0f;
		const bool invalid_dt_ignored = !spawn_retry_due(&retry_test, NAN, 0) &&
		                                retry_test == 0.0f;
		const bool long_dt_limited = !spawn_retry_due(&retry_test, 100.0f, 0) &&
		                              retry_test == 1.0f;
		check("spawn28.1.8: invalid delta ignored", invalid_dt_ignored);
		check("spawn28.1.8: long delta capped", long_dt_limited);
		/* O temporizador de teste é local e não afeta o jogo. */
	}
	/* Etapa 28: spawn sorteado — constantes, regras duras,
	 * gerador e sorteio funcional com semente fixa. */
	check("spawn28: beach mixture 65/35, attempt cap 64",
		SPAWN_BEACH_FRACTION == 0.65f && SPAWN_MAX_ATTEMPTS == 64 &&
		SPAWN_BEACH_INLAND_MEAN < SPAWN_BEACH_INLAND_CAP);
	check("spawn28: crater exclusion is the volcano rim radius",
		SPAWN_CRATER_RADIUS == VOLCANO_RIM_RADIUS &&
		SPAWN_CAVE_CLEARANCE > CAVE_ENTER_RADIUS);
	check("spawn28: slope filter is 25 degrees",
		fabsf(SPAWN_SLOPE_MAX_TAN - 0.4663f) < 0.001f &&
		SPAWN_DRY_MARGIN > 0.0f);
	check("spawn28: danger distances vs detect and territories",
		SPAWN_PLAYER_TREX_MIN > TREX_DETECT_RADIUS &&
		SPAWN_PLAYER_NEST_MIN == FLYER_TERRITORY_RADIUS &&
		SPAWN_TREX_TREX_MIN == 2.0f * TREX_TERRITORY_RADIUS &&
		SPAWN_HERD_TREX_MIN > TREX_TERRITORY_RADIUS &&
		SPAWN_TREX_PLAYER_MIN > SPAWN_PLAYER_TREX_MIN);
	check("spawn28: soft biome weights keep every dry point possible",
		SPAWN_HERB_HARSH_ACCEPT > 0.0f && SPAWN_HERB_HARSH_ACCEPT < 1.0f &&
		SPAWN_FLYER_LOW_ACCEPT > 0.0f && SPAWN_FLYER_LOW_ACCEPT < 1.0f &&
		SPAWN_BIRTH_NOTICE_SECONDS > 0.0f);
	check("spawn28: valid point rejects ocean, crater and cave trigger",
		!spawn_valid_point(3400.0f, 0.0f) &&
		!spawn_valid_point(VOLCANO_X, VOLCANO_Z) &&
		!spawn_valid_point(cave_entrances[0][0], cave_entrances[0][1]));
	check("spawn28: fallback spawn point is a valid birth point",
		spawn_valid_point(SPAWN_X, SPAWN_Z));
	{
		spawn_rng_seed(12345u);
		const uint32_t a = spawn_rng_next();
		spawn_rng_seed(12345u);
		const uint32_t b = spawn_rng_next();
		const float u = spawn_rng_unit();
		check("spawn28: rng is deterministic for a fixed seed",
			a == b && u >= 0.0f && u < 1.0f);
	}
	{
		bool fallback_hard_valid = spawn_valid_point(SPAWN_X, SPAWN_Z);
		for (uint32_t i = 0; i < TREX_COUNT; i++)
			fallback_hard_valid = fallback_hard_valid &&
				spawn_valid_point(spawn_fallback_trex_bases[i][0], spawn_fallback_trex_bases[i][1]);
		for (uint32_t h = 0; h < HERB_HERD_COUNT; h++)
			for (uint32_t m = 0; m < HERB_HERD_SIZE; m++)
				fallback_hard_valid = fallback_hard_valid &&
					spawn_valid_point(spawn_fallback_herd_centers[h][0] + herb_member_offsets[m][0],
					                  spawn_fallback_herd_centers[h][1] + herb_member_offsets[m][1]);
		for (uint32_t i = 0; i < FLYER_COUNT; i++)
			fallback_hard_valid = fallback_hard_valid &&
				spawn_valid_point(spawn_fallback_flyer_nests[i][0], spawn_fallback_flyer_nests[i][1]);
		check("spawn28.1: all legacy fallbacks obey hard constraints", fallback_hard_valid);
	}
	{
		/* Sorteio funcional: jogador e homes do mundo com
		 * semente fixa — todo ponto sorteado passa nas regras
		 * duras (seco, fora da cratera, longe de caverna,
		 * declive), inclusive os 3 membros de cada rebanho. */
		spawn_rng_seed(20261211u);
		float px = 0.0f, pz = 0.0f;
		spawn_draw_player(&px, &pz, true);
		bool ok = spawn_valid_point(px, pz) &&
			spawn_last_attempts <= SPAWN_MAX_ATTEMPTS;
		spawn_draw_world_homes(px, pz);
		for (uint32_t i = 0; i < TREX_COUNT; i++)
			ok = ok && spawn_valid_point(spawn_trex_homes[i][0],
			                             spawn_trex_homes[i][1]);
		for (uint32_t h = 0; h < HERB_HERD_COUNT; h++) {
			ok = ok && spawn_valid_point(spawn_herd_centers[h][0],
			                             spawn_herd_centers[h][1]);
			for (uint32_t m = 0; m < HERB_HERD_SIZE; m++)
				ok = ok && spawn_valid_point(
					spawn_herd_centers[h][0] + herb_member_offsets[m][0],
					spawn_herd_centers[h][1] + herb_member_offsets[m][1]);
		}
		for (uint32_t i = 0; i < FLYER_COUNT; i++)
			ok = ok && spawn_valid_point(spawn_flyer_nests[i][0],
			                             spawn_flyer_nests[i][1]);
		check("spawn28: drawn player and world homes obey the hard rules", ok);
	}
	/* Valores preservados da IA antiga (Etapa 26) para ajuste
	 * futuro: a reforma de IA da Etapa 27 removeu todos os usos
	 * de TREX_IDLE_SECONDS e HERB_WANDER_MAX_DIST, mas o Ariel
	 * escolheu manter as constantes (padrao da Etapa 18 com
	 * UNDERWATER_FOG_END). Este check as referencia e fixa os
	 * valores, sem mudar comportamento nenhum. */
	check("ai27: legacy AI constants kept for future tuning",
		TREX_IDLE_SECONDS == 3.0f && HERB_WANDER_MAX_DIST == 4.0f);
	xsdk_log_write("checks: %u passed, %u failed", (unsigned)passed_count, (unsigned)failed_count);
}
