#version 330 core

struct Material {
	sampler2D diffuse;
	sampler2D specular;
	sampler2D emission;
	float shininess;
};
struct Light {
	vec3 position;
	vec3 direction;

	float cut_off;
	float outer_cut_off;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;

	float constant;
	float linear;
	float quadratic;
};

in vec3 normal;
in vec3 frag_pos;
in vec2 tex_coords;

uniform vec3 view_pos;
uniform Material material;
uniform Light light;

out vec4 frag_color;


void main()
{

	vec3 ambient = light.ambient * vec3(texture(material.diffuse, tex_coords));

	vec3 norm = normalize(normal);
	vec3 light_dir = normalize(light.position - frag_pos);
	float diff = max(dot(norm, light_dir), 0.0);
	vec3 diffuse = light.diffuse * diff * vec3(texture(material.diffuse, tex_coords));

	vec3 view_dir = normalize(view_pos - frag_pos);
	vec3 reflect_dir = reflect(-light_dir, norm);
	float spec = pow(max(dot(view_dir, reflect_dir), 0.0), material.shininess);
	vec3 specular = light.specular * spec * vec3(texture(material.specular, tex_coords));
	
	vec3 emission = texture(material.emission, tex_coords).rgb;

	float distance = length(light.position - frag_pos);
	float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
	float theta = dot(light_dir, normalize(-light.direction));
	float epsilon = light.cut_off - light.outer_cut_off;
	float intensity = clamp((theta - light.outer_cut_off) / epsilon, 0.0, 1.0);
	diffuse *= intensity;
	specular *= intensity;

	vec3 result = ambient + diffuse + specular + emission;
	frag_color = vec4(result, 1.0);
}