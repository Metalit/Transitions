cmake_minimum_required(VERSION 3.21)

include(extern/includes/mod-scripts/loader.cmake)
apply_ndk_toolchain()
read_mod_info(COMPILE_ID MOD_VERSION)

set(ANDROID_PLATFORM 24)
set(ANDROID_ABI arm64-v8a)
set(ANDROID_STL c++_static)
set(ANDROID_USE_LEGACY_TOOLCHAIN_FILE OFF)

project(${COMPILE_ID})

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)

add_library(${COMPILE_ID} SHARED src/main.cpp src/settings.cpp)
target_include_directories(${COMPILE_ID} PRIVATE include)
target_compile_options(${COMPILE_ID} PRIVATE -frtti -fexceptions -O3)

# Keep the original case of Transitions.json on the headset.
string(LENGTH "${CMAKE_CURRENT_SOURCE_DIR}/" FOLDER_LENGTH)
target_compile_definitions(${COMPILE_ID} PRIVATE
    MOD_ID="Transitions"
    VERSION="${MOD_VERSION}"
    PAPER_ROOT_FOLDER_LENGTH=${FOLDER_LENGTH}
)
target_link_libraries(${COMPILE_ID} PRIVATE log)
apply_qpm_toolchain(${COMPILE_ID})
apply_build_definitions(${COMPILE_ID})

add_custom_command(
    TARGET ${COMPILE_ID}
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "debug"
    COMMAND ${CMAKE_COMMAND} -E rename "lib${COMPILE_ID}.so" "debug/lib${COMPILE_ID}.so"
    COMMAND ${CMAKE_STRIP} -d --strip-all "debug/lib${COMPILE_ID}.so" -o "lib${COMPILE_ID}.so"
    COMMENT "Create stripped and debug libraries"
)
