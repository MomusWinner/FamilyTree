#include "repository/repository_json.h"
#include <cassert>
#include <iostream>
#include <fstream>
#include <optional>
#include "utils.h"

static void validatePerson(Person& person) {
	if (person.deathDate.has_value() && person.birthDate.has_value()) {
		std::tm birthTm = person.birthDate.value();
		std::tm deathTm = person.deathDate.value();
		std::time_t birthTime = std::mktime(&birthTm);
		std::time_t deathTime = std::mktime(&deathTm);

		if (deathTime < birthTime) {
			person.deathDate = std::nullopt;
		}
	}
}

std::string positionToString(Position position) {
	std::ostringstream oss;
	oss << std::fixed << std::setprecision(5);
	oss << position.x << ";" << position.y << ";" << position.z;
	return oss.str();
}

Position stringToPosition(const std::string& str) {
	std::stringstream ss(str);
	Position position;
	char delimiter;

	ss >> position.x >> delimiter 
	>> position.y >> delimiter 
	>> position.z;

	return position;
}

json personToJson(const Person &person) {
	json j;
	j["id"] = person.id;
	j["name"] = person.name;
	if (person.birthDate.has_value()) {
		j["birthDate"] = dateTimeToString(person.birthDate.value());
	} else {
		j["birthDate"] = "";
	}
	if (person.deathDate.has_value()) {
		j["deathDate"] = dateTimeToString(person.deathDate.value());
	} else {
		j["deathDate"] = "";
	}
	j["position"] = positionToString(person.position);

	return j;
}

Person personFromJson(const json j) {
	std::string birthDate = j["birthDate"];
	std::string deathDate = j["deathDate"];

	return {
		.id =  j["id"],
		.name =  j["name"],
		.birthDate = parseDateTime(birthDate.c_str()),
		.deathDate = parseDateTime(deathDate.c_str()),
		.position =  stringToPosition(j["position"]),
	};
}

json partnerRelationToJson(const PartnerRelation& partnerR) {
	json j;
	j["id"] = partnerR.id;
	j["position"] = positionToString(partnerR.position);
	j["partner_1_id"] = partnerR.partner1Id;
	j["partner_2_id"] = partnerR.partner2Id;

	return j;
}

PartnerRelation partnerRelationFromJson(const json j) {
	return {
		.id = j["id"],
		.position =  stringToPosition(j["position"]),
		.partner1Id = j["partner_1_id"],
		.partner2Id = j["partner_2_id"],
	};
}

json parentalRelationToJson(const ParentalRelation& parentalR) {
	json j;
	j["id"] = parentalR.id;
	j["position"] = positionToString(parentalR.position);
	j["partner_relation_id"] = parentalR.partnerRelationId;
	j["child_id"] = parentalR.childId;

	return j;
}

ParentalRelation parentalRelationFromJson(const json j) {
	return {
		.id = j["id"],
		.position =  stringToPosition(j["position"]),
		.partnerRelationId = j["partner_relation_id"],
		.childId = j["child_id"],
	};
}

void FamilyTreeRepositoryJson::load(std::string configPath) {
	m_configPath = configPath;

	std::ifstream file(m_configPath);
	json data = json::parse(file);
	json jUsers = data["users"];
	json jPartnerRelations = data["partner_relations"];
	json jParentalRelations = data["parental_relations"];

	for (auto& j : jUsers) {
		Person p = personFromJson(j);
		m_people[p.id] = p;

		if (p.id > m_maxPeopleId){
			m_maxPeopleId = p.id;
		}
	}

	for (auto& j : jPartnerRelations) {
		PartnerRelation r = partnerRelationFromJson(j);
		m_partnerRelations[r.id] = r;

		if (r.id > m_maxPartnerRelationId){
			m_maxPartnerRelationId = r.id;
		}
	}

	for (auto& j : jParentalRelations) {
		ParentalRelation r = parentalRelationFromJson(j);
		m_parentalRelations[r.id] = r;

		if (r.id > m_maxParentalRelationId){
			m_maxParentalRelationId = r.id;
		}
	}

	file.close();
}

void FamilyTreeRepositoryJson::save() {
	assert(m_configPath != "");

	json j;

	std::vector<json> jUsers;
	jUsers.reserve(m_people.size());

	std::vector<json> jPartnerRelations;
	jPartnerRelations.reserve(m_partnerRelations.size());

	std::vector<json> jParentalRelations;
	jParentalRelations.reserve(m_parentalRelations.size());

	for (auto const& [key, val] : m_people) {
		jUsers.push_back(personToJson(val));
	}

	for (auto const& [key, val] : m_partnerRelations) {
		jPartnerRelations.push_back(partnerRelationToJson(val));
	}

	for (auto const& [key, val] : m_parentalRelations) {
		jParentalRelations.push_back(parentalRelationToJson(val));
	}

	j["users"] = jUsers;
	j["partner_relations"] = jPartnerRelations;
	j["parental_relations"] = jParentalRelations;

	std::ofstream o(m_configPath);
	o << std::setw(2) << j << std::endl;
	o.close();
}

