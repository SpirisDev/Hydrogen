cmake_minimum_required(VERSION 3.15)
project(Hydrogen LANGUAGES CXX VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /EHsc)
else()
    add_compile_options(-Wall -Wextra -std=c++20)
endif()

set(HYDROGEN_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(HYDROGEN_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(HYDROGEN_BACKEND_DIR "${CMAKE_CURRENT_SOURCE_DIR}/backends/win32")
set(HYDROGEN_BINDINGS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/bindings")

# ---------------------------------------------------------------------------
# Hydrogen core library (static)
# ---------------------------------------------------------------------------
add_library(hydrogen STATIC
    ${HYDROGEN_SRC_DIR}/app.cpp
    ${HYDROGEN_SRC_DIR}/window.cpp
    ${HYDROGEN_SRC_DIR}/widget.cpp
    ${HYDROGEN_SRC_DIR}/button.cpp
    ${HYDROGEN_SRC_DIR}/label.cpp
    ${HYDROGEN_SRC_DIR}/text_input.cpp
    ${HYDROGEN_SRC_DIR}/checkbox.cpp
    ${HYDROGEN_SRC_DIR}/combo_box.cpp
    ${HYDROGEN_SRC_DIR}/progress_bar.cpp
    ${HYDROGEN_SRC_DIR}/slider.cpp
    ${HYDROGEN_SRC_DIR}/tab_widget.cpp
    ${HYDROGEN_SRC_DIR}/list_view.cpp
    ${HYDROGEN_SRC_DIR}/tree_view.cpp
    ${HYDROGEN_SRC_DIR}/layout.cpp
    ${HYDROGEN_SRC_DIR}/menu.cpp
    ${HYDROGEN_SRC_DIR}/dialog.cpp
    ${HYDROGEN_SRC_DIR}/logging.cpp

    ${HYDROGEN_BACKEND_DIR}/win32_backend.cpp
)

target_include_directories(hydrogen PUBLIC
    ${HYDROGEN_INCLUDE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(hydrogen PUBLIC
    user32.lib
    gdi32.lib
    comctl32.lib
    comdlg32.lib
    shell32.lib
    ole32.lib
    uuid.lib
    uxtheme.lib
)

# ---------------------------------------------------------------------------
# Test application: hello_hydrogen
# ---------------------------------------------------------------------------
add_executable(hello_hydrogen
    tests/hello_hydrogen.cpp
)

target_link_libraries(hello_hydrogen PRIVATE hydrogen)

# ---------------------------------------------------------------------------
# Example: cpp hello
# ---------------------------------------------------------------------------
add_executable(cpp_hello
    examples/cpp/hello.cpp
)

target_link_libraries(cpp_hello PRIVATE hydrogen)

# ---------------------------------------------------------------------------
# Python bindings (pybind11) -> _hydrogen_gui extension
# ---------------------------------------------------------------------------
find_package(pybind11 REQUIRED)

add_library(_hydrogen_gui MODULE
    ${HYDROGEN_BINDINGS_DIR}/module.cpp
)

target_link_libraries(_hydrogen_gui PRIVATE hydrogen pybind11::module)

# Place the extension inside the hydrogen_gui package so `import hydrogen_gui` works.
set_target_properties(_hydrogen_gui PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/python/hydrogen_gui"
    PREFIX ""
    SUFFIX ".pyd"
)

# ---------------------------------------------------------------------------
# Tests target
# ---------------------------------------------------------------------------
add_executable(hydrogen_tests
    tests/test_core.cpp
    tests/test_widgets.cpp
    tests/test_events.cpp
    tests/test_layout.cpp
)

target_link_libraries(hydrogen_tests PRIVATE hydrogen)
