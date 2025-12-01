#include "editor/editor.h"
#include "contracts/user_interface.h"
#include "entites/models.h"
#include "raylib.h"
#include "raymath.h"
#include "view/element_view.h"
#include "view/parental_relation_view.h"
#include "view/partner_relation_view.h"
#include "view/person_view.h"
#include <memory>
#include <ranges>
#include <string>

Theme* Editor::m_theme;

void Editor::openFile(std::string path) {
	m_repository->load(path);
	m_documentPath = path;

	for (const auto& person : m_repository->getPeople()) {
		createPerson(person);
	}
	for (const auto& partnerRel : m_repository->getPartnerRelations()) {
		createPartnerRelation(partnerRel);
	}
	for (const auto& parentalRel : m_repository->getParentalRelations()) {
		createParentalRelation(parentalRel);
	}

	m_ui->onPersonCreated.add([this](CreatePersonData p) {
		auto pos = m_surface.getScreenToSurfacePosition(m_cameraController.get());
		m_repository->createPerson(Person {
			.name = p.name,
			.birthDate = p.birthDate,
			.deathDate = p.deathDate,
			.position = {pos.x, pos.y, pos.z},
		});
	});

	m_ui->onPersonEdited.add([this](EditPersonData p) {
		Person person = m_repository->getPersonById(p.id);
		person.name = p.name;
		person.birthDate = p.birthDate,
		person.deathDate = p.deathDate,

		m_repository->updatePerson(person);
	});

	m_repository->onCreatePerson.add([this](Person p) {
		createPerson(p);
	});
	m_repository->onUpdatePerson.add([this](Person p) {
		updatePerson(p);
	});
	m_repository->onRemovePerson.add([this](id_t id) {
		m_people.erase(id);
	});

	m_repository->onCreatePartnerRelation.add([this](PartnerRelation rel) {
		createPartnerRelation(rel);
	});
	m_repository->onUpdatePartnerRelation.add([this](PartnerRelation rel) {
		updatePartnerRelation(rel);
	});
	m_repository->onRemovePartnerRelation.add([this](id_t id) {
		m_partnerRels.erase(id);
	});

	m_repository->onCreateParentalRelation.add([this](ParentalRelation rel) {
		createParentalRelation(rel);
	});
	m_repository->onUpdateParentalRelation.add([this](ParentalRelation rel) {
		updateParentalRelation(rel);
	});
	m_repository->onRemoveParentalRelation.add([this](id_t id) {
		m_parentalRels.erase(id);
	});
}

