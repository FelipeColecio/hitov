cmake_minimum_required(VERSION 3.15)

project(HitoIV VERSION 1.0.0 LANGUAGES CXX
    DESCRIPTION "Simulador ECU's automotrices para Hito V ATA")

# C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# no extensiones de compiladores
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_FIND_DEBUG_MODE ON)
include(FetchContent)

### FTXUI(https://github.com/ArthurSonzogni/ftxui-starter/blob/52af91f09891444e86f3974cb8d6e195d3e10653/CMakeLists.txt#L13)
# try to use distro's ftxui
find_package(ftxui)
if (NOT ftxui_FOUND)
    # fallback to FetchContent
    set(FETCHCONTENT_UPDATES_DISCONNECTED ON)
    set(FETCHCONTENT_QUIET OFF)
    FetchContent_Declare(ftxui
        GIT_REPOSITORY https://github.com/arthursonzogni/ftxui.git
        GIT_TAG        v7.0.3
        GIT_PROGRESS   TRUE
        GIT_SHALLOW    TRUE
        EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(ftxui)
endif()
###
add_library(core_app
    src/app/vehicleSimulator/vehicleSimulator.cpp
    src/app/vehicleSimulator/sensor.cpp
    src/app/ecu/ecuGateway.cpp
    src/app/ecu/ecuControl.cpp
    src/app/persistency/dataLogger.cpp
    src/app/display/dashboard.cpp
    tools/keyboard/KB_Detection.cpp)

target_link_libraries(core_app PUBLIC
    ftxui::screen
    ftxui::dom
    ftxui::component)

# headers
target_include_directories(core_app PUBLIC 
    ${PROJECT_SOURCE_DIR}/src/app/vehicleSimulator
    ${PROJECT_SOURCE_DIR}/src/app/ecu 
    ${PROJECT_SOURCE_DIR}/src/app/persistency
    ${PROJECT_SOURCE_DIR}/src/app/display
    ${PROJECT_SOURCE_DIR}/tools/crc
    ${PROJECT_SOURCE_DIR}/tools/keyboard
    ${PROJECT_SOURCE_DIR}/tools/scaling)

if(MSVC)
    target_compile_options(core_app PRIVATE /W4)
else()
    target_compile_options(core_app PRIVATE -Wall -Wextra -Wpedantic)
endif()

# executable target source files
add_executable(hito_v_bin src/app/main/main.cpp)

# linkear ftxui
target_link_libraries(hito_v_bin PRIVATE core_app)

#Habilitar tests
enable_testing()

#Prueba de un test
#add_executable(GatewayValidation test/unitTest/GatewayValidation.cpp)
#target_link_libraries(GatewayValidation PRIVATE core_app)
#add_test(NAME GatewayValidation COMMAND GatewayValidation)

#Agregar los tests de manera automatica
file(GLOB_RECURSE ALL_TESTS CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/test/*.cpp")
foreach(TEST_SRC ${ALL_TESTS})
    get_filename_component(TEST_NAME ${TEST_SRC} NAME_WE)
    add_executable(${TEST_NAME} ${TEST_SRC})
    target_link_libraries(${TEST_NAME} PRIVATE core_app)
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endforeach()
