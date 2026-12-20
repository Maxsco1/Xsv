find_package(Catch2 REQUIRED)
include(Catch)

add_executable(XsvTests field_validator_tests.cpp parser_tests.cpp)
target_link_libraries(XsvTests PRIVATE Catch2::Catch2WithMain Xsv::Xsv)

catch_discover_tests(XsvTests WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
