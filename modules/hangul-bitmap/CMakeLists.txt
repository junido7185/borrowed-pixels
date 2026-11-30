cmake_minimum_required(VERSION 3.25)
project(BPHangulBitmap VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(BP_HANGUL_BUILD_EXAMPLE "Build the Hangul terminal example" ${PROJECT_IS_TOP_LEVEL})
option(BP_HANGUL_BUILD_TESTS "Build the Hangul bitmap tests" ${PROJECT_IS_TOP_LEVEL})

add_library(bp_hangul_bitmap STATIC src/hangul_bitmap.cpp)
add_library(bp::hangul_bitmap ALIAS bp_hangul_bitmap)
set_target_properties(bp_hangul_bitmap PROPERTIES EXPORT_NAME hangul_bitmap CXX_EXTENSIONS OFF)
target_compile_features(bp_hangul_bitmap PUBLIC cxx_std_20)
target_include_directories(bp_hangul_bitmap PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")

if(BP_HANGUL_BUILD_EXAMPLE)
    add_executable(bp_hangul_example examples/terminal.cpp)
    target_link_libraries(bp_hangul_example PRIVATE bp::hangul_bitmap)
endif()

if(BP_HANGUL_BUILD_TESTS)
    enable_testing()
    add_executable(bp_hangul_tests tests/hangul_bitmap_tests.cpp)
    target_link_libraries(bp_hangul_tests PRIVATE bp::hangul_bitmap)
    add_test(NAME hangul_bitmap_all_syllables COMMAND bp_hangul_tests)
    if(BP_HANGUL_BUILD_EXAMPLE)
        add_test(NAME hangul_terminal_example COMMAND bp_hangul_example U+D55C U+AE00)
        add_test(NAME hangul_terminal_rejects_invalid COMMAND bp_hangul_example U+1100)
        set_tests_properties(hangul_terminal_rejects_invalid PROPERTIES WILL_FAIL TRUE)
    endif()
endif()

set(bp_hangul_package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/BPHangulBitmap")
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/BPHangulBitmapConfigVersion.cmake"
    COMPATIBILITY SameMajorVersion)
install(TARGETS bp_hangul_bitmap EXPORT BPHangulBitmapTargets)
install(FILES include/bp/hangul_bitmap.h DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/bp")
install(FILES LICENSE DESTINATION "${CMAKE_INSTALL_DATADIR}/BPHangulBitmap")
install(EXPORT BPHangulBitmapTargets FILE BPHangulBitmapConfig.cmake NAMESPACE bp::
    DESTINATION "${bp_hangul_package_dir}")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/BPHangulBitmapConfigVersion.cmake"
    DESTINATION "${bp_hangul_package_dir}")
