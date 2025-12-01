#pragma once

#include "camera_controller.h"
#include "raylib.h"
// #include "ui.h"
#include <memory>

class GameState {
public:
	GameState(GameState &other) = delete;
	void operator=(const GameState&) = delete;
	
	static GameState& getInstance() {
		static GameState instance;
		return instance;
	}

	struct {
		Font font;
	} resources;

	std::unique_ptr<CameraController> cameraController;
	// std::unique_ptr<UI> ui;


private:
	GameState() {}
	static GameState* m_instance;
};
