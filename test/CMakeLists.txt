find_package(Catch2 REQUIRED)

add_executable(XsvTests field_validator_tests.cpp)
target_link_libraries(XsvTests PRIVATE Catch2::Catch2WithMain)
target_link_libraries(XsvTests PRIVATE Xsv)

include(CTest)
include(Catch)
catch_discover_tests(XsvTests)
