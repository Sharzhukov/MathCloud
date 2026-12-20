if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")
    add_executable(mathcloud_sandbox main.cpp)
else()
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/_placeholder.cpp"
         "int main() { return 0; }\n")
    add_executable(mathcloud_sandbox "${CMAKE_CURRENT_BINARY_DIR}/_placeholder.cpp")
endif()

target_link_libraries(mathcloud_sandbox PRIVATE MathCloud::Core)

mathcloud_apply_warnings(mathcloud_sandbox)
mathcloud_apply_sanitizers(mathcloud_sandbox)

set_target_properties(mathcloud_sandbox PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin"
)

if(MATHCLOUD_BUILD_TUI)
    add_executable(mathcloud_sandbox_tui tui.cpp)
    target_link_libraries(mathcloud_sandbox_tui PRIVATE MathCloud::Core ftxui::component)
    mathcloud_apply_warnings(mathcloud_sandbox_tui)
    mathcloud_apply_sanitizers(mathcloud_sandbox_tui)
    set_target_properties(mathcloud_sandbox_tui PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>"
    )
endif()
