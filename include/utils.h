#pragma once

#include "raylib.h"
#include "raymath.h"
#include <cassert>
#include <ctime>
#include <optional>
#include <string>

void DrawTextCodepoint3D(Font font, int codepoint, Vector3 position, float fontSize, bool backface, Color tint);
void DrawText3D(Font font, const char *text, Vector3 position, float fontSize, float fontSpacing, float lineSpacing, bool backface, Color tint);

bool CheckCollisionLineBox(Vector3 p0, Vector3 p1, BoundingBox box);
bool CheckCollisionPointBox(Vector3 p, BoundingBox box);

static std::optional<tm> parseDateTime(const char* datetimeString) {
	if (datetimeString == nullptr) {
		return std::nullopt;
	}

	struct tm tmStruct;
	if (strptime(datetimeString, "%Y-%m-%d", &tmStruct) == nullptr) {
		return std::nullopt;
	}
	return tmStruct;
}

static std::string dateTimeToString(tm time) {
	char buffer[90];
	strftime(buffer, sizeof(buffer), "%Y-%m-%d", &time);
	return buffer;
}

static int calculateAge(const std::tm& birthDate, const std::tm& deathDate) {
	int age = deathDate.tm_year - birthDate.tm_year;
	
	// Check if birthday hasn't occurred yet in the death year
	if (deathDate.tm_mon < birthDate.tm_mon || 
		(deathDate.tm_mon == birthDate.tm_mon && deathDate.tm_mday < birthDate.tm_mday)) {
		age--;
	}
	
	return age;
}

inline std::string v_to_string(Vector3 v) {
    return "Vector3: " + std::to_string(v.x) + " | " + std::to_string(v.y) + " | " + std::to_string(v.z) + "";
}

inline void copyStringToCstring(std::string string, char *cstring, size_t cstringSize) {
	assert(string.size() - 1 < cstringSize);
	std::copy(string.begin(), string.end(), cstring);
	cstring[string.size()] = '\0';
}

static Vector3 projection(Vector3 a, Vector3 b, Vector3 p) {
	Vector3 ab = b - a;
	Vector3 ap = p - a;

	return a + ab * Vector3DotProduct(ap, ab) / Vector3DotProduct(ab, ab);
}
