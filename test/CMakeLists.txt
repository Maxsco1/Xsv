find_package(Catch2 REQUIRED)

add_executable(XsvTests field_validator_tests.cpp parser_tests.cpp)
target_link_libraries(XsvTests PRIVATE Catch2::Catch2WithMain)
target_link_libraries(XsvTests PRIVATE Xsv)

add_custom_command(TARGET XsvTests POST_BUILD
                   COMMAND ${CMAKE_COMMAND} -E copy_directory
                       ${CMAKE_SOURCE_DIR}/test/data $<TARGET_FILE_DIR:${PROJECT_NAME}>/test/data)

include(CTest)
include(Catch)
catch_discover_tests(XsvTests)
