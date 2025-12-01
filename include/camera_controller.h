#pragma once

#include "raylib.h"

class CameraController {
public:
	Vector3 velocity;

	CameraController(float speed);
	~CameraController();

	void update(float dt);
	void draw();
	Ray getScreenToWorldRay() const;
	Ray getForwardRay();
	Camera getCamera();
	// void clear();

	// BoundingBox getCollision();

private:
	Camera m_camera;
	float m_speed;
	float m_perspectiveZoom;
	float m_orthographicZoom;
	Vector3 m_perspectiveCameraForward;
};
