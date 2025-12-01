#include "contracts/user_interface.h"
#include "contracts/repository.h"
#include "editor/editor.h"
#include "presenter/imguiUI.h"
#include "repository/repository_json.h"
#include "raylib.h"
#include "app/person_use_cases.h"
#include "rlgl.h"
#include "rcamera.h"
#include "resource_dir.h"

using namespace std;

const int screenWidth = 1280;
const int screenHeight = 720;

IUserInterface* ui;
IFamilyTreeRepository* repository;
Editor* editor;

void Init();
void Update(float);
void Draw();
void Clean();

int main() {
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI | FLAG_MSAA_4X_HINT);

	InitWindow(screenWidth, screenHeight, "FamilyTree");
	SearchAndSetResourceDir("resources");

	SetExitKey(-1);

	Init();

	while (!WindowShouldClose()) {

		if (IsKeyDown(KEY_ESCAPE)) {
			break;
		}

		Update(GetFrameTime());

		ClearBackground(DARKBLUE);

		BeginDrawing();
		Draw();
		EndDrawing();
	}

	editor->save();

	Clean();
	return 0;
}

void Init() {
	auto repositoryJson = new FamilyTreeRepositoryJson();
	repository = repositoryJson;
// repositoryJson->setConfig("tree.json");

	auto imguiUi = new ImguiUserInterface();
	imguiUi->setupFont("RobotoMono.ttf");
	ui = imguiUi;


	// Init Resources
	int codepointsCount = 0;
	int* codepoints = LoadCodepoints(
			"ABCDEFGHILJKLMNOPQRSTUVWXYZabcdefghiljklmnopqrstuvwxyz"
			"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя"
			"0123456789"
			".,!?-+()[]{}:;/\\\"'`~@#$%^&*=_|<> ", 
			&codepointsCount
	);
	Font font = LoadFontEx("RobotoMono.ttf", 128, codepoints, codepointsCount);
	SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
	GenTextureMipmaps(&font.texture);

	UnloadCodepoints(codepoints);
	
	auto theme = new Theme {
		.font = font,
		.background = Color{164, 221, 219, 255},
		.person = Color{70, 130, 50, 255},
		.partnerRel = Color{196, 44, 44, 255},
		.parentalRel = Color{196, 44, 44, 255},
		.personSelected = Color{91, 171, 64, 255},
		.partnerRelSelected = Color{143, 90, 90, 255},
		.parentalRelSelected = Color{143, 90, 90, 255},

	};
	editor = new Editor(repository, ui, theme);
	editor->openFile("tree.json");

	SetTargetFPS(60); 
}

Vector3 position;

void Update(float dt) {
	if (GetKeyPressed() == KEY_N) {
		editor->createPerson();
	}

	ui->update(dt);

	if (!ui->isFocused()) {
		editor->update(dt);
	}
}

void DrawProfile() {
	float width = GetScreenWidth();
	float height = GetScreenHeight();
	float offset = 400;

	DrawText("Family Tree", width - offset, 10, 20, WHITE);
	string fpsStr = "FPS: " + to_string(GetFPS());
	DrawText(fpsStr.c_str(), width - offset, 30, 20, WHITE);
}

void Draw() {
	ClearBackground(Editor::getTheme()->background);

	editor->draw();

	// DrawProfile();

	ui->draw();
}

void Clean() {
	CloseWindow();
}
