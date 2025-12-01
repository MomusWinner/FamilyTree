#include "view/partner_relation_view.h"
#include "editor/editor.h"
#include "raylib.h"
#include "raymath.h"
#include "utils.h"
#include <stdexcept>
#include "tree_config.h"

static void drawRelLine(Vector3 p1, Vector3 p2, Color color = WHITE) {
	DrawCylinderEx(p1, p2, RELATION_LINE_WIDTH, RELATION_LINE_WIDTH, 15, color);
}

static void drawRelSphere(Vector3 p, Color color = WHITE) {
	DrawSphere(p, RELATION_POINT_RADIUS, color);
}

void PartnerRelationView::update(float dt) {
}

void PartnerRelationView::draw() {
	Color color = m_isSelected ? Editor::getTheme()->partnerRelSelected : Editor::getTheme()->partnerRel;

	auto p1 = m_p1.lock();
	auto p2 = m_p2.lock();

	if (p1 && p2) {
		Vector3 p1Pos = p1->getPartnerConnectionPoint();
		Vector3 p2Pos = p2->getPartnerConnectionPoint();

		Vector3 ap = m_position - p1Pos ;
		Vector3 ab = p2Pos - p1Pos ;
		float t = Vector3DotProduct(ap, ab) / Vector3DotProduct(ab, ab);

		if (t > 0 && t < 1) {
			Vector3 proj = projection(p1Pos, p2Pos, m_position);
			drawRelLine(proj, m_position, color);
		} else {
			drawRelLine(p2Pos + (p1Pos - p2Pos) / 2, m_position, color);
		}

		drawRelLine(p1Pos, p2Pos, color);
		drawRelSphere(m_position, color);
	}
	else if (p1 && !p2) {
		Vector3 p1Pos = p1->getPartnerConnectionPoint();
		drawRelLine(p1Pos, m_position, color);
	} else {
		throw std::runtime_error("Person1 and Person2 is deleted");
	}
}

void PartnerRelationView::setPartner2(std::weak_ptr<PersonView> p2) {
	if (auto p2View = p2.lock()) {
		m_p2 = p2;
		m_model.partner2Id = p2View->getId();

		auto p1View = m_p1.lock();

		if (p1View && p2View) {
			Vector3 p1Pos = p1View->getPartnerConnectionPoint();
			Vector3 p2Pos = p2View->getPartnerConnectionPoint();
			m_position = p1Pos + (p2Pos - p1Pos) / 2;
		}

		onUpdate.invoke(m_model);
	}
}

Vector3 PartnerRelationView::getChildrenConnectionPoint() {
	return m_position;
}

bool PartnerRelationView::isColliding(Vector3 point) {
	return Vector3Length(m_position - point) < RELATION_POINT_RADIUS;
}

bool PartnerRelationView::isColliding(BoundingBox box) {
	auto p1 = m_p1.lock();
	auto p2 = m_p2.lock();

	if (p1 && p2) {
		Vector3 p1Pos = p1->getPartnerConnectionPoint();
		Vector3 p2Pos = p2->getPartnerConnectionPoint();
		if (CheckCollisionLineBox(p1Pos, p2Pos, box)) {
			return true;
		}	else {
			return CheckCollisionBoxSphere(box, m_position, RELATION_POINT_RADIUS);
		}
	}
	
	return true;
}
