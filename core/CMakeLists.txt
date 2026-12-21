add_library(GBEmulatorCore
    src/utils.cpp
    src/cpu/mod.cpp
)

target_include_directories(GBEmulatorCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(GBEmulatorCore PUBLIC cxx_std_20)
