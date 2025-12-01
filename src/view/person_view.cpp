#include "view/person_view.h"
#include "editor/editor.h"
#include "entites/models.h"
#include "tree_config.h"
#include "raylib.h"
#include "raymath.h"
#include "utils.h"
#include <ctime>
#include <string>

static std::string foramtPersonName(const std::string& name) {
	std::string out;
	out.reserve(name.size() + 2);

	std::string word;
	for (char c : name) {
		if (c == ' ') {
			if (!word.empty()) {
				out += word + "\n";
				word.clear();
			}
		} else {
			word += c;
		}
	}

	if (!word.empty()) {
		out += word;
	}

	return out;
}

void PersonView::update(float dt) {
}

void PersonView::draw() {
	Color color = m_isSelected ? Editor::getTheme()->personSelected : Editor::getTheme()->person;
	DrawCube(m_pos, PERSON_VIEW_WIDTH, PERSON_VIEW_HEIGHT, PERSON_VIEW_LENGTH, color);
	std::string personData = foramtPersonName(m_model.name) + "\n";

	if (m_model.birthDate.has_value() || m_model.deathDate.has_value()) {
		personData += "\n";

		if (m_model.birthDate.has_value() && !m_model.deathDate.has_value()) {
			std::time_t now_time = std::time(nullptr);
			std::tm *time = std::localtime(&now_time);
			int age = calculateAge(m_model.birthDate.value(), *time);
			personData +=  dateTimeToString(m_model.birthDate.value()) + " (" + std::to_string(age) + ")\n";
		} else if (m_model.birthDate.has_value() && !m_model.deathDate.has_value()) {
			int age = calculateAge(m_model.birthDate.value(), m_model.deathDate.value());
			personData +=  dateTimeToString(m_model.birthDate.value()) + " (" + std::to_string(age) + " )\n";
		} else if (!m_model.birthDate.has_value()) {
			personData +=  "?\n"; 
		}

		personData += m_model.deathDate.has_value() ? dateTimeToString(m_model.deathDate.value()) : "---"; 
		personData += "\n";
	}

	float padding = 0.1f;
	DrawText3D(
		Editor::getTheme()->font,
		personData.c_str(),
		m_pos + Vector3{-PERSON_VIEW_WIDTH/2  + padding, PERSON_VIEW_HEIGHT/2 + padding, -PERSON_VIEW_LENGTH/2 + padding},
		0.5f,
		0.05f,
		-0.1f,
		false,
		WHITE	
	);
}

Vector3 PersonView::getPartnerConnectionPoint() {
	return m_pos;
}

Vector3 PersonView::getParentalConnectionPoint() {
	return m_pos + Vector3{0, 0, -PERSON_VIEW_LENGTH/2};
}

bool PersonView::isColliding(Vector3 point) {
	return (
		point.x > m_pos.x - PERSON_VIEW_WIDTH/2 &&
		point.y > m_pos.y - PERSON_VIEW_HEIGHT/2 &&
		point.z > m_pos.z - PERSON_VIEW_LENGTH/2 &&

		point.x < m_pos.x + PERSON_VIEW_WIDTH/2 &&
		point.y < m_pos.y + PERSON_VIEW_HEIGHT/2 &&
		point.z < m_pos.z + PERSON_VIEW_LENGTH/2
	);
}

bool PersonView::isColliding(BoundingBox box) {
	return CheckCollisionBoxes(box, BoundingBox{
		.min = {m_pos.x - PERSON_VIEW_WIDTH/2, m_pos.y - PERSON_VIEW_HEIGHT/2, m_pos.z - PERSON_VIEW_LENGTH/2 },
		.max = {m_pos.x + PERSON_VIEW_WIDTH/2, m_pos.y + PERSON_VIEW_HEIGHT/2, m_pos.z + PERSON_VIEW_LENGTH/2 }
	});
}
