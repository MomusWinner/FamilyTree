#pragma once

#include "camera_controller.h"
#include "raylib.h"
class Surface {
public:
	Surface();
	Vector3 getScreenToSurfacePosition(const CameraController *camera);

private:
	BoundingBox m_board;
};
