cmake_minimum_required(VERSION 3.13)

project(savant_db)

option(SAVANT_DB_NO_TESTS "Do not build test modules." OFF)

enable_testing()

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/_bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/_bin)
if (NOT WIN32)
	set(CMAKE_CXX_STANDARD 11)
endif()

add_library(savant_db INTERFACE)
target_include_directories(savant_db INTERFACE .)
target_compile_options(savant_db INTERFACE $<$<CXX_COMPILER_ID:MSVC>:/bigobj>)

if (NOT SAVANT_DB_NO_TESTS)
	if (NOT TARGET strmd)
		set(STRMD_NO_TESTS ON)
		add_subdirectory(libraries/strmd)
	endif()
	if (NOT TARGET utee)
		set(UTEE_NO_TESTS ON)
		add_subdirectory(libraries/utee)
	endif()
	add_subdirectory(tests)
	add_utee_test(savant_db.tests)
endif()
