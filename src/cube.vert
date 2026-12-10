#version 450
// ARK-360 — Etapa 5: luz direcional simples no vertex shader.
// A corner of a face: where it sits on the cube, its face's colour, where it sits in the texture,
// and its face's normal. A normal chega como TEXCOORD índice 1 (location 3): o xsc mapeia
// locations por uso — 0=POSITION, 1=COLOR, 2=TEXCOORD, 3+=TEXCOORD(idx++) — e não tem
// location para NORMAL (docs/xsc.md, "Interface conventions"). O nome a_normal é só um nome;
// o que importa é a location 3 e o elemento TEXCOORD índice 1 no layout do C, com o mesmo offset.
// A luz é fixa em espaço de modelo (mesma direção que LIGHT_DIR_* no C): certa para o mundo
// estático; gira junto com o jogador e o T-Rex quando eles viram (ver mudanças §1).
// As normais chegam normalizadas do C, então o shader não normaliza de novo (um vetor zero
// daria NaN no normalize; sem normal, o dot dá 0 e fica só a luz ambiente).
layout(location = 0) in vec3 a_position;
layout(location = 1) in vec3 a_color;
layout(location = 2) in vec2 a_uv;
layout(location = 3) in vec3 a_normal;
layout(location = 0) out vec2 v_uv;
layout(location = 1) out vec3 v_color;
layout(location = 2) out float v_light;
// The matrix that turns the cube and puts it in perspective, which the title sets every frame.
layout(push_constant) uniform Push { mat4 mvp; } pc;

// Sol vindo de cima e de um lado: (0.5, 0.8, 0.35) normalizada.
// Ambiente 0.35: nada fica preto. Difusa 0.65: o lado virado para o sol fica bem mais claro.
const vec3 light_dir = normalize(vec3(0.5, 0.8, 0.35));

void main()
{
	gl_Position = pc.mvp * vec4(a_position, 1.0);
	v_uv = a_uv;
	v_color = a_color;
	v_light = 0.35 + 0.65 * max(dot(a_normal, light_dir), 0.0);
}