std::vector<Person> FamilyTreeRepositoryJson::getPeople() {
	std::vector<Person> res;
	for (auto& [_, person] : m_people)
			res.push_back(person);
	return res;
}

std::vector<PartnerRelation> FamilyTreeRepositoryJson::getPartnerRelations() {
	std::vector<PartnerRelation> res;
	for (auto& [_, rel] : m_partnerRelations)
			res.push_back(rel);
	return res;
}

std::vector<ParentalRelation> FamilyTreeRepositoryJson::getParentalRelations() {
	std::vector<ParentalRelation> res;
	for (auto& [_, rel] : m_parentalRelations)
			res.push_back(rel);
	return res;
}

Person FamilyTreeRepositoryJson::getPersonById(id_t id)  {
	return m_people[id];
}

PartnerRelation FamilyTreeRepositoryJson::getPartnerRelationById(id_t id) {
	return m_partnerRelations[id];
}

ParentalRelation FamilyTreeRepositoryJson::getParentalRelationById(id_t id) {
	return m_parentalRelations[id];
}

std::optional<Person> FamilyTreeRepositoryJson::createPerson(Person person) {
	validatePerson(person);

	++m_maxPeopleId;
	person.id = m_maxPeopleId;
	m_people[m_maxPeopleId] = person;
	onCreatePerson.invoke(person);

	return person;
}

std::optional<PartnerRelation> FamilyTreeRepositoryJson::createPartnerRelation(PartnerRelation rel) {
	for (auto [_, parentalRel] : m_partnerRelations) {
		if (parentalRel.partner1Id == rel.partner1Id && parentalRel.partner2Id == rel.partner2Id) {
			return std::nullopt;
		}
	}

	++m_maxPartnerRelationId;
	rel.id = m_maxPartnerRelationId;
	m_partnerRelations[m_maxPartnerRelationId] = rel;
	onCreatePartnerRelation.invoke(rel);

	return rel;
}

std::optional<ParentalRelation> FamilyTreeRepositoryJson::createParentalRelation(ParentalRelation rel) {
	for (auto [_, parentalRel] : m_parentalRelations) {
		if (parentalRel.partnerRelationId == rel.partnerRelationId && parentalRel.childId == rel.childId) {
			return std::nullopt;
		}
	}
	
	++m_maxParentalRelationId;
	rel.id = m_maxParentalRelationId;
	m_parentalRelations[m_maxParentalRelationId] = rel;
	onCreateParentalRelation.invoke(rel);

	return rel;
}

bool FamilyTreeRepositoryJson::updatePerson(Person person) {
	auto it = m_people.find(person.id);
	if (it != m_people.end()) {
		validatePerson(person);
		it->second = person;
		onUpdatePerson.invoke(person);
		return true;
	}

	return false;
}

bool FamilyTreeRepositoryJson::updatePartnerRelation(PartnerRelation rel) {
	auto it = m_partnerRelations.find(rel.id);
	if (it != m_partnerRelations.end()) {
		it->second = rel;
		onUpdatePartnerRelation.invoke(rel);
		return true;
	}

	return false;
}

bool FamilyTreeRepositoryJson::updateParentalRelation(ParentalRelation rel) {
	auto it = m_parentalRelations.find(rel.id);
	if (it != m_parentalRelations.end()) {
		it->second = rel;
		onUpdateParentalRelation.invoke(rel);
		return true;
	}

	return false;
}

bool FamilyTreeRepositoryJson::removePerson(id_t id) {
	if (m_people.erase(id) > 0) {
		for (const auto parentalRel : getParentalRelations()) {
			if (parentalRel.childId == id) {
				removeParentalRelation(parentalRel.id);
			}
		}
		for (const auto partnerRel : getPartnerRelations()) {
			if (partnerRel.partner1Id == id || partnerRel.partner2Id == id) {
				removePartnerRelation(partnerRel.id);
			}
		}

		onRemovePerson.invoke(id);
		return true;
	}

	return false;
}

bool FamilyTreeRepositoryJson::removePartnerRelation(id_t id) {
	if (m_partnerRelations.erase(id) > 0) {
		for (const auto parentalRel : getParentalRelations()) {
			if (parentalRel.partnerRelationId == id) {
				removeParentalRelation(parentalRel.id);
			}
		}

		onRemovePartnerRelation.invoke(id);
		return true;
	}

	return false;
}

bool FamilyTreeRepositoryJson::removeParentalRelation(id_t id) {
	if (m_parentalRelations.erase(id) > 0) {
		onRemoveParentalRelation.invoke(id);
		return true;
	}

	return false;
}
