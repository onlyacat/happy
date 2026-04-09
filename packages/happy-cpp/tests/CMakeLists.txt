cmake_minimum_required(VERSION 3.15)

# Test files
set(TEST_FILES
    test_command_parser.cpp
    test_config.cpp
    test_network.cpp
    test_encryption.cpp
    test_session.cpp
    test_ai_service.cpp
)

# Create test executable
add_executable(happy-tests ${TEST_FILES})

# Link libraries
target_link_libraries(happy-tests
    happy
    ${Boost_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    nlohmann_json::nlohmann_json
)

# Add tests
foreach(TEST_FILE ${TEST_FILES})
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)
    add_test(NAME ${TEST_NAME} COMMAND happy-tests --gtest_filter=${TEST_NAME}*)
endforeach()