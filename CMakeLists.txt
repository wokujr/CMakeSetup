cmake_minimum_required(VERSION 3.13)

project(Game1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

#Set ON when ship the game / share the game.
set(PRODUCTION_BUILD OFF CACHE BOOL "Make this a production build" FORCE)

if(MSVC)
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Release>:Release>")
	add_compile_options(/arch:AVX2) #make sure SIMD optimizations take place
else()
	add_link_options(-static-libstdc++ -static-libgcc)

	add_compile_options(-mavx2 -mfma)
endif()

#make sure Raylib is built as static lib
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build raylibs as static libraries" FORCE)


#add raylib and imgui
add_subdirectory(thirdparty/raylib-6.0)
add_subdirectory(thirdparty/imgui-docking)
add_subdirectory(thirdparty/rlimgui)

file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS 
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)

add_executable(${PROJECT_NAME} "${MY_SOURCES}")

set_property(TARGET "${CMAKE_PROJECT_NAME}" PROPERTY CXX_STANDARD 17)


if(PRODUCTION_BUILD)
	#setup ASSETS_PATH macro to in the root folder of .exe
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCE_PATH="./resources")

	#remove the option debug assertion
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC PRODUCTION_BUILD=1)
else()
	#this during development to get the ASSETS_PATH macro
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources")
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC PRODUCTION_BUILD=0)
endif()

target_sources("${CMAKE_PROJECT_NAME}" PRIVATE "${MY_SOURCES}")


#Tell compiler to not create console on production
if(MSVC) #VC compiler
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC _CRT_SECURE_NO_WARNINGS)

	if(PRODUCTION_BUILD)
		#remove console with this line
		set_target_properties("${CMAKE_PROJECT_NAME}"
		PROPERTIES LINK_FLAGS "/SUBSYSYEM:WINDOWS /ENTRY:mainCRTStartup")
	endif()

elseif(MINGW)
	if(PRODUCTION_BUILD)
		#remove console under MINGW
		target_link_options("${CMAKE_PROJECT_NAME}" PRIVATE -mwindows)
	endif()

elseif(APPLE OR UNIX)
	if(PRODUCTION_BUILD)
		target_link_options("${CMAKE_PROJECT_NAME}" PRIVATE -s)
	endif()

endif()

target_include_directories("${CMAKE_PROJECT_NAME}" PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/gameLayer")
target_include_directories("${CMAKE_PROJECT_NAME}" PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/platform")

target_link_libraries("${CMAKE_PROJECT_NAME}" PRIVATE raylib_static imgui rlimgui)