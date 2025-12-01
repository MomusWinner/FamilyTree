#include "app/person_use_cases.h"
#include "base/action.h"
#include "contracts/user_interface.h"

PersonUseCases::PersonUseCases(IFamilyTreeRepository* rep, IUserInterface* ui) {
	m_rep = rep;
	m_ui = ui;
}

PersonUseCases::~PersonUseCases() {
	m_ui->onPersonCreated.remove(m_onCreateUserActionHandle);
}

void PersonUseCases::init() {
	// 	m_onCreateUserActionHandle = m_ui->onPersonCreated.add([this](CreatePersonData data, int i) -> void {
	// 	m_rep->addPerson(Person{.name = data.name});
	// 	m_ui->closeCreatePersonPanel();
	// });
}

void PersonUseCases::createPerson() {
	m_ui->openCreatePersonPanel();
	// m_ui->onPersonCreated.add([this](CreatePersonData data, ActionHandle h) -> void {
}

// void PersonUseCases::editPerson() {}

// void PersonUseCases::deletePerson() {
//
// }
