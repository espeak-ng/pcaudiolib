cmake_minimum_required(VERSION 3.12)
project(pcaudio VERSION 1.3)

# Set the source directory
set(SRC_DIR "src")

# Add configuration file
configure_file(config.h.in config.h)

# Include the source directory
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/src/include")

option(WITH_ALSA "Enable ALSA audio output support" ON) # Linux - Alsa
option(WITH_PULSEAUDIO "Enable PulseAudio audio output support" ON) # Linux - PulseAudio
option(WITH_COREAUDIO "Enable CoreAudio audio output support (macOS)" ON) # macOS, iOS - CoreAudio
option(WITH_OSS "Enable OSS audio output support" ON) # Windows - Open Sound System
option(BUILD_SHARED_LIBS "Build shared libraries instead of static ones" ON)

# Collect all source files in the src directory
file(GLOB_RECURSE SOURCES "${SRC_DIR}/*.c" "${SRC_DIR}/*.cpp")

# Exclude Windows
if(NOT WIN32)
    list(FILTER SOURCES EXCLUDE REGEX "windows.c")
    list(FILTER SOURCES EXCLUDE REGEX "xaudio2.cpp")
endif()

# Exclude ALSA (Linux)
if(NOT WITH_ALSA OR NOT LINUX)
    list(FILTER SOURCES EXCLUDE REGEX "alsa.c")
endif()

# Exclude PulseAudio (Linux)
if(NOT WITH_PULSEAUDIO OR NOT LINUX)
    list(FILTER SOURCES EXCLUDE REGEX "pulseaudio.c")
endif()

# Exclude CoreAudio (macOS)
if(NOT WITH_COREAUDIO OR NOT APPLE)
    list(FILTER SOURCES EXCLUDE REGEX "coreaudio.c")
    list(FILTER SOURCES EXCLUDE REGEX "TPCircularBuffer")
endif()

# Exclude OSS (Windows)
if(NOT WITH_OSS OR NOT UNIX)
    list(FILTER SOURCES EXCLUDE REGEX "oss.c")
endif()

if(BUILD_SHARED_LIBS)
    add_library(${PROJECT_NAME} SHARED ${SOURCES})
else()
    add_library(${PROJECT_NAME} STATIC ${SOURCES})
endif()


# Oss Integration
if(WITH_OSS AND WIN32)
    # See https://github.com/microsoft/DirectXTK/wiki/Audio#using-the-vcpkg-c-library-manager    
    target_compile_definitions(${PROJECT_NAME} PRIVATE USING_XAUDIO2_REDIST)
    # Find and link DirectXTK
    find_package(directxtk CONFIG REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE Microsoft::DirectXTK)
endif()

# ALSA Integration
if(WITH_ALSA AND LINUX)
    find_package(ALSA REQUIRED)
    if(ALSA_FOUND)
        target_include_directories(${PROJECT_NAME} PRIVATE ${ALSA_INCLUDE_DIRS})
        target_link_libraries(${PROJECT_NAME} PRIVATE ${ALSA_LIBRARIES})
        add_definitions(-DHAVE_ALSA_ASOUNDLIB_H)
        message(STATUS "ALSA support enabled and libraries linked.")
    else()
        message(WARNING "ALSA not found. Disabling ALSA support.")
        set(WITH_ALSA OFF)
    endif()
endif()

if(WITH_PULSEAUDIO AND LINUX)
    find_package(PulseAudio REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE pulse)
    target_link_libraries(${PROJECT_NAME} PRIVATE pulse-simple)
    add_definitions(-DHAVE_PULSE_SIMPLE_H)
endif()

if(WITH_COREAUDIO AND APPLE)
# COREAUDIO_CFLAGS="-dynamiclib -fvisibility=default"
# COREAUDIO_LIBS="-framework CoreAudio -framework AudioToolbox -framework AudioUnit"
# have_coreaudio=yes
# AC_DEFINE(HAVE_COREAUDIO_H, [], [Do we have coreaudio?])
    target_compile_options(${PROJECT_NAME} PRIVATE "-dynamiclib" "-fvisibility=default")
    target_link_libraries(${PROJECT_NAME} PRIVATE "-framework CoreAudio" "-framework AudioToolbox" "-framework AudioUnit")
    add_definitions(-DHAVE_COREAUDIO_H)
    message(STATUS "CoreAudio support enabled and libraries linked.")
endif()

# Add the configuration header to the target
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

# Additional settings
set_target_properties(${PROJECT_NAME} PROPERTIES C_STANDARD 99)

# Output messages for clarity
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "CMake Generator: ${CMAKE_GENERATOR}")
message(STATUS "Options:")
message(STATUS "  WITH_ALSA: ${WITH_ALSA}")
message(STATUS "  WITH_PULSEAUDIO: ${WITH_PULSEAUDIO}")
message(STATUS "  WITH_COREAUDIO: ${WITH_COREAUDIO}")
message(STATUS "  WITH_OSS: ${WITH_OSS}")


install(TARGETS ${PROJECT_NAME} DESTINATION lib)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src/include/ DESTINATION include)

# cmake -B build . -DCMAKE_INSTALL_PREFIX=_install 
# cmake --build build
