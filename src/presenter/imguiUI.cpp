#include "contracts/user_interface.h"
#include "presenter/imguiUI.h"
#include "imgui.h"
#include "raylib.h"
#include "utils.h"
#include <string>
#include "rlImGui.h"


ImguiUserInterface::ImguiUserInterface() {

	m_createPersonData = CreatePersonPanelData();
	m_updatePersonData = EditPersonPanelData();
	m_isCreatePersonPanelOpen = false;
	m_isEditPersonPanelOpen = false;

	rlImGuiSetup(true);
}

ImguiUserInterface::~ImguiUserInterface() {
	rlImGuiShutdown();
}

void ImguiUserInterface::setupFont(std::string fontPath) {
	ImGuiIO& io = ImGui::GetIO();
	io.Fonts->Clear();
	io.Fonts->AddFontFromFileTTF(
			fontPath.c_str(),
			16.0f,
			nullptr,
			io.Fonts->GetGlyphRangesCyrillic()
	);
	io.Fonts->Build();
}

void ImguiUserInterface::update(float dt) {
	ImGuiIO& io = ImGui::GetIO();
	// io.DisplaySize = ImVec2((float)GetScreenWidth(), GetScreenHeight());
	// io.DisplayFramebufferScale = ImVec2((float)GetScreenWidth(), GetScreenHeight());

	int screenWidth = GetScreenWidth();
	int screenHeight = GetScreenHeight();

	io.DisplaySize = ImVec2((float)screenWidth, (float)screenHeight);
}

void ImguiUserInterface::draw() {
	rlImGuiBegin();
	bool open = true;
	ImGui::Begin("ToolBar", &open, 
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoCollapse
	);

	ImGui::SetWindowPos(ImVec2(0, 0));
	ImGui::SetWindowSize(ImVec2(80, ImGui::GetIO().DisplaySize.y));
	float buttonWidth = ImGui::GetContentRegionAvail().x;

	if (ImGui::Button("New", ImVec2(buttonWidth, 0))) {
		m_isCreatePersonPanelOpen = true;
	}

	ImGui::End();

	if (m_isCreatePersonPanelOpen) {
		ImGui::Begin("Create Person", &m_isCreatePersonPanelOpen);
		ImGui::InputText("Name", m_createPersonData.name, INPUT_TEXT_LENGTH);
		ImGui::InputText("BirthDate", m_createPersonData.birthDate, INPUT_TEXT_LENGTH);
		ImGui::InputText("DeathDate", m_createPersonData.deathDate, INPUT_TEXT_LENGTH);
		if (ImGui::Button("Create")) {
			onPersonCreated.invoke(m_createPersonData.toCreatePersonData());
		}
		ImGui::End();
	}

	if (m_isEditPersonPanelOpen) {
		ImGui::Begin("Edit Person", &m_isEditPersonPanelOpen);
		ImGui::Text("Id");
		ImGui::InputText("Name", m_updatePersonData.name, INPUT_TEXT_LENGTH);
		ImGui::InputText("BirthDate", m_updatePersonData.birthDate, INPUT_TEXT_LENGTH);
		ImGui::InputText("DeathDate", m_updatePersonData.deathDate, INPUT_TEXT_LENGTH);
		if (ImGui::Button("Ok")) {
			onPersonEdited.invoke(m_updatePersonData.toEditPersonData());
		}
		ImGui::End();
	}

	rlImGuiEnd();
}

bool ImguiUserInterface::isCreatePersonPanelOpen() const {
	return m_isCreatePersonPanelOpen;
}

void ImguiUserInterface::openCreatePersonPanel() {
	m_isCreatePersonPanelOpen = true;
}

void ImguiUserInterface::closeCreatePersonPanel() {
	m_isCreatePersonPanelOpen = false;
}

bool ImguiUserInterface::isEditPersonPanelOpen() const {
	return m_isEditPersonPanelOpen;
}

void ImguiUserInterface::openEditPersonPanel(EditPersonData data) {
	copyStringToCstring(data.name, m_updatePersonData.name, INPUT_TEXT_LENGTH);
	if (data.birthDate.has_value()) {
		copyStringToCstring(dateTimeToString(data.birthDate.value()), m_updatePersonData.birthDate, INPUT_TEXT_LENGTH);
	} else {
		m_updatePersonData.birthDate[0] = '\0';
	}

	if (data.deathDate.has_value()) {
		copyStringToCstring(dateTimeToString(data.deathDate.value()), m_updatePersonData.deathDate, INPUT_TEXT_LENGTH);
	} else {
		m_updatePersonData.deathDate[0] = '\0';
	}

	m_updatePersonData.id = data.id; 
	m_isEditPersonPanelOpen = true;
}

void ImguiUserInterface::closeEditPersonPanel() {
	m_isEditPersonPanelOpen = false;
}
