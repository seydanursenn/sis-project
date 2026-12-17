cmake_minimum_required(VERSION 3.16)

project(StudentInformationSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_library(sis_core
    src/Database.cpp
    src/StudentRepository.cpp
    src/Validator.cpp
    src/Logger.cpp
)

target_include_directories(sis_core PUBLIC include)

target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)

target_compile_options(sis_core PRIVATE -Wall -Wextra)

add_executable(sis src/main.cpp)

target_link_libraries(sis PRIVATE sis_core)

target_compile_options(sis PRIVATE -Wall -Wextra)