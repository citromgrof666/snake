cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_library(snake src/snake.cpp)
target_include_directories(snake PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/)

add_library(input src/input.cpp)
target_include_directories(input PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/)

add_library(inputBindings src/inputBindings.cpp)
target_include_directories(inputBindings PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/)
target_link_libraries(inputBindings PUBLIC input)
# add_dependencies(inputBindings input)

add_executable(main src/main.cpp)
target_include_directories(main PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/)
target_compile_features(main PRIVATE cxx_std_17)
target_link_libraries(main PRIVATE
  ### SFML
  sfml-system
  sfml-window
  sfml-graphics
  # sfml-audio
  ### MY STUFF
  snake
  input
  inputBindings
)
