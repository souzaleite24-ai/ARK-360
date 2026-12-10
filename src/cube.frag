#version 450
// ARK-360 — Etapa 5: a cor do vértice é multiplicada pela luz calculada no vertex shader
// (ambiente 0.35 + difusa 0.65 * max(dot(normal, luz), 0)). O ramo de textura morto
// continua como antes: a amostra só é usada fora da faixa normal de UV da ilha.
// Mantem o descritor de textura esperado pelo codigo C, mas usa as cores
// dos vertices. A amostra so e usada fora da faixa normal de UV da ilha.
layout(location = 0) in vec2 v_uv;
layout(location = 1) in vec3 v_color;
layout(location = 2) in float v_light;
layout(location = 0) out vec4 o_color;
layout(set = 0, binding = 0) uniform sampler2D u_texture;

void main()
{
    o_color = vec4(v_color * v_light, 1.0);
    if (v_uv.x < -1000.0)
        o_color = texture(u_texture, v_uv);
}
