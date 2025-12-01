#pragma once 

#include "camera_controller.h"
#include "contracts/repository.h"
#include "contracts/user_interface.h"
#include "editor/surface.h"
#include "entites/models.h"
#include "raylib.h"
#include "view/element_view.h"
#include "view/parental_relation_view.h"
#include "view/person_view.h"
#include <map>
#include <memory>
#include <string>

struct Theme;

enum class EditorMode {
	Idle,
	Selecting,
	Linking,
	Moving,
};

class Editor {
public:
	Editor(IFamilyTreeRepository *repository, IUserInterface *ui, Theme *theme) {
		m_theme = theme;
		m_repository = repository;
		m_ui = ui;
		m_mode = EditorMode::Idle;
		m_surface = Surface();
		m_cameraController = std::make_unique<CameraController>(5);
		
	}

	void openFile(std::string path);
	void save();

	void update(float dt);
	void draw();

	void createPerson();
	void createPartnerRelation();
	void createParentalRelation();


	void updateElementData(ElementView *element);
	void removeElementData(ElementView *element);

	void takeElement(ElementView *element);
	void dropTakenElements();

	ElementView *getCollidedElement(Vector3 point);

	static Theme *getTheme() {
		return m_theme;
	};

private:
	void createPerson(Person person);
	void updatePerson(Person person);
	void createPartnerRelation(PartnerRelation rel);
	void updatePartnerRelation(PartnerRelation rel);
	void createParentalRelation(ParentalRelation rel);
	void updateParentalRelation(ParentalRelation rel);
	bool isTaken(ElementView *element);

	EditorMode m_mode;
	std::string m_documentPath;

	IFamilyTreeRepository *m_repository;
	IUserInterface *m_ui;
	std::unique_ptr<CameraController> m_cameraController;
	Surface m_surface;
	static Theme *m_theme;

	std::map<id_t, std::shared_ptr<PersonView>> m_people;
	std::map<id_t, std::shared_ptr<PartnerRelationView>> m_partnerRels;
	std::map<id_t, std::shared_ptr<ParentalRelationView>> m_parentalRels;
	std::vector<ElementView*> m_taken;
	Vector3 m_moveOrigin;

	std::unique_ptr<ElementView> m_linkingElement;
	bool isSelectingPerItem;
};

struct Theme {
	Font font;
	Color background;
	Color person;
	Color partnerRel;
	Color parentalRel;
	Color personSelected;
	Color partnerRelSelected;
	Color parentalRelSelected;
};
