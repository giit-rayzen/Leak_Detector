# CMake configuration
cmake_minimum_required(VERSION 3.10)
project(LeakDetector_Project CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# Include directory
include_directories(${PROJECT_SOURCE_DIR}/include)

# Executables
add_executable(leak_detector src/main.cpp)

# Run targets
add_custom_target(run
    COMMAND leak_detector
    DEPENDS leak_detector
)

add_custom_target(run-newdelete
    COMMAND leak_detector_newdelete
    DEPENDS leak_detector_newdelete
    COMMENT "Running Leak Detector Demo (new/delete)..."
)