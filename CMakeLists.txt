cmake_minimum_required(VERSION 3.21)
project(Kaleido VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Qml Quick QuickLayouts QuickControls2 QuickDialogs2 Multimedia)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(kaleido
    src/main.cpp
    src/audio/AudioBufferWorker.cpp
    src/audio/AudioBufferWorker.h
    src/audio/AudioEngine.cpp
    src/audio/AudioEngine.h
    src/audio/FftProcessor.cpp
    src/audio/FftProcessor.h
    src/audio/SpectrumFrame.h
    src/visualization/SpectrumItem.cpp
    src/visualization/SpectrumItem.h
)

qt_add_qml_module(kaleido
    URI Kaleido
    VERSION 1.0
    QML_FILES
        qml/Main.qml
)

target_include_directories(kaleido PRIVATE src)
target_link_libraries(kaleido PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickLayouts Qt6::QuickControls2 Qt6::QuickDialogs2 Qt6::Multimedia
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(kaleido PRIVATE
        $<$<CONFIG:Release>:-O3>
        -Wall -Wextra -Wpedantic
    )
endif()

install(TARGETS kaleido RUNTIME DESTINATION bin)

include(CTest)
if(BUILD_TESTING)
    find_package(Qt6 6.8 REQUIRED COMPONENTS Test)
    qt_add_executable(test_fft
        tests/test_fft.cpp
        src/audio/FftProcessor.cpp
        src/audio/FftProcessor.h
        src/audio/SpectrumFrame.h
    )
    target_include_directories(test_fft PRIVATE src)
    target_link_libraries(test_fft PRIVATE Qt6::Core Qt6::Test)
    add_test(NAME fft COMMAND test_fft)
endif()
