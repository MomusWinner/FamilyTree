#include "editor/surface.h"
#include "camera_controller.h"
#include "raylib.h"
#include <cmath>

Surface::Surface() {
	m_board = BoundingBox{Vector3{-MAXFLOAT, -1, -MAXFLOAT}, Vector3{MAXFLOAT, 0, MAXFLOAT}};
}

Vector3 Surface::getScreenToSurfacePosition(const CameraController *camera) {
	Ray ray = camera->getScreenToWorldRay();
	RayCollision collison = GetRayCollisionBox(ray, m_board);
	return collison.point;
}
