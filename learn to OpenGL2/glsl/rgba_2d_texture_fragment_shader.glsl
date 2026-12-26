#version 330 core

in vec2 tex_coords;

uniform sampler2D texture1;

out vec4 frag_color;

void main() {

	frag_color = texture(texture1, tex_coords);
}