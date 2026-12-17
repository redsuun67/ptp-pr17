cmake_minimum_required(VERSION 3.16)
project(FileSizeModule VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Статическая библиотека из исходников
add_library(core_module STATIC src/FileSize.cpp)
target_include_directories(core_module PUBLIC include)

# Включение тестирования
enable_testing()

# Исполняемый файл с тестами
add_executable(unit_tests tests/test_module.cpp)
target_link_libraries(unit_tests PRIVATE core_module)

# Регистрация тестов в CTest
add_test(NAME BasicFunctionalityTest COMMAND unit_tests basic)
add_test(NAME BoundaryConditionsTest COMMAND unit_tests boundary)
add_test(NAME ErrorHandlingTest COMMAND unit_tests errors)
