if(MATHCLOUD_BUILD_LEGACY AND TARGET MathCloudCore)
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.5.2
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(mathcloud_core_tests test_smoke.cpp)
    target_link_libraries(mathcloud_core_tests PRIVATE MathCloud::Core Catch2::Catch2WithMain)
    mathcloud_apply_warnings(mathcloud_core_tests)
    mathcloud_apply_sanitizers(mathcloud_core_tests)

    set_target_properties(mathcloud_core_tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY         "${CMAKE_BINARY_DIR}/bin"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${CMAKE_BINARY_DIR}/bin"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin"
    )

    include(Catch)
    catch_discover_tests(mathcloud_core_tests)
endif()

if(TARGET mathcloud)
    add_test(NAME mathcloud.cli_starts_and_exits
        COMMAND "${CMAKE_COMMAND}"
            "-DMATHCLOUD_CLI=$<TARGET_FILE:mathcloud>"
            "-DMATHCLOUD_VERSION=${PROJECT_VERSION}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cli_smoke.cmake"
    )
endif()

if(TARGET mathcloud_tui)
    add_test(NAME mathcloud.tui_help
        COMMAND $<TARGET_FILE:mathcloud_tui> --help
    )
    set_tests_properties(mathcloud.tui_help PROPERTIES
        PASS_REGULAR_EXPRESSION "MathCloud TUI"
        TIMEOUT 5
    )
endif()

if(TARGET mathcloud_sandbox_tui)
    add_test(NAME mathcloud.sandbox_tui_legacy_eval
        COMMAND "${CMAKE_COMMAND}"
            "-DSANDBOX_TUI=$<TARGET_FILE:mathcloud_sandbox_tui>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/sandbox_tui_smoke.cmake"
    )
    set_tests_properties(mathcloud.sandbox_tui_legacy_eval PROPERTIES TIMEOUT 10)
endif()
