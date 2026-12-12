#version 450
layout(location = 0) in vec3 a_position;
layout(location = 1) in vec3 a_color;
layout(location = 2) in vec2 a_uv;
layout(location = 3) in vec3 a_normal;
layout(location = 0) out vec2 v_uv;
layout(location = 1) out vec3 v_color;
layout(location = 2) out float v_light;
layout(push_constant) uniform Push { mat4 mvp; } pc;
const vec3 light_dir = normalize(vec3(0.5, 0.8, 0.35));
void main() {
    gl_Position = pc.mvp * vec4(a_position, 1.0);
    v_uv = a_uv;
    v_color = a_color;
    v_light = 0.35 + 0.65 * max(dot(a_normal, light_dir), 0.0);
}
