#include "view/parental_relation_view.h"
#include "editor/editor.h"
#include "raylib.h"
#include "raymath.h"
#include "utils.h"
#include "tree_config.h"

static bool CheckCollisionLinePoint(Vector3 a, Vector3 b, float thickness, Vector3 point) {
	Vector3 ab = b - a;
	Vector3 ap = point - a;

	float t = Vector3DotProduct(ap, ab) / Vector3DotProduct(ab, ab);

	if (t < 0) {
		return false;
	}

	Vector3 proj = a + ab * t;
	if (Vector3Length(point - proj) < thickness) {
		return true;
	}

	return false;
}

static void drawRelLine(Vector3 p1, Vector3 p2, Color color = WHITE) {
	DrawCylinderEx(p1, p2, RELATION_LINE_WIDTH, RELATION_LINE_WIDTH, 15, color);
}

static void drawRelSphere(Vector3 p, Color color = WHITE) {
	DrawSphere(p, RELATION_POINT_RADIUS, color);
}

void ParentalRelationView::update(float dt) {
}

void ParentalRelationView::draw() {
	Color color = m_isSelected ? Editor::getTheme()->parentalRelSelected : Editor::getTheme()->parentalRel;
	auto child = m_child.lock();
	auto partnerRel = m_partnerRel.lock();
	
	if (child && partnerRel) {
		Vector3 partnerRelPos = partnerRel->getChildrenConnectionPoint();
		Vector3 childPos = child->getParentalConnectionPoint();
		Vector3 pos = Vector3(childPos.x, childPos.y, partnerRelPos.z);

		drawRelLine(partnerRelPos, pos, color);
		drawRelLine(pos, childPos, color);
	} else if (partnerRel && !child) {
		Vector3 partnerRelPos = partnerRel->getChildrenConnectionPoint();
		Vector3 position = Vector3(m_position.x, m_position.y, m_position.z);
		Vector3 pos = Vector3(position.x, position.y, partnerRelPos.z);

		drawRelLine(partnerRelPos, pos, color);
		drawRelLine(pos, position, color);
	}
}

void ParentalRelationView::setChild(std::weak_ptr<PersonView> child) {
	if (auto person = child.lock()) {
		m_child = child;
		m_model.childId = person->getId();
		onUpdate.invoke(m_model);
	}
}

Vector3 ParentalRelationView::getPosition() {
	return m_position;
}

void ParentalRelationView::setPosition(Vector3 position) {
	m_position = position;
}

bool ParentalRelationView::isColliding(Vector3 point) {
	auto child = m_child.lock();
	auto partnerRel = m_partnerRel.lock();
	
	if (partnerRel && child) {
		Vector3 partnerRelPos = partnerRel->getChildrenConnectionPoint();
		Vector3 childPos = child->getParentalConnectionPoint();
		Vector3 pos = Vector3(childPos.x, childPos.y, partnerRelPos.z);

		if (CheckCollisionLinePoint(partnerRelPos, pos, RELATION_LINE_WIDTH, point)) {
			return true;
		}

		if (CheckCollisionLinePoint(pos, childPos, RELATION_LINE_WIDTH, point)) {
			return true;
		}

		if (CheckCollisionLinePoint(partnerRelPos, childPos, RELATION_LINE_WIDTH, point)) {
			return true;
		}
	}

	return false;
}

bool ParentalRelationView::isColliding(BoundingBox box) {
	auto child = m_child.lock();
	auto partnerRel = m_partnerRel.lock();
	
	if (partnerRel && child) {
		Vector3 partnerRelPos = partnerRel->getChildrenConnectionPoint();
		Vector3 childPos = child->getParentalConnectionPoint();
		Vector3 pos = {partnerRelPos.x, partnerRelPos.y, childPos.z};

		if (CheckCollisionLineBox(partnerRelPos, pos, box)) {
			return true;
		}

		if (CheckCollisionLineBox(pos, childPos, box)) {
			return true;
		}
	}

	return false;
}
