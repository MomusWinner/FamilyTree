#pragma once

#include <ctime>
#include <optional>
#include <string>

using id_t = unsigned int;
constexpr id_t BAD_ID = ~0U;

struct Position {
	float x;
	float y;
	float z;
};

struct Person {
	id_t id = BAD_ID;
	std::string name;
	std::optional<tm> birthDate;
	std::optional<tm> deathDate;
	Position position = {0 , 0, 0};
};

struct PartnerRelation {
	id_t id = BAD_ID;
	Position position = {0 , 0, 0};
	id_t partner1Id = BAD_ID;
	id_t partner2Id = BAD_ID;
};

struct ParentalRelation {
	id_t id = BAD_ID;
	Position position = {0, 0, 0};
	id_t partnerRelationId = BAD_ID;
	id_t childId = BAD_ID;
};

