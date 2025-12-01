#pragma once

#include "contracts/repository.h"
#include "json.hpp"

using json = nlohmann::json;

json personToJson(const Person& person);
Person personFromJson(const json j);

json partnerRelationToJson(const PartnerRelation& partnerR);
PartnerRelation partnerRelationFromJson(const json j);

json parentalRelationToJson(const ParentalRelation& parentalR);
ParentalRelation parentalRelationFromJson(const json j);

class FamilyTreeRepositoryJson : public IFamilyTreeRepository {
public:
	void load(std::string configPath) override;
	void save() override;

	std::vector<Person> getPeople() override; 
	std::vector<PartnerRelation> getPartnerRelations() override; 
	std::vector<ParentalRelation> getParentalRelations() override;

	Person getPersonById(id_t id) override;
	PartnerRelation getPartnerRelationById(id_t id) override;
	ParentalRelation getParentalRelationById(id_t id) override;

	std::optional<Person> createPerson(Person person) override;
	std::optional<PartnerRelation> createPartnerRelation(PartnerRelation relation) override;
	std::optional<ParentalRelation> createParentalRelation(ParentalRelation relation) override;

	bool updatePerson(Person person) override;
	bool updatePartnerRelation(PartnerRelation relation) override;
	bool updateParentalRelation(ParentalRelation relation) override;

	bool removePerson(id_t id) override;
	bool removePartnerRelation(id_t id) override;
	bool removeParentalRelation(id_t id) override;

private:
	std::string m_configPath;
	std::map<id_t, Person> m_people;
	std::map<id_t, PartnerRelation> m_partnerRelations;
	std::map<id_t, ParentalRelation> m_parentalRelations;
	id_t m_maxPeopleId;
	id_t m_maxPartnerRelationId;
	id_t m_maxParentalRelationId;
};
