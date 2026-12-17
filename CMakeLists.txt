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
# Automated tests
include(CTest)

if(BUILD_TESTING)
    foreach(test_name
        connection
        add_student
        list_students
        find_student
        update_student
        delete_student
        validator
        logger
    )
        add_executable(test_${test_name}
            tests/test_${test_name}.cpp
        )
        target_link_libraries(test_${test_name} PRIVATE sis_core)
        add_test(NAME ${test_name} COMMAND test_${test_name})
        set_tests_properties(${test_name} PROPERTIES
            RUN_SERIAL TRUE
            TIMEOUT 30
        )
    endforeach()

    add_test(
        NAME connection_failure
        COMMAND ${CMAKE_COMMAND} -E env
            PGHOST=127.0.0.1
            PGPORT=1
            PGCONNECT_TIMEOUT=3
            $<TARGET_FILE:test_connection>
    )

    set_tests_properties(connection_failure PROPERTIES
        WILL_FAIL TRUE
        TIMEOUT 10
    )
endif()
