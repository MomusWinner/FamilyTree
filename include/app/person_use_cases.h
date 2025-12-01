#include "base/action.h"
#include "contracts/user_interface.h"
#include "contracts/repository.h"
#include "entites/models.h"

class PersonUseCases  {
public:
	PersonUseCases(IFamilyTreeRepository* rep, IUserInterface* ui);
	~PersonUseCases();
	void init();
	void createPerson();
	void movePerson(id_t id, Position position);
	void deletePerson(id_t id);

private:
	IFamilyTreeRepository* m_rep;
	IUserInterface* m_ui;
	ActionHandle m_onCreateUserActionHandle;
};
