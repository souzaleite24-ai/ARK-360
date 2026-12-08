#version 450
// Renderiza as cores reais do terreno e dos objetos; a textura quadriculada
// era apenas um recurso de diagnóstico do protótipo e ocultava a cena no console.
layout(location = 0) in vec2 v_uv;
layout(location = 1) in vec3 v_color;
layout(location = 0) out vec4 o_color;

void main()
{
    o_color = vec4(v_color, 1.0);
}
