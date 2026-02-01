cmake_minimum_required(VERSION 4.0)

project(MatrixWorkspace
        VERSION 1.0.0
        DESCRIPTION "Мультипроект, для работы с матрицами"
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Собирать тестовые приложения" ON)
option(BUILD_SHARED_LIBS "Собирать библиотеки как SHARED" ON)

if(WIN32)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
elseif(UNIX AND NOT APPLE)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

add_subdirectory(libs/MatrixDLL)

if(BUILD_TESTS)
    message(STATUS "Включена сборка тестов")
    add_subdirectory(apps/MatrixTest)
else()
    message(STATUS "Сборка тестов отключена")
endif()

add_custom_target(clean-all
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}
        COMMENT "Удаление всей папки сборки"
)

message(STATUS "")
message(STATUS "=========================================")
message(STATUS "  MatrixWorkspace Configuration Summary")
message(STATUS "=========================================")
message(STATUS "Project:       ${PROJECT_NAME}")
message(STATUS "Version:       ${PROJECT_VERSION}")
message(STATUS "Build type:    ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard:  ${CMAKE_CXX_STANDARD}")
message(STATUS "")
message(STATUS "Options:")
message(STATUS "  BUILD_TESTS:      ${BUILD_TESTS}")
message(STATUS "  BUILD_SHARED_LIBS: ${BUILD_SHARED_LIBS}")
message(STATUS "=========================================")