cmake_minimum_required(VERSION 3.21)

include(qpm_defines.cmake)

set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
project(${COMPILE_ID})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_compile_options(-frtti -fexceptions -O3)
add_compile_definitions(VERSION=\"${MOD_VERSION}\")
add_compile_definitions(MOD_ID=\"${MOD_ID}\")

RECURSE_FILES(cpp_file_list ${SOURCE_DIR}/*.cpp)
RECURSE_FILES(c_file_list ${SOURCE_DIR}/*.c)
RECURSE_FILES(inline_hook_c ${EXTERN_DIR}/includes/beatsaber-hook/shared/inline-hook/*.c)
RECURSE_FILES(inline_hook_cpp ${EXTERN_DIR}/includes/beatsaber-hook/shared/inline-hook/*.cpp)

add_library(
  ${COMPILE_ID}
  SHARED
  ${cpp_file_list}
  ${c_file_list}
  ${inline_hook_c}
  ${inline_hook_cpp}
)

target_include_directories(${COMPILE_ID} PRIVATE ${SOURCE_DIR})
target_include_directories(${COMPILE_ID} PRIVATE ${INCLUDE_DIR})
target_link_libraries(${COMPILE_ID} PRIVATE -llog)

include(extern.cmake)

add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
  COMMAND ${CMAKE_STRIP} -d --strip-all
  "lib${COMPILE_ID}.so" -o "stripped_lib${COMPILE_ID}.so"
  COMMENT "Strip debug symbols")

add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory debug
  COMMENT "Create debug directory")

add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E rename lib${COMPILE_ID}.so debug/lib${COMPILE_ID}.so
  COMMENT "Move debug library")

add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E rename stripped_lib${COMPILE_ID}.so lib${COMPILE_ID}.so
  COMMENT "Rename stripped library")
