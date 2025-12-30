
add_executable(yk-cumsum-cpp-test source.cpp)

find_package(Boost CONFIG REQUIRED)
target_link_libraries(yk-cumsum-cpp-test PRIVATE yk-cumsum-cpp Boost::headers)

include(CTest)

add_test(NAME yk-cumsum-cpp-test COMMAND yk-cumsum-cpp-test)
