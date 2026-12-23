
cmake_minimum_required(VERSION 3.20)

project(communications LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output locations
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# Build options
option(BUILD_TESTING "Build unit tests" OFF)
option(ENABLE_RTLSDR "Enable RTL-SDR hardware" OFF)

# Compiler warnings
add_library(project_warnings INTERFACE)

if(MSVC)
    target_compile_options(project_warnings INTERFACE
        /W4
        /permissive-
        /EHsc
    )
else()
    target_compile_options(project_warnings INTERFACE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# DSP library
add_library(dsp STATIC
    src/dsp/freq_shift.cpp
    src/dsp/iq_converter.cpp
    src/dsp/fir.cpp
    src/dsp/decimator.cpp
    src/dsp/fm_demod.cpp
)

# target_include_directories(dsp PUBLIC
#     "${CMAKE_CURRENT_SOURCE_DIR}/include"
# )
target_link_libraries(dsp PRIVATE project_warnings)


# RTL-SDR hardware library (optional)
if(ENABLE_RTLSDR)
    find_path(RTLSDR_INCLUDE_DIR rtl-sdr.h REQUIRED)
    find_library(RTLSDR_LIBRARY
        NAMES rtlsdr
        REQUIRED
    )

    add_library(sdr STATIC
        src/sdr/rtl_receiver.cpp
    )

    target_include_directories(sdr PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )

    target_include_directories(sdr PRIVATE
        "${RTLSDR_INCLUDE_DIR}"
    )

    target_link_libraries(sdr PUBLIC
        "${RTLSDR_LIBRARY}"
    )

    target_link_libraries(sdr PRIVATE project_warnings)
endif()


# Receiver application
add_executable(receiver
    src/main.cpp
    # src/application/receiver_pipeline.cpp
)

# NOTE: Not sure I need this. The search path are known 
# by the include linked libraries.
# target_include_directories(receiver PRIVATE
#     "${CMAKE_CURRENT_SOURCE_DIR}/src"
# )
# Tell linker what libraries this app depends on.
target_link_libraries(receiver PRIVATE
    dsp
    project_warnings
)

if(ENABLE_RTLSDR)
    target_link_libraries(receiver PRIVATE sdr)
    target_compile_definitions(receiver PRIVATE
        ENABLE_RTLSDR=1
    )
endif()

# Unit tests
# if(BUILD_TESTING)
#     enable_testing()

#     add_executable(test_fir tests/test_fir.cpp)
#     target_link_libraries(test_fir PRIVATE dsp project_warnings)
#     add_test(NAME fir COMMAND test_fir)

#     add_executable(test_decimator tests/test_decimator.cpp)
#     target_link_libraries(test_decimator PRIVATE dsp project_warnings)
#     add_test(NAME decimator COMMAND test_decimator)

#     add_executable(test_fm_demod tests/test_fm_demod.cpp)
#     target_link_libraries(test_fm_demod PRIVATE dsp project_warnings)
#     add_test(NAME fm_demod COMMAND test_fm_demod)
# endif()
