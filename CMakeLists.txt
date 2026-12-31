cmake_minimum_required(VERSION 3.28.3)
project(bencth VERSION 89.1.0 LANGUAGES C)

enable_testing()

# make sure we got tools
foreach(tool blibc bencthc)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${tool}/CMakeLists.txt")
        message(FATAL_ERROR "${tool}/ is missing, acquire it")
    endif()
endforeach()

add_subdirectory(blibc)
add_subdirectory(bencthc)

# bencth_driver to avoid conflicting with libbencth for now
add_executable(bencth_driver
    src/main.c
)

set_target_properties(bencth_driver PROPERTIES OUTPUT_NAME bencth)
target_link_libraries(bencth_driver PRIVATE bencth_options c::c)

install(TARGETS bencth_driver RUNTIME DESTINATION bin)