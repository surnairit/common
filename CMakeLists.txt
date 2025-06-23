cmake_minimum_required(VERSION 3.10)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Locate the ROOT package and define a number of useful targets and variables.
find_package(ROOT 6.18 CONFIG REQUIRED)
include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${ROOT_INCLUDE_DIRS})
include(${ROOT_USE_FILE})

include_directories(.)
add_library(Common MomentumCorrection SagittaCorrection WeakModeCorrection HistUtils)
target_link_libraries(Common PUBLIC ROOT::Core ROOT::Physics)
target_compile_options(Common PUBLIC -Werror -Wall -Wextra)

# Include the test directory
add_subdirectory(test)