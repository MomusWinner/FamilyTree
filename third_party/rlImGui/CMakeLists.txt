cmake_minimum_required(VERSION 3.16)

# Raylib
add_subdirectory("../raylib")

# Imgui
add_subdirectory("../imgui")

# ImGui library
add_library(rlImGui STATIC
	rlImGui.cpp
)

target_include_directories(rlImGui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(rlImGui PRIVATE raylib imgui)
