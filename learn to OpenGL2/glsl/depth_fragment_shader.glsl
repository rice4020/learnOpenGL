#version 330 core

float near = 0.1;
float far = 100.0;

float linearize_depth(float depth) {
	float z = depth * 2.0 - 1.0;
	return (2.0 * near * far) / (far + near - z * (far - near));
}

in vec2 tex_coords;

uniform sampler2D texture1;

out vec4 frag_color;


void main() {
	float depth = linearize_depth(gl_FragCoord.z) / far;
	//frag_color = texture(texture1, tex_coords);
	frag_color = vec4(vec3(depth), 1.0);
}

