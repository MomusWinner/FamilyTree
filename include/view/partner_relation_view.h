#pragma once

#include "base/action.h"
#include "entites/models.h"
#include "raylib.h"
#include "view/element_view.h"
#include "view/person_view.h"
#include <memory>

class PartnerRelationView : public ElementView, public IMovable {
public:
	PartnerRelationView(PartnerRelation relation, std::weak_ptr<PersonView> p1, std::weak_ptr<PersonView> p2) {
		m_model = relation;
		m_p1 = p1;
		m_p2 = p2;
		m_position = posToVector3(relation.position);
	}

	id_t getId() const override {
		return m_model.id;
	}
	PartnerRelation getModel() {
		m_model.position = vector3ToPos(m_position);
		return m_model;
	}
	void updateModel(PartnerRelation model, std::weak_ptr<PersonView> p1, std::weak_ptr<PersonView> p2) {
		m_model = model;
	}

	void update(float dt) override;
	void draw() override;

	void setPosition(Vector3 position) override {
		m_position = position;
	}
	Vector3 getPosition() override {
		return m_position;
	}

	bool isColliding(Vector3 point) override;
	bool isColliding(BoundingBox box) override;
	Vector3 getChildrenConnectionPoint();

	void setPartner2(std::weak_ptr<PersonView> p2);

	Action<PartnerRelation> onUpdate;

private:
	PartnerRelation m_model;
	std::weak_ptr<PersonView> m_p1;
	std::weak_ptr<PersonView> m_p2;
	Vector3 m_position;
};