void Editor::update(float dt) {
	m_cameraController->update(dt);

	for (const auto& [id, person] : m_people) {
		person->update(dt);
	}
	for (const auto& [id, rel] : m_partnerRels) {
		rel->update(dt);
	}
	for (const auto& [id, rel] : m_parentalRels) {
		rel->update(dt);
	}

	if (m_linkingElement != nullptr) {
		m_linkingElement->draw();
	}

	// Input handling
	Vector3 surfPoint = m_surface.getScreenToSurfacePosition(m_cameraController.get());
	ElementView *element = getCollidedElement(surfPoint);

	if (IsMouseButtonUp(MOUSE_LEFT_BUTTON)) {
		if (m_mode == EditorMode::Moving) {
			for (auto element : m_taken) {
				updateElementData(element);
			}
			m_mode = EditorMode::Idle;
		}
	}

	if (IsKeyPressed(KEY_K) && m_taken.size() > 0) {
		for (auto element : m_taken) {
			removeElementData(element);
		}
		m_mode = EditorMode::Idle;
	}

	if (IsKeyDown(KEY_LEFT_CONTROL)) {
		if (m_mode == EditorMode::Idle) {
			m_mode = EditorMode::Selecting;
		}

		if (
			IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
			element != nullptr &&
			!isTaken(element)
		) {
			takeElement(element);
		}
	} else if (m_mode == EditorMode::Selecting) {
		m_mode = EditorMode::Idle;
	}

	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&  m_mode == EditorMode::Idle) {
		if (element != nullptr) {
			if (!isTaken(element)){
				dropTakenElements();
				takeElement(element);
			}
			m_moveOrigin = surfPoint;
			m_mode = EditorMode::Moving;
		} else {
			dropTakenElements();
			m_mode = EditorMode::Idle;
		}
	}

	if (
		IsMouseButtonPressed(MOUSE_RIGHT_BUTTON) &&
		m_mode == EditorMode::Idle &&
		element != nullptr
	) {
		if (auto personView = dynamic_cast<PersonView*>(element)) {
			m_ui->openEditPersonPanel(
				EditPersonData{
					.id=personView->getId(),
					.name = personView->getModel().name,
					.birthDate = personView->getModel().birthDate,
					.deathDate = personView->getModel().deathDate,
				}
			);
		}
	}

	if (
		IsKeyPressed(KEY_R) &&
		m_mode == EditorMode::Idle &&
		element != nullptr
	) {
		TraceLog(LOG_INFO,"Start Linking");
		if (auto personView = dynamic_cast<PersonView*>(element)) {
			auto partnerRel = PartnerRelation {.partner1Id = personView->getId()};
			m_linkingElement = std::make_unique<PartnerRelationView>(partnerRel, m_people[personView->getId()], std::weak_ptr<PersonView>());
			m_mode = EditorMode::Linking;
		} else if (auto partnerRelView = dynamic_cast<PartnerRelationView*>(element)) {
			auto parentalRel = ParentalRelation {.partnerRelationId = partnerRelView->getId()};
			m_linkingElement = std::make_unique<ParentalRelationView>(parentalRel, m_partnerRels[partnerRelView->getId()], std::weak_ptr<PersonView>());
			m_mode = EditorMode::Linking;
		}
	}


	if (
		m_mode == EditorMode::Linking &&
		m_linkingElement != nullptr
	) {
		if (auto movable = dynamic_cast<IMovable*>(m_linkingElement.get())) {
			movable->setPosition(surfPoint);
		}

		if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && m_linkingElement != nullptr) {
			if (element != nullptr) {
				if (auto partnerRelView = dynamic_cast<PartnerRelationView*>(m_linkingElement.get())) {
					if (auto person = dynamic_cast<PersonView*>(element)) {
						if (person->getId() != partnerRelView->getModel().partner1Id) {
							partnerRelView->setPartner2(m_people[person->getId()]);
							m_repository->createPartnerRelation(partnerRelView->getModel());
						}
					}

				} else if (auto parentalRelView = dynamic_cast<ParentalRelationView*>(m_linkingElement.get())) {
					if (auto child = dynamic_cast<PersonView*>(element)) {
						parentalRelView->setChild(m_people[child->getId()]);
						m_repository->createParentalRelation(parentalRelView->getModel());
					}
				}
			}

			delete m_linkingElement.release();
			m_mode = EditorMode::Idle;
		}
	}

	if (m_mode == EditorMode::Moving) {
		Vector3 moveDir = surfPoint - m_moveOrigin;
		for (auto& element : m_taken) {
			if (auto p = dynamic_cast<IMovable*>(element)) {
				p->setPosition(p->getPosition() + moveDir);
			} 
		}
		m_moveOrigin = surfPoint;
	}

	// if (m_mode == EditorMode::Idle) {
	// 	TraceLog(LOG_INFO, "MODE: Idle");
	// } else if (m_mode == EditorMode::Selecting) {
	// 	TraceLog(LOG_INFO, "MODE: Selecting");
	// } else if (m_mode == EditorMode::Moving) {
	// 	TraceLog(LOG_INFO, "MODE: Moving");
	// }
}

void Editor::draw() {
	BeginMode3D(m_cameraController->getCamera());
		// DrawGrid(1000, 1.0f);
		for (const auto& [id, person] : m_people) {
			person->draw();
		}
		for (const auto& [id, rel] : m_partnerRels) {
			rel->draw();
		}
		for (const auto& [id, rel] : m_parentalRels) {
			rel->draw();
		}

		if (m_linkingElement != nullptr) {
			m_linkingElement->draw();
		}
	EndMode3D();
}

void Editor::createPerson() {
	m_ui->openCreatePersonPanel();
}

void Editor::createPartnerRelation() {

}

