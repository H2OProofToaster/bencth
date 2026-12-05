cmake_minimum_required(VERSION 3.28.3)
project(bencth VERSION 0.0.2 LANGUAGES C)

enable_testing()

add_library(bencth_options INTERFACE)
target_compile_features(bencth_options INTERFACE c_std_11)
target_compile_options(bencth_options INTERFACE -Wall -Wextra)

add_subdirectory(libbencth)
add_subdirectory(bencthc)
# add_subdirectory(benctha)
# add_subdirectory(bencthl)