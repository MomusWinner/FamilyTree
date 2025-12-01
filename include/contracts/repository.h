#pragma  once

#include "base/action.h"
#include "entites/models.h"
#include <optional>
#include <vector>

struct IFamilyTreeRepository {
	virtual void load(std::string configPath) = 0;
	virtual void save() = 0;
	virtual std::vector<Person> getPeople() = 0; 
	virtual std::vector<PartnerRelation> getPartnerRelations() = 0; 
	virtual std::vector<ParentalRelation> getParentalRelations() = 0; 

	virtual Person getPersonById(id_t id) = 0;
	virtual PartnerRelation getPartnerRelationById(id_t id) = 0;
	virtual ParentalRelation getParentalRelationById(id_t id) = 0;

	virtual std::optional<Person> createPerson(Person person) = 0;
	virtual std::optional<PartnerRelation> createPartnerRelation(PartnerRelation relation) = 0;
	virtual std::optional<ParentalRelation> createParentalRelation(ParentalRelation relation) = 0;

	virtual bool updatePerson(Person person) = 0;
	virtual bool updatePartnerRelation(PartnerRelation relation) = 0;
	virtual bool updateParentalRelation(ParentalRelation relation) = 0;

	virtual bool removePerson(id_t id) = 0;
	virtual bool removePartnerRelation(id_t id) = 0;
	virtual bool removeParentalRelation(id_t id) = 0;

	Action<Person> onCreatePerson;
	Action<Person> onUpdatePerson;
	Action<id_t> onRemovePerson;

	Action<PartnerRelation> onCreatePartnerRelation;
	Action<PartnerRelation> onUpdatePartnerRelation;
	Action<id_t> onRemovePartnerRelation;

	Action<ParentalRelation> onCreateParentalRelation;
	Action<ParentalRelation> onUpdateParentalRelation;
	Action<id_t> onRemoveParentalRelation;
};
