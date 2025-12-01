#pragma once

#include "entites/models.h"
#include "raylib.h"
#include "view/element_view.h"
#include "view/person_view.h"
#include "view/partner_relation_view.h"
#include <memory>

class ParentalRelationView : public ElementView, public IMovable {
public:
	ParentalRelationView(ParentalRelation relation, std::weak_ptr<PartnerRelationView> partnerRel, std::weak_ptr<PersonView> child) {
		m_model = relation;
		m_partnerRel = partnerRel;
		m_child = child; 
		m_selectionPosition = m_partnerRel.lock()->getChildrenConnectionPoint();
	}

	id_t getId() const override {
		return m_model.id;
	};
	void updateModel(ParentalRelation model, std::weak_ptr<PartnerRelationView> partnerRel, std::weak_ptr<PersonView> child) {
		m_model = model;
		m_partnerRel = partnerRel;
		m_child = child;
	}

	ParentalRelation getModel() const {
		return m_model;
	}
	void update(float dt) override;
	void draw() override;
	bool isColliding(Vector3 point) override;
	bool isColliding(BoundingBox box) override;

	void setChild(std::weak_ptr<PersonView> child);

	Vector3 getPosition() override;
	void setPosition(Vector3 position)  override;

	Action<ParentalRelation> onUpdate;

private:
	ParentalRelation m_model;
	std::weak_ptr<PartnerRelationView> m_partnerRel;
	std::weak_ptr<PersonView> m_child;
	Vector3 m_selectionPosition;
	Vector3 m_position;
};
