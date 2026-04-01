cmake_minimum_required(VERSION 3.15)

project(happy-cpp VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Set build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Include CMake modules
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

# Find dependencies
find_package(Boost 1.70 REQUIRED COMPONENTS program_options system filesystem)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json REQUIRED)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${Boost_INCLUDE_DIRS}
    ${OPENSSL_INCLUDE_DIR}
)

# Source files
set(SOURCE_FILES
    src/main.cpp
    src/command_parser.cpp
    src/config.cpp
    src/network.cpp
    src/encryption.cpp
    src/session.cpp
    src/ai_service.cpp
)

# Header files
set(HEADER_FILES
    include/command_parser.h
    include/config.h
    include/network.h
    include/encryption.h
    include/session.h
    include/ai_service.h
    include/types.h
)

# Create executable
add_executable(happy ${SOURCE_FILES})

# Link libraries
target_link_libraries(happy
    ${Boost_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    nlohmann_json::nlohmann_json
)

# Platform-specific settings
if(WIN32)
    target_link_libraries(happy ws2_32)
elseif(UNIX)
    target_link_libraries(happy pthread)
endif()

# Install target
install(TARGETS happy DESTINATION bin)

# Testing
enable_testing()
add_subdirectory(tests)