if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp")
    add_executable(mathcloud main.cpp)
else()
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/_placeholder.cpp"
         "int main() { return 0; }\n")
    add_executable(mathcloud "${CMAKE_CURRENT_BINARY_DIR}/_placeholder.cpp")
endif()

if(TARGET MathCloudCore)
    target_link_libraries(mathcloud PRIVATE MathCloud::Core)
endif()

mathcloud_apply_warnings(mathcloud)
mathcloud_apply_sanitizers(mathcloud)

set_target_properties(mathcloud PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin"
)
target_compile_definitions(mathcloud PRIVATE MATHCLOUD_VERSION="${PROJECT_VERSION}")
