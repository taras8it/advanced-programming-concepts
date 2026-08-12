
add_executable(assignment main.cpp program.cpp)

add_subdirectory(libLogger)
target_link_libraries(assignment libLogger)

list(APPEND TARGETS assignment)
set(TARGETS ${TARGETS} PARENT_SCOPE)

