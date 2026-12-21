add_executable(GBEmulatorApp
    src/main.cpp
)

target_link_libraries(GBEmulatorApp
    PRIVATE
        GBEmulatorCore
)

target_compile_options(GBEmulatorApp PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)
