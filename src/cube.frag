#version 450
layout(location = 0) in vec2 v_uv;
layout(location = 1) in vec3 v_color;
layout(location = 2) in float v_light;
layout(location = 0) out vec4 o_color;
layout(set = 0, binding = 0) uniform sampler2D u_texture;
void main() {
    // u < -1000: ceu (sem textura e sem luz; o v do UV e o tempo do ceu).
    // u >= 0: cena com textura. u = -1: HUD, cor solida.
    vec4 tex = texture(u_texture, v_uv);
    vec3 color = v_color * v_light;
    if (v_uv.x >= 0.0) color = color * tex.rgb;
    if (v_uv.x < -1000.0) color = v_color;
    o_color = vec4(color, 1.0);
}
