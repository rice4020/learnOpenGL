#version 330 core


struct Material {
	sampler2D diffuse1;
	sampler2D specular1;
	sampler2D emission;
	float shininess;
};
struct DirectionLight {
	vec3 direction;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

vec3 calculation_direction_light(DirectionLight light, vec3 normal, vec3 view_dir);

in vec3 normal;
in vec3 frag_pos;
in vec2 tex_coords;

uniform vec3 view_pos;
uniform DirectionLight direction_light;
uniform Material material;

out vec4 frag_color;

void main()
{
	vec3 norm = normalize(normal);
	vec3 view_dir = normalize(view_pos - frag_pos);

	vec3 result = calculation_direction_light(direction_light, norm, view_dir);

	frag_color = vec4(result, 1.0);
}

vec3 calculation_direction_light(DirectionLight light, vec3 normal, vec3 view_dir) {
	vec3 light_dir = normalize(-light.direction);

	float diff = max(dot(normal, light_dir), 0.0);

	vec3 reflect_dir = reflect(-light_dir, normal);
	float spec = pow(max(dot(view_dir, reflect_dir), 0.0), material.shininess);

	vec3 ambient = light.ambient * vec3(texture(material.diffuse1, tex_coords));
	vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse1, tex_coords));
	vec3 specular = light.specular * spec * vec3(texture(material.specular1, tex_coords));
	return (ambient + diffuse + specular);
}