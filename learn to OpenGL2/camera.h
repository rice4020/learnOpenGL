#pragma once

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

class Camera {
public:
	glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::vec3 front = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::vec3 right = glm::vec3(1.0f, 0.0f, 0.0f);

	float yaw = -90.0f;
	float pitch = 0.0f;

	float move_speed = 2.5f;
	float rotation_speed = 0.1f;
	float fov = 45.0f;

	enum CameraMoveState {
		Front,
		Back,
		Left,
		Right
	};

	Camera(glm::vec3 input_location = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 input_front = glm::vec3(0.0f, 0.0f, -1.0f))
		:position(input_location),
		front(input_front) {}

	Camera(float x, float y, float z, float yaw, float pitch)
		:position(x,y,z),
		yaw(yaw),
		pitch(pitch),
		move_speed(2.5f),
		rotation_speed(0.1f),
		fov(45.0f)	{}

	glm::mat4 get_view_mat4() {
		return glm::lookAt(position, position + front, up);
	}

	void camera_move(CameraMoveState status, float delta_time) {
		float move_distance = move_speed * delta_time;
		if (status == Front)
			position += move_distance * front;
		if (status == Back)
			position -= move_distance * front;
		if (status == Left)
			position -= move_distance * right;
		if (status == Right)
			position += move_distance * right;
	}

	void camera_rotate(float x_axis, float y_axis) {
		yaw += x_axis * rotation_speed;
		pitch += y_axis * rotation_speed;

		if (pitch > 89.0f)
			pitch = 89.0f;
		if (pitch < -89.0f)
			pitch = -89.0f;

		camera_update();
	}

	void camera_fov(float y_offset) {
		fov -= y_offset;
		if (fov < 1.0f) 
			this->fov = 1.0f;
		if (fov > 45.0f)
			this->fov = 45.0f;
	}

private:
	void camera_update() {
		glm::vec3 new_front;
		new_front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
		new_front.y = sin(glm::radians(pitch));
		new_front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
		front = glm::normalize(new_front);
		right = glm::normalize(glm::cross(front, { 0.0f, 1.0f, 0.0f}));
		up = glm::normalize(glm::cross(right, front));
	}

};