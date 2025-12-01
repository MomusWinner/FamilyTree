// #pragma once
//
// #include "raylib.h"
// #include <algorithm>
// #include <map>
// #include <set>
// #include <string>
// #include <utility>
// #include <vector>
// #include "json.hpp"
// #include "utils.h"
// using json = nlohmann::json;
//
// using id_t = unsigned int;
// constexpr id_t BAD_ID = ~0U;
//
// constexpr Vector3 BAD_VECTOR3 = {~0, ~0, ~0};
//
// constexpr float PERSON_WIDTH = 4;
// constexpr float PERSON_HEIGHT = 1;
// constexpr float PERSON_LENGTH = 4;
//
// constexpr float PERSON_WIDTH_HALF = PERSON_WIDTH / 2;
// constexpr float PERSON_HEIGHT_HALF = PERSON_HEIGHT / 2;
// constexpr float PERSON_LENGTH_HALF = PERSON_LENGTH / 2;
//
// constexpr float RELATION_LINE_WIDTH = 0.1f;
// constexpr float RELATION_COLLISION_LINE_WIDTH = 0.5f;
//
// constexpr float RELATION_POINT_RADIUS = 0.5f;
//
// static void drawRelLine(Vector3 p1, Vector3 p2, Color color = WHITE) {
// 	DrawCylinderEx(p1, p2, RELATION_LINE_WIDTH, RELATION_LINE_WIDTH, 15, color);
// }
//
// static void drawRelSphere(Vector3 p, Color color = WHITE) {
// 	DrawSphere(p, RELATION_POINT_RADIUS, color);
// }
//
// static bool checkRelationCollision(Ray ray, Vector3 a, Vector3 b) {
// 	Vector3 cross = Vector3CrossProduct(
// 		Vector3CrossProduct(a, b),
// 		b - a 
// 	);
// 	cross = Vector3Normalize(cross);
//
// 	Vector3 p1 = a + cross * (RELATION_COLLISION_LINE_WIDTH / 2);
// 	Vector3 p2 = a - cross * (RELATION_COLLISION_LINE_WIDTH / 2);
// 	Vector3 p3 = b + cross * (RELATION_COLLISION_LINE_WIDTH / 2);
// 	Vector3 p4 = b - cross * (RELATION_COLLISION_LINE_WIDTH / 2);
//
// 	RayCollision collision = GetRayCollisionQuad(ray, p1, p2, p3, p4);
//
// 	return collision.hit;
// }
//
// enum class TreeObjectType {
// 	None,
// 	Person,
// 	PartnerRelation,
// 	ParentalRelation,
// };
//
// // struct TakenObject {
// // 	id_t id;
// // 	TreeObjectType type;
// // };
//
// struct Person {
// 	id_t id;
// 	std::string name;
// 	Vector3 position;
//
// 	// void move(Vector3 pos) override {
// 	// 	position = pos;
// 	// }
//
// 	void draw(Font font, bool selected = false) const {
// 		Color color = selected ? YELLOW : GREEN;
// 		DrawCube(position, PERSON_WIDTH, PERSON_HEIGHT, PERSON_LENGTH, color);
//
// 		float padding = 0.1f;
// 		DrawText3D(
// 			font,
// 			name.c_str(),
// 			Vector3Add(position, Vector3{-PERSON_WIDTH_HALF + padding, PERSON_HEIGHT_HALF + padding, 0}),
// 			0.6f,
// 			0.05f,
// 			-0.1f,
// 			false,
// 			BLACK
// 		);
// 	}
// };
//
// struct PartnerRelation {
// 	id_t id = BAD_ID;
// 	Vector3 position = {0 , 0, 0};
// 	id_t partner1Id = BAD_ID;
// 	id_t partner2Id = BAD_ID;
// 	// bool dirty = true;
//
// 	void update(const Vector3& partner1, const Vector3& partner2) {
// 		float maxX = std::max(partner1.x, partner2.x);
// 		float minX = std::min(partner1.x, partner2.x);
//
// 		if (position.x > maxX) {
// 			position.x = maxX;
// 		} else if (position.x < minX) {
// 			position.x = minX;
// 		}
// 	}
//
// 	void draw(const Vector3& partner1, const Vector3& partner2, bool selected = false) const {
// 		Color color = selected ?  YELLOW : RED;
// 		drawRelLine(partner1, partner2, color);
// 		Vector3 proj = projection(partner1, partner2, position);
// 		drawRelLine(proj, position, color);
// 		// drawRelLine(proj, position, color);
// 		drawRelSphere(position, color);
// 	}
//
// 	void preliminarilyDraw(const Vector3& partner1, const Vector3& p) const {
// 		drawRelLine(partner1, p);
// 	}
// };
//
// struct ParentalRelation {
// 	id_t id = BAD_ID;
// 	Vector3 position = {0, 0, 0};
// 	id_t partnerRelationId = BAD_ID;
// 	id_t childId;
//
// 	json to_json() const { json j;
// 		j["id"] = id;
// 		j["position"] = positionToString(position);
// 		j["partner_relation_id"] = partnerRelationId;
// 		j["child_id"] = childId;
//
// 		return j;
// 	}
//
// 	static ParentalRelation from_json(json j) {
// 		return {
// 			.id = j["id"],
// 			.position =  stringToPosition(j["position"]),
// 			.partnerRelationId = j["partner_relation_id"],
// 			.childId = j["child_id"],
// 		};
// 	}
//
// 	void draw(const Vector3& parentalRelPos, const Vector3& children, bool selected = false) const {
// 		Color color = selected ? YELLOW : WHITE; 
// 		// drawRelLine(partner1, partner2);
// 		// Vector3 proj = projection(partner1, partner2, position);
// 		// drawRelLine(proj, position);
// 		//
//
// 		// auto [p1, p2] = getPartnerPositionsByRelation(m_partnerRelations[val.partnerRelationId]);
// 		// Vector3 rPos = p1 - (p1 - p2) / 2;
// 		// DrawCylinderEx(rPos, m_people[val.childId].position, RELATION_LINE_WIDTH, RELATION_LINE_WIDTH, 15, RED);
//
// 		Vector3 pos = Vector3(children.x, children.y, parentalRelPos.z);
// 		drawRelLine(parentalRelPos, pos, color);
// 		drawRelLine(pos, children, color);
// 	}
//
// 	void preliminarilyDraw(const Vector3& partner1, const Vector3& p) const {
// 		drawRelLine(partner1, p);
// 	}
//
// 	bool isCollide(Ray ray, Vector3 partnerPos, Vector3 childPos) const {
// 		Vector3 pos = {childPos.x, childPos.y, partnerPos.z};
// 		if (checkRelationCollision(ray, partnerPos, pos)) {
// 			return true;
// 		}
//
// 		if (checkRelationCollision(ray, pos, childPos)) {
// 			return true;
// 		}
//
// 		return false;
// 	}
// };
//
//
// class TreeManager {
// public:
// 	TreeManager();
//
// 	void setUp(std::string configPath);
//
// 	void update();
// 	void draw();
// 	void saveData();
//
// 	void addPerson(Person person);
// 	void deletePerson(id_t id);
// 	void editPerson(Person person);
// 	void deletePartnerRelation(id_t id);
// 	void deleteParentalRelation(id_t id);
// 	id_t getFirstCollidedPerson(Ray ray);
// 	id_t getFirstCollidedPartnerRelation(Ray ray);
// 	id_t getFirstCollidedParentalRelation(Ray ray);
//
// 	void clearTakenObjects();
//
// 	std::string configPath;
//
// private:
// 	void setSelectedObject(Ray ray); 
// 	std::pair<Vector3, Vector3> getPartnerPositionsByRelation(PartnerRelation r);
// 	std::vector<id_t> getPartnerRelationsByPersonId(id_t personId);
// 	std::vector<id_t> getParentalRelationsByPartnerRelationId(id_t partnerRelationId);
// 	std::vector<id_t> getParentalRelationsByChildId(id_t partnerRelationId);
//
// 	std::map<id_t, Person> m_people;
// 	std::map<id_t, PartnerRelation> m_partnerRelations;
// 	std::map<id_t, ParentalRelation> m_parentalRelations;
//
// 	id_t m_selectedId;
// 	PartnerRelation m_currentPartnerRelation;
// 	ParentalRelation m_currentParentalRelation;
//
// 	id_t m_treeSelectedId;
// 	TreeObjectType m_treeSelectedType;
//
// 	std::set<std::pair<id_t, TreeObjectType>> taked;
// 	Vector3 takeOrgin;
//
// 	BoundingBox m_board;
// };
