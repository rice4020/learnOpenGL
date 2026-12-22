#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <assimp/Importer.hpp>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "shader.h"
#include "camera.h"


void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffst, double yoffset);
void processInput(GLFWwindow* window);
unsigned int load_texture(const char* path);

float deltaTime = 0.0f;

float lastX = 400.0f;
float lastY = 300.0f;
bool firstMouse = true;

Camera camera({0.0f, 1.5f, 3.0f});

int main() {

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL2", NULL, NULL);

	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetScrollCallback(window, scroll_callback);


	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	glEnable(GL_DEPTH_TEST);
	
	unsigned int diffuse_map = load_texture("texture/diffuse_map.png");
	unsigned int specular_map = load_texture("texture/specular_map.png");
	unsigned int emission_map = load_texture("texture/emission_map.jpg");
	

	float vertices[] = {
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
		 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,

		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   1.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,   0.0f, 0.0f,

		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
		-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,

		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
		-0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f
	};

	unsigned int VBO;
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	unsigned int VAO;
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	unsigned int light_vao;
	glGenVertexArrays(1, &light_vao);
	glBindVertexArray(light_vao);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	Shader object_shader("glsl/vertexShader.glsl", "glsl/fragmentShader.glsl");
	glm::vec3 object_pos[] = {
		glm::vec3( 0.0f,  0.0f,  0.0f),
		glm::vec3( 2.0f,  5.0f, -15.0f),
		glm::vec3(-1.5f, -2.2f, -2.5f),
		glm::vec3(-3.8f, -2.0f, -12.3f),
		glm::vec3( 2.4f, -0.4f, -3.5f),
		glm::vec3(-1.7f,  3.0f, -7.5f),
		glm::vec3( 1.3f, -2.0f, -2.5f),
		glm::vec3( 1.5f,  2.0f, -2.5f),
		glm::vec3( 1.5f,  0.2f, -1.5f),
		glm::vec3(-1.3f,  1.0f, -1.5f)
	};
	glm::vec3 point_light_position[] = {
		glm::vec3( 0.7f,  0.2f,  2.0f),
		glm::vec3( 2.3f, -3.3f, -4.0f),
		glm::vec3(-4.0f,  2.0f, -12.0f),
		glm::vec3( 0.0f,  0.0f, -3.0f)
	};
	glm::vec3 light_color(1.0f);
	object_shader.use();
	object_shader.setInt("material.diffuse", 0);
	object_shader.setInt("material.specular", 1);
	object_shader.setInt("material.emission", 2);

	Shader light_shader("glsl/vertexShader.glsl", "glsl/light_fragment_shader.glsl");
	light_shader.use();

	float last_frame = 0.0f;
	float current_frame = 0.0f;
	while (!glfwWindowShouldClose(window)) {
		current_frame = static_cast<float>(glfwGetTime());
		deltaTime = current_frame - last_frame;
		last_frame = current_frame;

		processInput(window);
		glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glm::mat4 view;
		view = camera.get_view_mat4();
		glm::mat4 projection = glm::mat4(1.0f);
		projection = glm::perspective(glm::radians(camera.fov), 800.0f / 600.0f, 0.1f, 100.0f);

		light_shader.use();
		light_shader.setMat4("view", view);
		light_shader.setMat4("projection", projection);
		light_shader.set_vec3("light_color", light_color);

		for (int i = 0; i < 4; i++) {
			glm::mat4 light_model = glm::mat4(1.0f);
			light_model = glm::translate(light_model, point_light_position[i]);
			light_model = glm::scale(light_model, glm::vec3(0.2f));
			light_shader.setMat4("model", light_model);

			glBindVertexArray(light_vao);
			glDrawArrays(GL_TRIANGLES, 0, 36);
		}

		object_shader.use();
		object_shader.setMat4("view", view);
		object_shader.setMat4("projection", projection);

		object_shader.set_vec3("view_pos", camera.position);
		object_shader.setFloat("material.shininess", 32.0f);

		object_shader.set_vec3("direction_light.direction", { -0.2f, -1.0f, -0.3f });
		object_shader.set_vec3("direction_light.ambient", { 0.05f, 0.05f, 0.05f });
		object_shader.set_vec3("direction_light.diffuse", { 0.4f, 0.4f, 0.4f });
		object_shader.set_vec3("direction_light.specular", { 0.5f, 0.5f, 0.5f });

		object_shader.set_vec3("point_lights[0].position", point_light_position[0]);
		object_shader.set_vec3("point_lights[0].ambient", { 0.05f, 0.05f, 0.05f });
		object_shader.set_vec3("point_lights[0].diffuse", { 0.8f, 0.8f, 0.8f });
		object_shader.set_vec3("point_lights[0].specular", { 1.0f, 1.0f, 1.0f });
		object_shader.setFloat("point_lights[0].constant", 1.0f);
		object_shader.setFloat("point_lights[0].linear", 0.09f);
		object_shader.setFloat("point_lights[0].quadratic", 0.032f);

		object_shader.set_vec3("point_lights[1].position", point_light_position[1]);
		object_shader.set_vec3("point_lights[1].ambient", { 0.05f, 0.05f, 0.05f });
		object_shader.set_vec3("point_lights[1].diffuse", { 0.8f, 0.8f, 0.8f });
		object_shader.set_vec3("point_lights[1].specular", { 1.0f, 1.0f, 1.0f });
		object_shader.setFloat("point_lights[1].constant", 1.0f);
		object_shader.setFloat("point_lights[1].linear", 0.09f);
		object_shader.setFloat("point_lights[1].quadratic", 0.032f);

		object_shader.set_vec3("point_lights[2].position", point_light_position[2]);
		object_shader.set_vec3("point_lights[2].ambient", { 0.05f, 0.05f, 0.05f });
		object_shader.set_vec3("point_lights[2].diffuse", { 0.8f, 0.8f, 0.8f });
		object_shader.set_vec3("point_lights[2].specular", { 1.0f, 1.0f, 1.0f });
		object_shader.setFloat("point_lights[2].constant", 1.0f);
		object_shader.setFloat("point_lights[2].linear", 0.09f);
		object_shader.setFloat("point_lights[2].quadratic", 0.032f);

		object_shader.set_vec3("point_lights[3].position", point_light_position[3]);
		object_shader.set_vec3("point_lights[3].ambient", { 0.05f, 0.05f, 0.05f });
		object_shader.set_vec3("point_lights[3].diffuse", { 0.8f, 0.8f, 0.8f });
		object_shader.set_vec3("point_lights[3].specular", { 1.0f, 1.0f, 1.0f });
		object_shader.setFloat("point_lights[3].constant", 1.0f);
		object_shader.setFloat("point_lights[3].linear", 0.09f);
		object_shader.setFloat("point_lights[3].quadratic", 0.032f);

		object_shader.set_vec3("spot_light.position", camera.position);
		object_shader.set_vec3("spot_light.direction", camera.front);
		object_shader.set_vec3("spot_light.ambient", { 0.0f, 0.0f, 0.0f });
		object_shader.set_vec3("spot_light.diffuse", { 1.0f, 1.0f, 1.0f });
		object_shader.set_vec3("spot_light.specular", { 1.0f, 1.0f, 1.0f });
		object_shader.setFloat("spot_light.constant", 1.0f);
		object_shader.setFloat("spot_light.linear", 0.09f);
		object_shader.setFloat("spot_light.quadratic", 0.032f);
		object_shader.setFloat("spot_light.cut_off", glm::cos(glm::radians(12.5f)));
		object_shader.setFloat("spot_light.outer_cut_off", glm::cos(glm::radians(15.0f)));

		for (unsigned int i = 0; i < 10; i++) {
			glm::mat4 object_model = glm::mat4(1.0f);
			object_model = glm::translate(object_model, object_pos[i]);
			object_model = glm::scale(object_model, glm::vec3(1.0f));
			float angle = 20.0f * i;
			object_model = glm::rotate(object_model, glm::radians(angle), {1.0f, 0.3f, 0.5f});
			object_shader.setMat4("model", object_model);


			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, diffuse_map);
			glActiveTexture(GL_TEXTURE1);
			glBindTexture(GL_TEXTURE_2D, specular_map);
			glBindVertexArray(VAO);
			glDrawArrays(GL_TRIANGLES, 0, 36);
		}

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);

	glfwTerminate();
	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double in_xpos, double in_ypos) {
	float xpos = static_cast<float>(in_xpos);
	float ypos = static_cast<float>(in_ypos);

	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;
	lastX = xpos;
	lastY = ypos;

	camera.camera_rotate(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
	camera.camera_fov(static_cast<float>(yoffset));
}

void processInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera.camera_move(Camera::Front, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera.camera_move(Camera::Back, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera.camera_move(Camera::Left, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera.camera_move(Camera::Right, deltaTime);
}

unsigned int load_texture(const char* path) {
	unsigned int texture_id;
	glGenTextures(1, &texture_id);


	int width, height, nrChannels;
	stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);

	if (data) {
		GLenum format = GL_RGB;
		if (nrChannels == 1)
			format = GL_RED;
		else if (nrChannels == 3)
			format = GL_RGB;
		else if (nrChannels == 4)
			format = GL_RGBA;

		glBindTexture(GL_TEXTURE_2D, texture_id);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cout << "Failed to load texture" << std::endl;
	}

	stbi_image_free(data);
	return texture_id;
}