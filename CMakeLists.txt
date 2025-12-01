cmake_minimum_required(VERSION 3.16)
project(FamilyTree)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# set(CMAKE_EXPORT_COMPILE_COMMANDS_FILE ${CMAKE_SOURCE_DIR}/compile_commands.json)
#
# if (PROJECT_IS_TOP_LEVEL AND UNIX)
#     # Create symlink to compile_commands.json for IDE to pick it up
#     execute_process(
#         COMMAND ${CMAKE_COMMAND} -E create_symlink
#             ${CMAKE_BINARY_DIR}/compile_commands.json
#             ${CMAKE_CURRENT_SOURCE_DIR}/compile_commands.json
#     )

# set(CMAKE_UNITY_BUILD ON)


# Raylib
add_subdirectory(third_party/raylib)

# Imgui
add_subdirectory(third_party/imgui)

# # Raygui
# add_library(raygui INTERFACE)
# target_include_directories(raygui INTERFACE 
# 	${CMAKE_CURRENT_SOURCE_DIR}/third_party/raygui/src
# )

# RlImGui
add_library(rlImGui STATIC
	${CMAKE_CURRENT_SOURCE_DIR}/third_party/rlImGui/rlImGui.cpp
)
target_include_directories(rlImGui PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/third_party/rlImGui/
)
target_link_libraries(rlImGui PUBLIC raylib imgui)

# Nlohmann (Json)
add_library(nlohmann INTERFACE)
target_include_directories(nlohmann INTERFACE 
	${CMAKE_CURRENT_SOURCE_DIR}/third_party/nlohmann
)

set(ftree_src_dir ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(ftree_include_dir ${CMAKE_CURRENT_SOURCE_DIR}/include)

file(GLOB_RECURSE ftree_sources CONFIGURE_DEPENDS ${ftree_src_dir}/*.cpp)
file(GLOB_RECURSE ftree_headers CONFIGURE_DEPENDS ${ftree_include_dir}/*.h)

add_executable(
	${PROJECT_NAME}

	${ftree_sources}
	${ftree_headers}
)

# target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -g)

target_include_directories(${PROJECT_NAME} PRIVATE
	${ftree_include_dir}
)

target_link_libraries(${PROJECT_NAME} PRIVATE raylib rlImGui imgui nlohmann)
