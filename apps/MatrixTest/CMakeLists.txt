if(NOT TARGET MatrixDLL)
    message(FATAL_ERROR "MatrixTest requires MatrixDLL target. Make sure libs/MatrixDLL is added before apps/MatrixTest")
endif()

add_executable(MatrixTest main.cpp)

target_link_libraries(MatrixTest PRIVATE MatrixDLL)

set_target_properties(MatrixTest PROPERTIES
        OUTPUT_NAME "MatrixTest"

        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

if(WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(TARGET MatrixTest POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E echo "Копирование MatrixDLL.dll..."
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:MatrixDLL>"
            "$<TARGET_FILE_DIR:MatrixTest>"
            COMMENT "Копирование DLL для MatrixTest"
            VERBATIM
    )
endif()

if (WIN32)
    add_custom_command(TARGET MatrixTest POST_BUILD
            # Вашу DLL библиотеки
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:MatrixDLL>"
            "$<TARGET_FILE_DIR:MatrixTest>"

            # Runtime MinGW
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "C:/Program Files/JetBrains/CLion 2025.3.1/bin/mingw/bin/libgcc_s_seh-1.dll"
            "$<TARGET_FILE_DIR:MatrixTest>"

            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "C:/Program Files/JetBrains/CLion 2025.3.1/bin/mingw/bin/libstdc++-6.dll"
            "$<TARGET_FILE_DIR:MatrixTest>"

            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "C:/Program Files/JetBrains/CLion 2025.3.1/bin/mingw/bin/libwinpthread-1.dll"
            "$<TARGET_FILE_DIR:MatrixTest>"
    )
endif()

message(STATUS "MatrixTest: Конфигурация завершена")
get_target_property(TEST_OUTPUT MatrixTest RUNTIME_OUTPUT_DIRECTORY)
message(STATUS "MatrixTest: Выходной файл будет в ${TEST_OUTPUT}/")