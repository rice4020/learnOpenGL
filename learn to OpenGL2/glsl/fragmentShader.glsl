#version 330 core

struct Material {
	sampler2D diffuse;
	sampler2D specular;
	sampler2D emission;
	float shininess;
};
struct DirectionLight {
	vec3 direction;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};
struct PointLight {
	vec3 position;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;

	float constant;
	float linear;
	float quadratic;
};
struct Spotlight {
	vec3 position;
	vec3 direction;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;

	float constant;
	float linear;
	float quadratic;

	float cut_off;
	float outer_cut_off;
};

#define NR_POINT_LIGHTS 4


vec3 calculation_direction_light(DirectionLight light, vec3 normal, vec3 view_dir);
vec3 calculation_point_light(PointLight light, vec3 normal, vec3 frag_pos, vec3 view_dir);
vec3 calculation_spot_light(Spotlight light, vec3 normal, vec3 frag_pos, vec3 view_dir);

in vec3 normal;
in vec3 frag_pos;
in vec2 tex_coords;

uniform vec3 view_pos;
uniform Material material;
uniform DirectionLight direction_light;
uniform PointLight point_lights[NR_POINT_LIGHTS];
uniform Spotlight spot_light;

out vec4 frag_color;


void main()
{

	vec3 norm = normalize(normal);
	vec3 view_dir = normalize(view_pos - frag_pos);

	vec3 result = calculation_direction_light(direction_light, norm, view_dir);

	for (int i = 0; i < NR_POINT_LIGHTS; i++) {
		result += calculation_point_light(point_lights[i], norm, frag_pos, view_dir);
	}
	result += calculation_spot_light(spot_light, norm, frag_pos, view_dir);
	frag_color = vec4(result, 1.0);

}

vec3 calculation_direction_light(DirectionLight light, vec3 normal, vec3 view_dir) {
	vec3 light_dir = normalize(-light.direction);

	float diff = max(dot(normal, light_dir), 0.0);

	vec3 reflect_dir = reflect(-light_dir, normal);
	float spec = pow(max(dot(view_dir, reflect_dir), 0.0), material.shininess);

	vec3 ambient = light.ambient * vec3(texture(material.diffuse, tex_coords));
	vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse, tex_coords));
	vec3 specular = light.specular * spec * vec3(texture(material.specular, tex_coords));
	return (ambient + diffuse + specular);
}
vec3 calculation_point_light(PointLight light, vec3 normal, vec3 frag_pos, vec3 view_dir) {
	vec3 light_dir = normalize(light.position - frag_pos);

	float diff = max(dot(normal, light_dir), 0.0);

	vec3 reflect_dir = reflect(-light_dir, normal);
	float spec = pow(max(dot(view_dir, reflect_dir), 0.0), material.shininess);

	float distance = length(light.position - frag_pos);
	float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));

	vec3 ambient = light.ambient * vec3(texture(material.diffuse, tex_coords));
	vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse, tex_coords));
	vec3 specular = light.specular * spec * vec3(texture(material.specular, tex_coords));
	ambient *= attenuation;
	diffuse *= attenuation;
	specular *= attenuation;
	return (ambient + diffuse + specular);

}
vec3 calculation_spot_light(Spotlight light, vec3 normal, vec3 frag_pos, vec3 view_dir) {
	vec3 light_dir = normalize(light.position - frag_pos);

	float diff = max(dot(normal, light_dir), 0.0);

	vec3 reflect_dir = reflect(-light_dir, normal);
	float spec = pow(max(dot(view_dir, reflect_dir), 0.0), material.shininess);

	float distance = length(light.position - frag_pos);
	float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
	
	float theta = dot(light_dir, normalize(-light.direction));
	float epsilon = light.cut_off - light.outer_cut_off;
	float intensity = clamp((theta - light.outer_cut_off) / epsilon, 0.0, 1.0);

	vec3 ambient = light.ambient * vec3(texture(material.diffuse, tex_coords));
	vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse, tex_coords));
	vec3 specular = light.specular * spec * vec3(texture(material.specular, tex_coords));
	ambient *= attenuation * intensity;
	diffuse *= attenuation * intensity;
	specular *= attenuation * intensity;
	return (ambient + diffuse + specular);
}