void Editor::createParentalRelation() {

}

void Editor::save() {
	m_repository->save();
}

void Editor::createPerson(Person person) {
	m_people[person.id] = std::make_shared<PersonView>(person);
}

void Editor::updatePerson(Person person) {
	auto it = m_people.find(person.id);
	if (it != m_people.end()) {
		it->second->updateModel(person);
	}
}

void Editor::createPartnerRelation(PartnerRelation rel) {
	auto p1View = m_people[rel.partner1Id];
	auto p2View = m_people[rel.partner2Id];
	m_partnerRels[rel.id] = std::make_shared<PartnerRelationView>(rel, p1View, p2View);

	m_partnerRels[rel.id]->onUpdate.add([this](PartnerRelation model) {
		m_repository->updatePartnerRelation(model);
	});
}

void Editor::updatePartnerRelation(PartnerRelation rel) {
	auto it = m_partnerRels.find(rel.id);

	if (it != m_partnerRels.end()) {
		auto p1View = m_people[rel.partner1Id];
		auto p2View = m_people[rel.partner2Id];
		it->second->updateModel(rel, p1View, p2View);
	}
}

void Editor::createParentalRelation(ParentalRelation rel) {
	auto partnerRelView = m_partnerRels[rel.partnerRelationId];
	auto childView = m_people[rel.childId];
	m_parentalRels[rel.id] = std::make_shared<ParentalRelationView>(rel, partnerRelView, childView);

	m_parentalRels[rel.id]->onUpdate.add([this](ParentalRelation model) {
		m_repository->updateParentalRelation(model);
	});
}

void Editor::updateParentalRelation(ParentalRelation rel) {
	auto it = m_parentalRels.find(rel.id);

	if (it != m_parentalRels.end()) {
		auto childView = m_people[rel.childId];
		auto partnerView = m_partnerRels[rel.partnerRelationId];
		it->second->updateModel(rel, partnerView, childView);
	}

	auto partnerRelView = m_partnerRels[rel.partnerRelationId];
	auto childView = m_people[rel.childId];
	m_parentalRels[rel.id] = std::make_shared<ParentalRelationView>(rel, partnerRelView, childView);
}

void Editor::updateElementData(ElementView *element) {
	if (const auto& p = dynamic_cast<PersonView*>(element)) {
		m_repository->updatePerson(p->getModel());
	} else if (const auto& partnerRel = dynamic_cast<PartnerRelationView*>(element)) {
		m_repository->updatePartnerRelation(partnerRel->getModel());
	} else if (const auto& parentalRel = dynamic_cast<ParentalRelationView*>(element)) {
		m_repository->updateParentalRelation(parentalRel->getModel());
	}
}

void Editor::removeElementData(ElementView *element) {
	if (const auto& p = dynamic_cast<PersonView*>(element)) {
		m_repository->removePerson(p->getId());
	} else if (const auto& partnerRel = dynamic_cast<PartnerRelationView*>(element)) {
		m_repository->removePartnerRelation(partnerRel->getId());
	} else if (const auto& parentalRel = dynamic_cast<ParentalRelationView*>(element)) {
		m_repository->removeParentalRelation(parentalRel->getId());
	}
}

void Editor::takeElement(ElementView *element) {
	if (!isTaken(element)){
		element->select();
		m_taken.push_back(element);
	}
}

void Editor::dropTakenElements() {
	for (auto element : m_taken) {
		element->deselect();
	}
	m_taken.clear();
}

ElementView *Editor::getCollidedElement(Vector3 point) {
	for (auto& [_, person] : m_people) {
		if (person->isColliding(point)) {
			return person.get();
		}
	}

	for (auto& [_, rel] : m_partnerRels) {
		if (rel->isColliding(point)) {
			return rel.get();
		}
	}

	for (auto& [_, rel] : m_parentalRels) {
		if (rel->isColliding(point)) {
			return rel.get();
		}
	}
	return nullptr;
}

bool Editor::isTaken(ElementView *element){
	for (const auto& el : m_taken) {
		if (el->getId() == element->getId() && typeid(*el) == typeid(*element)) {
			return true;
		}
	}
	return false;
}
