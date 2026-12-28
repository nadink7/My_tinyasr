cmake_minimum_required(VERSION 3.22.1)
project("tinyasr_jni")

set(TINYASR_DIR "${CMAKE_SOURCE_DIR}/../../../../native_tinyasr")

add_library(tinyasr STATIC IMPORTED)
set_target_properties(tinyasr PROPERTIES IMPORTED_LOCATION
    "${CMAKE_SOURCE_DIR}/../jniLibs/${ANDROID_ABI}/libtinyasr.a")

add_library(tinyasr_jni SHARED jni_bridge.cpp)

target_include_directories(tinyasr_jni PRIVATE "${TINYASR_DIR}/include")
target_link_libraries(tinyasr_jni tinyasr log)
