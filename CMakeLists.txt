cmake_minimum_required(VERSION 3.20)

project(Visualiser LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
	CLI11
	GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
	GIT_TAG v2.4.2
)
FetchContent_MakeAvailable(CLI11)

add_executable(visualiser
	src/main.cpp
	src/stb_impl.cpp
    src/patcher.cpp
)

target_include_directories(visualiser PRIVATE
	include
	third_party
)

target_link_libraries(visualiser PRIVATE CLI11::CLI11)