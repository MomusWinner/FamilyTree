//
// #include "ui.h"
// #include "raygui.h"
// #include "raylib.h"
// #include <string>
//
// int GuiTextInput(Rectangle bounds, char *text, int textMaxSize) {
//     #if !defined(RAYGUI_TEXTINPUTBOX_BUTTON_HEIGHT)
//         #define RAYGUI_TEXTINPUTBOX_BUTTON_HEIGHT      24
//     #endif
//     #if !defined(RAYGUI_TEXTINPUTBOX_BUTTON_PADDING)
//         #define RAYGUI_TEXTINPUTBOX_BUTTON_PADDING     12
//     #endif
//     #if !defined(RAYGUI_TEXTINPUTBOX_HEIGHT)
//         #define RAYGUI_TEXTINPUTBOX_HEIGHT             26
//     #endif
//
//     // Used to enable text edit mode
//     // WARNING: No more than one GuiTextInputBox() should be open at the same time
//     static bool textEditMode = false;
//
//     int result = -1;
//
//     Rectangle textBoxBounds = { 0 };
//     textBoxBounds.x = bounds.x;
//     textBoxBounds.y = bounds.y;
//     textBoxBounds.width = bounds.width;
//     textBoxBounds.height = bounds.height;
//
//     // Draw control
//     //--------------------------------------------------------------------
//
//     // Draw message if available
//     if (GuiTextBox(textBoxBounds, text, textMaxSize, textEditMode)) textEditMode = !textEditMode;
//
//     int prevBtnTextAlignment = GuiGetStyle(BUTTON, TEXT_ALIGNMENT);
//     GuiSetStyle(BUTTON, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
//
//
//     if (result >= 0) textEditMode = false;
//
//     GuiSetStyle(BUTTON, TEXT_ALIGNMENT, prevBtnTextAlignment);
//     //--------------------------------------------------------------------
//
//     return result;      // Result is the pressed button index
// }
//
//
// void UI::update(float dt) {
//
// }
//
// void UI::draw() {
// 	float width = GetScreenWidth();
// 	float height = GetScreenHeight();
//
// 	float window_width = 500;
// 	float window_height = 500;
//
// 	Rectangle windowBounds = {
// 		width / 2 - window_width /2,
// 		height / 2 - window_height /2,
// 		window_width,
// 		window_height
// 	};
//
// 	if (GuiButton({ 24, 24, 100, 50}, "New")) {
// 		m_isCreatePersonPanelOpen = !m_isCreatePersonPanelOpen;
// 	}
//
// 	if (m_isCreatePersonPanelOpen) {
// 		if (GuiWindowBox(windowBounds, "Create new person")) {
// 			m_isCreatePersonPanelOpen = false;
// 		} else {
// 			GuiTextInput({ windowBounds.x + 10, windowBounds.y + 30, 200, 20}, m_createPersonName, 1000);
// 			// GuiTextInput({ windowBounds.x + 10, windowBounds.y + 60, 200, 20}, m_createUserName, 1000);
// 			if (GuiButton({ windowBounds.x + 10, windowBounds.y + 60, 200, 20}, "Create")){
// 				Person person;
// 				person.name = m_createPersonName;
// 				m_onCreateNewPerson.invoke(person);
// 				m_isCreatePersonPanelOpen = false;
// 			}
// 		}
// 	}
//
// 	if (m_isEditPersonPanelOpen) {
// 		if (GuiWindowBox(windowBounds, "Edit person")) {
// 			m_isEditPersonPanelOpen = false;
// 		} else {
// 			GuiTextInput({ windowBounds.x + 10, windowBounds.y + 30, 200, 20}, m_editPersonName, 1000);
// 			if (GuiButton({ windowBounds.x + 10, windowBounds.y + 60, 200, 20}, "Accept")){
// 				Person person = m_editPerson;
// 				person.name = m_editPersonName;
// 				m_onEditPerson.invoke(person);
// 				m_isEditPersonPanelOpen = false;
// 			}
// 		}
// 	}
// }
//
// void UI::openEditPersonPanel(const Person person) {
// 	m_isEditPersonPanelOpen = true;
// 	m_editPerson = person;
// 	std::strcpy(m_editPersonName, person.name.c_str());
// }
