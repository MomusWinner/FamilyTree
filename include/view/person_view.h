#pragma once

#include "base/action.h"
#include "entites/models.h"
#include "raylib.h"
#include "view/element_view.h"

class PersonView : public ElementView, public IMovable {
public:
	PersonView(Person person) {
		m_model = person;
		m_pos = posToVector3(person.position);
	}

	id_t getId() const override {
		return m_model.id;
	};
	Person getModel() {
		m_model.position = vector3ToPos(m_pos);
		return m_model;
	}
	void updateModel(Person model) {
		m_model = model;
	}

	void update(float dt) override;
	void draw() override;

	void setPosition(Vector3 position) override {
		m_pos = position;
	}
	Vector3 getPosition() override {
		return m_pos;
	}

	bool isColliding(Vector3 point) override;
	bool isColliding(BoundingBox box) override;
	Vector3 getPartnerConnectionPoint();
	Vector3 getParentalConnectionPoint();

	Action<Person> onUpdate;

private:
	Person m_model;
	Vector3 m_pos;
};
