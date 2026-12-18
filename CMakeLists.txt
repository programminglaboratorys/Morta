cmake_minimum_required(VERSION 3.15)

project(morta VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CXX_VISIBILITY_PRESET hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)

string(TOUPPER "${PROJECT_NAME}" PROJECT_PREFIX)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR AND NOT CMAKE_CROSSCOMPILING)
    set(IS_TOP_LEVEL ON)
else()
    set(IS_TOP_LEVEL OFF)
endif()

option(${PROJECT_PREFIX}_BUILD_TESTS    "Build ${PROJECT_NAME} tests"    ${IS_TOP_LEVEL})
option(${PROJECT_PREFIX}_BUILD_EXAMPLES "Build ${PROJECT_NAME} examples" ${IS_TOP_LEVEL})
option(MORTA_FORCE_FALLBACK_AR_OFF "Force HasNativeARAvailableNow() to false (Gyro + CameraFeed fallback mode)" ON)

file(GLOB MORTA_SHARED_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

if(ANDROID)
    set(MORTA_PLATFORM_DIR "android")
    file(GLOB MORTA_PLATFORM_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/android/*.cpp")
    add_library(${PROJECT_NAME} SHARED ${MORTA_SHARED_SOURCES} ${MORTA_PLATFORM_SOURCES})
    set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "Hyperion")
    target_link_libraries(${PROJECT_NAME} PRIVATE log android camera2ndk GLESv2)
elseif(IOS)
    set(MORTA_PLATFORM_DIR "ios")
    file(GLOB MORTA_PLATFORM_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/ios/*.cpp")
    add_library(${PROJECT_NAME} STATIC ${MORTA_SHARED_SOURCES} ${MORTA_PLATFORM_SOURCES})
    set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "Hyperion")
else()
    set(MORTA_PLATFORM_DIR "desktop")
    file(GLOB MORTA_PLATFORM_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/desktop/*.cpp")
    add_library(${PROJECT_NAME} STATIC ${MORTA_SHARED_SOURCES} ${MORTA_PLATFORM_SOURCES})
endif()

add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

if(MORTA_FORCE_FALLBACK_AR_OFF)
    target_compile_definitions(${PROJECT_NAME} PRIVATE MORTA_FORCE_FALLBACK_AR_OFF=1)
endif()

target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/${MORTA_PLATFORM_DIR}>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /permissive- /utf-8 /EHs-c- /GR-)
    target_compile_definitions(${PROJECT_NAME} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN _HAS_EXCEPTIONS=0)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -pedantic -fno-exceptions -fno-rtti)
endif()

# tests / examples
if(${PROJECT_PREFIX}_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(${PROJECT_PREFIX}_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# install
include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
