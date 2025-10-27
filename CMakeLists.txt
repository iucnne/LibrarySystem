cmake_minimum_required(VERSION 3.16)
project(LibraryManagementSystem VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)
enable_testing()

set(SRC_DIR ${PROJECT_SOURCE_DIR}/src)

file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
    ${SRC_DIR}/*.cpp
)

find_package(Curses REQUIRED)

add_executable(${PROJECT_NAME}
    ${SRC_FILES}
    main.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${SRC_DIR}
    ${PROJECT_SOURCE_DIR}/lib
    ${CURSES_INCLUDE_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE ${CURSES_LIBRARIES})

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin
)

include(CPack)
