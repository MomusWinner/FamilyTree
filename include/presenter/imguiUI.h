#pragma once

#include "contracts/user_interface.h"
#include "entites/models.h"
#include "utils.h"
#include <string>

constexpr size_t INPUT_TEXT_LENGTH = 500;

struct CreatePersonPanelData {
	char* name;
	char* birthDate;
	char* deathDate;

	CreatePersonPanelData() {
		name = new char[INPUT_TEXT_LENGTH];
		birthDate = new char[INPUT_TEXT_LENGTH];
		deathDate = new char[INPUT_TEXT_LENGTH];

		name[0] = '\0';
		birthDate[0] = '\0';
		deathDate[0] = '\0';
	}

	CreatePersonData toCreatePersonData() {
		return CreatePersonData {
			.name = name,
			.birthDate = parseDateTime(birthDate),
			.deathDate = parseDateTime(deathDate)
		};
	}
};

struct EditPersonPanelData {
	id_t id;
	char *name;
	char* birthDate;
	char* deathDate;

	EditPersonPanelData() {
		id = BAD_ID;
		name = new char[INPUT_TEXT_LENGTH];
		birthDate = new char[INPUT_TEXT_LENGTH];
		deathDate = new char[INPUT_TEXT_LENGTH];

		name[0] = '\0';
		birthDate[0] = '\0';
		deathDate[0] = '\0';
	}

	EditPersonData toEditPersonData() {
		return EditPersonData {
			.id = id,
			.name = name,
			.birthDate = parseDateTime(birthDate),
			.deathDate = parseDateTime(deathDate)
		};
	}
};

class ImguiUserInterface : public IUserInterface {
public:
	ImguiUserInterface();
	~ImguiUserInterface();
	void setupFont(std::string fontPath);

	void update(float dt) override;
	void draw() override;

	bool isFocused() override {
		return (m_isCreatePersonPanelOpen || m_isEditPersonPanelOpen);
	}

	bool isCreatePersonPanelOpen() const override;
	void openCreatePersonPanel() override;
	void closeCreatePersonPanel() override;

	bool isEditPersonPanelOpen() const override;
	void openEditPersonPanel(EditPersonData data) override;
	void closeEditPersonPanel() override;

private:
	bool m_isCreatePersonPanelOpen;
	bool m_isEditPersonPanelOpen;
	CreatePersonPanelData m_createPersonData;
	EditPersonPanelData m_updatePersonData;
};
