set(MATRIXDLL_SOURCES
        Matrix.cpp
)

set(MATRIXDLL_HEADERS
        Matrix.h
)

if(BUILD_SHARED_LIBS)
    add_library(MatrixDLL SHARED ${MATRIXDLL_SOURCES})
    message(STATUS "MatrixDLL: SHARED библиотеки")
else()
    add_library(MatrixDLL STATIC ${MATRIXDLL_SOURCES})
    message(STATUS "MatrixDLL: STATIC библиотеки")
endif()

target_include_directories(MatrixDLL
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

set_target_properties(MatrixDLL PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    DEBUG_POSTFIX "-d"
    DESCRIPTION "Библиотека для работы с матрицами"
)

target_compile_features(MatrixDLL PUBLIC cxx_std_20)

if(MSVC)
    target_compile_options(MatrixDLL PRIVATE /W4 /WX)
else()
    target_compile_options(MatrixDLL PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

target_compile_definitions(MatrixDLL
        PRIVATE
        MATRIXDLL_EXPORTS
        PUBLIC
        MATRIXDLL_VERSION_MAJOR=1
        MATRIXDLL_VERSION_MINOR=0
        MATRIXDLL_VERSION_PATCH=0
)

install(TARGETS MatrixDLL
    EXPORT MatrixDLLTargets
    RUNTIME DESTINATION bin      # .dll, .exe
    LIBRARY DESTINATION lib      # .so, .dylib
    ARCHIVE DESTINATION lib      # .lib, .a
    INCLUDES DESTINATION include
)

install(FILES ${MATRIXDLL_HEADERS} DESTINATION include/MatrixDLL)

export(TARGETS MatrixDLL
    FILE "${CMAKE_CURRENT_BINARY_DIR}/MatrixDLLTargets.cmake"
)

message(STATUS "MatrixDLL: Конфигурация завершена")