#pragma  once

#include "base/action.h"
#include <ctime>
#include <optional>
#include <string>

struct CreatePersonData {
	std::string name;
	std::optional<tm> birthDate;
	std::optional<tm> deathDate;
};

struct EditPersonData {
	id_t id;
	std::string name;
	std::optional<tm> birthDate;
	std::optional<tm> deathDate;
};

struct IUserInterface{
	Action<CreatePersonData> onPersonCreated; 
	Action<EditPersonData> onPersonEdited; 

	virtual void draw() = 0;
	virtual void update(float dt) = 0;

	virtual bool isFocused() = 0;

	virtual bool isCreatePersonPanelOpen() const = 0;
	virtual void openCreatePersonPanel() = 0;
	virtual void closeCreatePersonPanel() = 0;

	virtual bool isEditPersonPanelOpen() const = 0;
	virtual void openEditPersonPanel(EditPersonData data) = 0;
	virtual void closeEditPersonPanel() = 0;
};
