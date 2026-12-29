# CMakeList.txt : CMake project for Shooter_Raylib, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 4.0)
project(Shooter_Raylib)

set(CXX_STANDARD 20)
set(CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#Debugging
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O0")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0")

# Raylib options
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE) # global CMake switch
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)    # don’t pull Raylib’s example builds

set(DOUBLE_PRECISION OFF)
set(CROSS_PLATFORM_DETERMINISTIC ON)
set(CPP_RTTI_ENABLED OFF)
set(OBJECT_LAYER_BITS 16)

# Remove Warnings as Errors for Windows (C++ 17 can eat my ass)
if(MSVC)
	add_compile_options(/wd4865)
	set(FLAGS_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
	# Set runtime library
	if (USE_STATIC_MSVC_RUNTIME_LIBRARY)
		set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	endif()
endif()

include(FetchContent)

FetchContent_Declare(
	raylib
	GIT_REPOSITORY https://github.com/raysan5/raylib.git
	GIT_TAG 5.5
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(
		box3d
		GIT_REPOSITORY "https://github.com/erincatto/box3d.git"
		GIT_TAG main
)
FetchContent_MakeAvailable(box3d)

FetchContent_Declare(
		box2d
		GIT_REPOSITORY "https://github.com/erincatto/box2d.git"
		GIT_TAG main
)
FetchContent_MakeAvailable(box2d)

file(GLOB_RECURSE SHOOTER_SOURCES
	"Source/*.cpp"
	"Source/*.h"
)

# Add source to this project's executable.
add_executable (Shooter_Raylib ${SHOOTER_SOURCES})

# Mirror folder structure
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/Source" PREFIX "Source" FILES ${SHOOTER_SOURCES})

set_target_properties(Shooter_Raylib PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Game"
	WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Game"
)

set(CMAKE_CROSSCONFIG_DEFAULT_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Game")
set(CMAKE_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Game")

set(ASSET_DIR "${CMAKE_SOURCE_DIR}/Game")

add_custom_command(TARGET Shooter_Raylib POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${ASSET_DIR}"
		"$<TARGET_FILE_DIR:Shooter_Raylib>/Game"
)

target_include_directories(Shooter_Raylib PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/Source
		${CMAKE_SOURCE_DIR}/ThirdParty/rapidjson/include
		${box3d_SOURCE_DIR}/..
		${box2d_SOURCE_DIR}/..
)

target_link_libraries(Shooter_Raylib PRIVATE
	raylib
	box3d
	box2d
)

target_compile_features(Shooter_Raylib PUBLIC cxx_std_20)

# TODO: Add tests and install targets if needed.
