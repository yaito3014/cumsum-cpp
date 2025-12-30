cmake_minimum_required(VERSION 3.24)

project(yk-cumsum-cpp LANGUAGES CXX)

add_library(yk-cumsum-cpp INTERFACE)

target_compile_features(yk-cumsum-cpp INTERFACE cxx_std_11)

target_sources(yk-cumsum-cpp INTERFACE FILE_SET yk_cumsum_cpp_headers TYPE HEADERS BASE_DIRS include FILES include/yk/cumsum.hpp)

option(YK_CUMSUM_CPP_BUILD_TESTING "build testing" ${PROJECT_IS_TOP_LEVEL})

if(YK_CUMSUM_CPP_BUILD_TESTING)
  add_subdirectory(test)
endif()
