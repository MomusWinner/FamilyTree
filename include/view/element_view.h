#pragma once

#include "entites/models.h"
#include "raylib.h"

class ElementView {
public:
	ElementView() {
		m_isSelected = false;
	}

	virtual id_t getId() const = 0;
	virtual void draw() = 0;
	virtual void update(float dt) = 0;
	virtual bool isColliding(Vector3 point) = 0;
	virtual bool isColliding(BoundingBox box) = 0;
	// virtual void updateFromRepository(IFamilyTreeRepository* repository) = 0;
	// virtual void removeFromRepository(IFamilyTreeRepository* repository) = 0;

	void select() {
		m_isSelected = true;
	}

	void deselect() {
		m_isSelected = false;
	}

protected:
	static Vector3 posToVector3(const Position& pos) {
		return Vector3 {pos.x, pos.y, pos.z};
	}

	static Position vector3ToPos(const Vector3& v) {
		return Position {v.x, v.y, v.z};
	}

	bool m_isSelected;
};

struct IMovable {
	virtual Vector3 getPosition() = 0;
	virtual void setPosition(Vector3 position) = 0;
};
