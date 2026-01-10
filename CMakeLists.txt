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


# Define paths
set(FONT_SRC ${CMAKE_SOURCE_DIR}/resources/NotoMono-Regular.ttf)
set(FONT_DST $<TARGET_FILE_DIR:main>/resources/NotoMono-Regular.ttf)

# Make sure the target directory exists and copy the font BEFORE building main
add_custom_command(
    TARGET main
    PRE_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:main>/resources
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${FONT_SRC} ${FONT_DST}
    COMMENT "Copying NotoMono-Regular.ttf to build folder before building main..."
)

# add_custom_command(
#   OUTPUT $<TARGET_FILE_DIR:main>/resources/NotoMono-Regular.ttf
#   COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:main>/resources
#   COMMAND ${CMAKE_COMMAND} -E copy_if_different
#         ${CMAKE_SOURCE_DIR}/resources/NotoMono-Regular.ttf
#         $<TARGET_FILE_DIR:main>/resources/NotoMono-Regular.ttf
# )
#
# add_custom_target(
#   NotoMono-Regular.ttf_TARGET
#   DEPENDS
#     $<TARGET_FILE_DIR:main>/resources/NotoMono-Regular.ttf
#     resources/NotoMono-Regular.ttf
# )
#
# add_custom_target(
#   COPY_FONT_TTF_TO_BUILD_DIR_TARGET
#   DEPENDS
#   NotoMono-Regular.ttf_TARGET
#   resources/NotoMono-Regular.ttf
# )
#
# add_dependencies(main COPY_FONT)
