// #include "tree_manager.h"
// #include "game_state.h"
// #include "raylib.h"
// #include "raymath.h"
// #include "game_state.h"
// #include "rlgl.h"
// #include <cassert>
// #include <fstream>
// #include <iostream>
// #include <string>
// #include <utility>
// #include <vector>
// #include "json.hpp"
// #include "utils.h"
// using json = nlohmann::json;
//
// template<typename T>
// static id_t getNewId(std::map<id_t, T> m);
//
// TreeManager::TreeManager() {
// 	m_selectedId = BAD_ID;
// 	m_currentPartnerRelation = PartnerRelation{};
//
// 	m_board = BoundingBox{Vector3{-MAXFLOAT, -1, -MAXFLOAT}, Vector3{MAXFLOAT, 0, MAXFLOAT}};
// }
//
// void TreeManager::setUp(std::string configPath) {
// 	this->configPath = configPath;
//
// 	std::ifstream file(configPath);
// 	json data = json::parse(file);
// 	json jUsers = data["users"];
// 	json jPartnerRelations = data["partner_relations"];
// 	json jParentalRelations = data["parental_relations"];
//
// 	for (auto& j : jUsers) {
// 		Person p = Person::from_json(j);
// 		m_people[p.id] = p;
// 	}
//
// 	for (auto& j : jPartnerRelations) {
// 		PartnerRelation r = PartnerRelation::from_json(j);
// 		m_partnerRelations[r.id] = PartnerRelation::from_json(j);
// 	}
//
// 	for (auto& j : jParentalRelations) {
// 		ParentalRelation r = ParentalRelation::from_json(j);
// 		m_parentalRelations[r.id] = r;
// 	}
//
// 	file.close();
// }
//
// void TreeManager::update() {
// 	Ray ray = GameState::getInstance().cameraController->getScreenToWorldRay();
// 	RayCollision collison = GetRayCollisionBox(ray, m_board);
//
// 	setSelectedObject(ray);
//
// 	if (IsMouseButtonPressed(0)) {
// 		if (!IsKeyDown(KEY_LEFT_SHIFT)) {
// 			clearTakenObjects();
// 		}
// 		if (m_treeSelectedType != TreeObjectType::None) {
// 			takeOrgin = collison.point;
// 			taked.insert(std::pair(m_treeSelectedId, m_treeSelectedType));
// 		}
// 		else if (m_treeSelectedType == TreeObjectType::None) {
// 			clearTakenObjects();
// 		}
//
// 		if (m_treeSelectedType != TreeObjectType::None) {
// 			if (m_currentParentalRelation.id != BAD_ID) {
// 				m_currentParentalRelation.childId = m_treeSelectedId;
// 				m_parentalRelations[m_currentParentalRelation.id] = m_currentParentalRelation;
// 				m_currentParentalRelation = {};
// 			}
// 			else if (m_currentPartnerRelation.id != BAD_ID) {
// 				m_currentPartnerRelation.partner2Id = m_treeSelectedId;
// 				m_partnerRelations[m_currentPartnerRelation.id] = m_currentPartnerRelation;
// 				m_currentPartnerRelation = {};
// 			}
// 		} else {
// 				m_currentParentalRelation = {};
// 				m_currentPartnerRelation = {};
// 		}
// 	}
//
// 	if (IsMouseButtonDown(0)) {
// 		if (takeOrgin != BAD_VECTOR3) {
// 			Vector3 translate = collison.point - takeOrgin;
// 			for (auto const& [id, type] : taked){
// 				if (type == TreeObjectType::Person) {
// 					m_people[id].position += translate;
// 				}
// 				else if (type == TreeObjectType::PartnerRelation) {
// 					m_partnerRelations[id].position += translate;
// 				}
// 			}
// 			takeOrgin = collison.point;
// 		}
// 		else if (taked.size() > 0) {
// 			takeOrgin = collison.point;
// 		}
// 	}
//
// 	if (IsKeyDown(KEY_E)) { // Edit
// 		if (m_treeSelectedType == TreeObjectType::Person) {
// 			// GameState::getInstance().ui->openEditPersonPanel(m_people[m_treeSelectedId]); // TODO:
// 		}
// 	}
//
// 	// TODO:
// 	if (IsKeyDown(KEY_R)) { // Relation
// 		id_t id = getFirstCollidedPerson(ray);
// 		if (id != BAD_ID) {
// 			m_currentPartnerRelation = {
// 				.id = getNewId(m_partnerRelations),
// 				.position = { 0, 0, 0},
// 				.partner1Id = id,
// 				.partner2Id = BAD_ID
// 			};
// 		}
// 		else {
// 			id_t rel_id = getFirstCollidedPartnerRelation(ray);
// 			if (rel_id != BAD_ID) {
// 				m_currentParentalRelation = {
// 					.id = getNewId(m_parentalRelations),
// 					.partnerRelationId = rel_id,
// 					.childId = BAD_ID,
// 				};
// 			}
// 		}
// 	}
// 	m_currentPartnerRelation.position = collison.point;
// 	m_currentParentalRelation.position = collison.point;
//
// 	if (IsKeyDown(KEY_K)) { // Kill
// 		for (auto const& [id, type] : taked) { // TODO:
// 			if (type == TreeObjectType::Person) {
// 				deletePerson(id);
// 			} else if (type == TreeObjectType::PartnerRelation) {
// 				deletePartnerRelation(id);
// 			} else if (type == TreeObjectType::ParentalRelation) {
// 				deleteParentalRelation(id);
// 			}
// 		}
// 	}
//
// 	for (auto& [key, val] : m_partnerRelations) {
// 		const Person& p1 = m_people[val.partner1Id];
// 		const Person& p2 = m_people[val.partner2Id];
// 		val.update(p1.position, p2.position);
// 	}
// }
//
// void TreeManager::draw() {
// 	for (auto const& [key, val] : this->m_people) {
// 		val.draw(GameState::getInstance().resources.font, taked.contains(std::pair(val.id, TreeObjectType::Person)));
// 	}
//
// 	if (m_currentPartnerRelation.id != BAD_ID) {
// 		assert(m_currentPartnerRelation.partner1Id != BAD_ID);
// 		Person partner1 = m_people[m_currentPartnerRelation.partner1Id];
// 		m_currentPartnerRelation.preliminarilyDraw(partner1.position, m_currentPartnerRelation.position);
// 	}
//
// 	for (auto const& [key, val] : this->m_partnerRelations) {
// 		const Person& p1 = m_people[val.partner1Id];
// 		const Person& p2 = m_people[val.partner2Id];
// 		val.draw(p1.position, p2.position, taked.contains(std::pair(key, TreeObjectType::PartnerRelation)));
// 	}
//
// 	if (m_currentParentalRelation.id != BAD_ID) {
// 		PartnerRelation r = m_partnerRelations[m_currentParentalRelation.partnerRelationId];
// 		DrawCylinderEx(r.position, m_currentParentalRelation.position, RELATION_LINE_WIDTH, RELATION_LINE_WIDTH, 15, RED);
// 	}
//
// 	for (auto const& [key, val] : this->m_parentalRelations) {
// 		val.draw(m_partnerRelations[val.partnerRelationId].position, m_people[val.childId].position, taked.contains(std::pair(key, TreeObjectType::ParentalRelation)));
// 	}
//
// 	// Debug
// 	for (auto const& [key, val] : m_partnerRelations) {
// 		Vector3 person1 = m_people[val.partner1Id].position; 
// 		Vector3 person2 = m_people[val.partner2Id].position; 
//
// 		Vector3 cross = Vector3CrossProduct(
// 			Vector3CrossProduct(person1, person2),
// 			person2 - person1
// 		);
//
// 		cross = Vector3Normalize(cross);
//
// 		Vector3 p1 = person1 + cross * (RELATION_COLLISION_LINE_WIDTH / 2);
// 		Vector3 p2 = person1 - cross * (RELATION_COLLISION_LINE_WIDTH / 2);
// 		Vector3 p3 = person2 + cross * (RELATION_COLLISION_LINE_WIDTH / 2);
// 		Vector3 p4 = person2 - cross * (RELATION_COLLISION_LINE_WIDTH / 2);
//
// 		DrawLine3D(p1, p3, BLACK);
// 		DrawLine3D(p2, p4, BLACK);
// 	}
// }
//
// void TreeManager::saveData() {
// 	json j;
//
// 	std::vector<json> jUsers;
// 	jUsers.reserve(m_people.size());
//
// 	std::vector<json> jPartnerRelations;
// 	jPartnerRelations.reserve(m_partnerRelations.size());
//
// 	std::vector<json> jParentalRelations;
// 	jParentalRelations.reserve(m_parentalRelations.size());
//
// 	for (auto const& [key, val] : m_people) {
// 		jUsers.push_back(val.to_json());
// 	}
//
// 	for (auto const& [key, val] : m_partnerRelations) {
// 		jPartnerRelations.push_back(val.to_json());
// 	}
//
// 	for (auto const& [key, val] : m_parentalRelations) {
// 		jParentalRelations.push_back(val.to_json());
// 	}
//
// 	j["users"] = jUsers;
// 	j["partner_relations"] = jPartnerRelations;
// 	j["parental_relations"] = jParentalRelations;
//
// 	std::ofstream o(configPath);
// 	o << std::setw(2) << j << std::endl;
// 	o.close();
// }
//
// void TreeManager::addPerson(Person person) {
// 	person.id = getNewId(m_people);
//
// 	Ray ray = GameState::getInstance().cameraController->getScreenToWorldRay();
// 	RayCollision collison = GetRayCollisionBox(ray, m_board);
// 	assert(collison.hit);
// 	person.position = collison.point;
//
// 	m_people[person.id] = person;
//
// 	TraceLog(LOG_INFO, "Add new Person");
// }
//
// void TreeManager::deletePerson(id_t id) {
// 	assert(id != BAD_ID);
//
// 	auto partnerRelationIds = getPartnerRelationsByPersonId(id);
// 	for (auto const& partnerRelId : partnerRelationIds) {
// 		auto parentalRelIds = getParentalRelationsByPartnerRelationId(partnerRelId);
// 		for (auto const& parentalRelId : parentalRelIds) {
// 			m_parentalRelations.erase(parentalRelId);
// 		}
// 		m_partnerRelations.erase(partnerRelId);
// 	}
//
// 	auto parentalReltionIds = getParentalRelationsByChildId(id);
// 	for (auto const& parentalRelId : parentalReltionIds) {
// 			m_parentalRelations.erase(parentalRelId);
// 	}
//
// 	m_people.erase(id);
// }
//
// void TreeManager::editPerson(Person person) {
// 	m_people[person.id] = person;
// }
//
// void TreeManager::deletePartnerRelation(id_t id) {
// 	assert(id != BAD_ID);
//
// 	auto parentalRelIds = getParentalRelationsByPartnerRelationId(id);
// 	for (auto const& parentalRelId : parentalRelIds) {
// 		m_parentalRelations.erase(parentalRelId);
// 	}
// 	m_partnerRelations.erase(id);
// }
//
// void TreeManager::deleteParentalRelation(id_t id) {
// 	assert(id != BAD_ID);
//
// 	m_parentalRelations.erase(id);
// }
//
// id_t TreeManager::getFirstCollidedPerson(Ray ray) {
// 	for (auto const& [key, val] : m_people) {
// 		RayCollision personCollision = GetRayCollisionBox(ray, BoundingBox{
// 			Vector3{val.position.x - PERSON_WIDTH_HALF, val.position.y - PERSON_HEIGHT_HALF, val.position.z - PERSON_LENGTH_HALF},
// 			Vector3{val.position.x + PERSON_WIDTH_HALF, val.position.y + PERSON_HEIGHT_HALF, val.position.z + PERSON_LENGTH_HALF}}
// 		);
//
// 		if (personCollision.hit == true) {
// 			return val.id;
// 		}
// 	}
//
// 	return BAD_ID;
// }
//
// id_t TreeManager::getFirstCollidedPartnerRelation(Ray ray) {
// 	for (auto const& [key, val] : m_partnerRelations) {
// 		RayCollision collision = GetRayCollisionSphere(ray, val.position, RELATION_POINT_RADIUS);
//
// 		if (collision.hit == true) {
// 			return val.id;
// 		}
// 	}
//
// 	return BAD_ID;
// }
//
// // Returns the ID of the parent relationship first, and then the ID of the child.
// id_t TreeManager::getFirstCollidedParentalRelation(Ray ray) {
// 	for (auto const& [key, val] : m_parentalRelations) {
// 		auto [par1, par2] = getPartnerPositionsByRelation(m_partnerRelations[val.partnerRelationId]);
// 		Vector3 partnerRelPos = par1 - (par1 - par2) / 2;
//
// 		Vector3 childrenPos = m_people[val.childId].position;
//
// 		Vector3 cross = Vector3CrossProduct(
// 			Vector3CrossProduct(partnerRelPos, childrenPos),
// 			childrenPos - partnerRelPos
// 		);
// 		cross = Vector3Normalize(cross);
//
// 		Vector3 p1 = partnerRelPos + cross * (RELATION_COLLISION_LINE_WIDTH / 2);
// 		Vector3 p2 = partnerRelPos - cross * (RELATION_COLLISION_LINE_WIDTH / 2);
// 		Vector3 p3 = childrenPos + cross * (RELATION_COLLISION_LINE_WIDTH / 2);
// 		Vector3 p4 = childrenPos - cross * (RELATION_COLLISION_LINE_WIDTH / 2);
//
// 		RayCollision collision = GetRayCollisionQuad(ray, p1, p2, p3, p4);
//
// 		if (collision.hit == true) {
// 			return key;
// 		}
// 	}
//
// 	return BAD_ID;
// }
//
// template<typename T>
// static id_t getNewId(std::map<id_t, T> m) {
// 	if (m.empty()) {
// 		return 0;
// 	}
//
// 	auto highest = m.rbegin();
//
// 	return highest->first + 1;
// }
//
// std::pair<Vector3, Vector3> TreeManager::getPartnerPositionsByRelation(PartnerRelation r) {
// 	return std::pair(m_people[r.partner1Id].position, m_people[r.partner2Id].position);
// }
//
// std::vector<id_t> TreeManager::getPartnerRelationsByPersonId(id_t personId) {
// 	std::vector<id_t> relations;
// 	for (auto const& [rId, r] : m_partnerRelations) {
// 		if (r.partner1Id == personId || r.partner2Id == personId) {
// 			relations.push_back(rId);
// 		}
// 	}
//
// 	return relations;
// }
//
// std::vector<id_t> TreeManager::getParentalRelationsByPartnerRelationId(id_t partnerRelationId) {
// 	std::vector<id_t> relations;
// 	for (auto const& [rId, r] : m_parentalRelations) {
// 		if (r.partnerRelationId == partnerRelationId) {
// 			relations.push_back(rId);
// 		}
// 	}
//
// 	return relations;
// }
//
// std::vector<id_t> TreeManager::getParentalRelationsByChildId(id_t childId) {
// 	std::vector<id_t> relations;
// 	for (auto const& [rId, r] : m_parentalRelations) {
// 		if (r.childId == childId) {
// 			relations.push_back(rId);
// 		}
// 	}
//
// 	return relations;
// }
//
// void TreeManager::setSelectedObject(Ray ray) {
// 	id_t id = getFirstCollidedPerson(ray);
// 	if (id != BAD_ID) {
// 		m_treeSelectedId = id;
// 		m_treeSelectedType = TreeObjectType::Person;
// 		return;
// 	}
//
// 	id = getFirstCollidedPartnerRelation(ray);
// 	if (id != BAD_ID) {
// 		m_treeSelectedId = id;
// 		m_treeSelectedType = TreeObjectType::PartnerRelation;
// 		return;
// 	}
//
// 	id = getFirstCollidedParentalRelation(ray);
// 	if (id != BAD_ID) {
// 		m_treeSelectedId = id;
// 		m_treeSelectedType = TreeObjectType::ParentalRelation;
// 		return;
// 	}
//
// 	id = BAD_ID;
// 	m_treeSelectedType = TreeObjectType::None;
// }
//
// void TreeManager::clearTakenObjects() {
// 	taked.clear();
// 	takeOrgin = BAD_VECTOR3;
// }
