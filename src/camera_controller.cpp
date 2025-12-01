#include "camera_controller.h"
#include "raylib.h"
#include "raymath.h"
#include "rcamera.h"

CameraController::CameraController(float speed) {
	m_speed = speed;
	m_camera = Camera {
		.position = Vector3 { 0.0f, 15.0f, 10.0f },
		.target = Vector3 { 0.0f, 0.0f, 0.0f },
		.up = Vector3 { 0.0f, 1.0f, 0.0f },
		.fovy = 45.0f,
		.projection = CAMERA_PERSPECTIVE,
	};
	m_perspectiveCameraForward = Vector3Normalize(m_camera.target - m_camera.position);
	m_orthographicZoom = 45;
	m_perspectiveZoom = 45;
}

CameraController::~CameraController() {
}

void CameraController::update(float dt) {
	float speedMultiply = 1;
	Vector3 dir = {0, 0, 0};

	if (IsKeyDown(KEY_LEFT_SHIFT)) {
		speedMultiply = 3;
	}

	if (IsKeyDown(KEY_W)) {
		dir += GetCameraForward(&m_camera);
	}
	if (IsKeyDown(KEY_S)) {
		dir += GetCameraForward(&m_camera) * -1;
	}
	if (IsKeyDown(KEY_A)) {
		dir += GetCameraRight(&m_camera) * -1;
	}
	if (IsKeyDown(KEY_D)) {
		dir += GetCameraRight(&m_camera) * 1;
	}
	dir.y = 0;
	dir = Vector3Normalize(dir);

	Vector3 translation = dir * speedMultiply * m_speed * dt; 
	m_camera.target = Vector3Add(m_camera.target, translation);

	if (IsKeyPressed(KEY_ONE)) {
		m_camera.projection = CAMERA_PERSPECTIVE;
		m_camera.fovy = 45;
	} else if (IsKeyPressed(KEY_TWO)) {
		m_camera.projection = CAMERA_ORTHOGRAPHIC;
	}

	if (m_camera.projection == CAMERA_PERSPECTIVE){
		m_perspectiveZoom -= GetMouseWheelMove(); 
		m_camera.position = m_camera.target - m_perspectiveCameraForward * m_perspectiveZoom;
	}
	else {
		m_camera.position = m_camera.target + Vector3{0, 1, 0.00001};
		m_orthographicZoom -= GetMouseWheelMove() * 2;
		m_camera.fovy = m_orthographicZoom;
	}
}

void CameraController::draw() {
}

Ray CameraController::getScreenToWorldRay() const {
	Vector2 pos = GetMousePosition();
	Ray ray = GetScreenToWorldRay(pos, m_camera);

	return ray;
}

Ray CameraController::getForwardRay() {
	Ray ray = Ray {
		m_camera.position,
		GetCameraForward(&m_camera)
	};

	return ray;
}

Camera CameraController::getCamera() {
	return m_camera;
}
