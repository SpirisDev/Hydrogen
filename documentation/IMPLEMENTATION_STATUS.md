# Hydrogen Implementation Status

## A. Project Overview

- **Project name:** Hydrogen
- **Current version:** 0.1.0
- **Current development phase:** Stage 1 — Minimal native Windows application working; core API, Win32 backend, native widgets, layouts, menus, dialogs, and Python bindings implemented and verified
- **Target platform:** Windows (Win32 API)
- **Primary backend:** Win32 API + Windows Common Controls (native HWND controls)
- **Build system:** CMake (C++20), MinGW GCC 13.2.0 (MSVC not installed; MinGW used via "MinGW Makefiles" generator)
- **Python binding system:** pybind11 2.13.6 (`_hydrogen_gui.pyd` extension + `hydrogen_gui` package with `py.typed`)
- **License:** Apache License 2.0 (see `LICENSE`)

## B. Overall Completion

**~18%** — The core framework works and is verified: CMake config/build succeeds, automated smoke tests pass, and the Python application launches a real native Windows window with native controls.

Completion is calculated on implemented and verified functionality, not file count. Menus are not yet attached to windows, ListView/TreeView are placeholders, several dialogs are stubs, and custom widgets/themes/docking are not started.

## C. Feature Status

| Feature | Status | Implementation | Tests | Notes |
|---|---|---|---|---|
| App | Complete | Yes | Pass | Lifecycle, event loop, name/version |
| Window | Complete | Yes | Pass | Title, size, show/hide/close/resize, native HWND |
| Widget | Complete | Yes | Pass | show/hide, enable/disable, size, position, tooltip |
| Button | Tested | Yes | Pass | Native BUTTON, on_click dispatch |
| Label | Tested | Yes | Pass | Native STATIC |
| TextInput | Tested | Yes | Pass | Native EDIT, local text state, on_change |
| Checkbox | Tested | Yes | Pass | Native BS_AUTOCHECKBOX, on_change |
| ComboBox | Tested | Yes | Pass | Native COMBOBOX, CBN_SELCHANGE dispatch |
| ProgressBar | Implemented | Yes | Partial | Native msctls_progress32, value/range |
| Slider | Implemented | Yes | Partial | Native msctls_trackbar32, value/range |
| TabWidget | Implemented | Yes | Partial | Native SysTabControl32; selection event not wired |
| ListView | Partial | Yes | No | Created as edit placeholder; real SysListView32 not wired |
| TreeView | Partial | Yes | No | Created as edit placeholder; real SysTreeView32 not wired |
| Layouts | Tested | Yes | Pass | VerticalLayout, HorizontalLayout |
| Menus | Implemented | Yes | No | Menu/MenuBar/MenuItem created; native HMENU not attached to window |
| Dialogs | Partial | Yes | Partial | MessageBox + FileDialog native; SaveDialog/DirectoryDialog/ColorDialog/AboutDialog stubs |
| Events | Tested | Yes | Pass | on_click/on_change via Win32 WM_COMMAND; on_close/on_resize signals |
| Python bindings | Tested | Yes | Pass | import, App/Window/Button construct, app.run launches native window |
| Custom widgets | Not Started | No | No | |
| Drawing/Canvas | Not Started | No | No | |
| Themes | Not Started | No | No | |

## D. Build Status

- **Latest build date:** 2026-12-21
- **Build configuration:** Release (MinGW Makefiles)
- **Compiler:** MinGW g++ 13.2.0 / gcc 13.2.0
- **Build command:** `cmake -G "MinGW Makefiles" -S . -B build -DCMAKE_CXX_COMPILER=...g++.exe -DCMAKE_MAKE_PROGRAM=...make.exe -Dpybind11_DIR=...` then `cmake --build build --config Release`
- **Build result:** Pass (hydrogen, hello_hydrogen, cpp_hello, _hydrogen, hydrogen_tests all build)
- **Errors:** None
- **Warnings:** Minor (unused variables in layout_children; unused function hydrogen_wnd_proc)
- **Python extension status:** Built — `python/hydrogen_gui/_hydrogen_gui.pyd`

## E. Test Status

- **Test suite:** `tests/test_core.cpp` (core/widget/event/layout smoke tests)
- **Test command:** `.\build\hydrogen_tests.exe`
- **Test result:** Pass — ALL TESTS PASSED (core, widget, event, layout)
- **Passed tests:** 4 smoke groups
- **Failed tests:** 0
- **Skipped tests:** 0
- **Known limitations:** Automated tests cannot interact with the GUI (no window clicking); `hello_hydrogen.exe` requires manual visual verification. GUI interaction (button click → MessageBox) verified via C++ dispatch path but not via automated UI drive.

## F. Working Features

- `hydrogen::App` / `hg.App` — run, quit, name, version
- `hydrogen::Window` / `hg.Window` — create native window, show/hide/close/resize, set title
- `hydrogen::Button` / `hg.Button` — native BUTTON, on_click
- `hydrogen::Label` / `hg.Label` — native STATIC
- `hydrogen::TextInput` / `hg.TextInput` — native EDIT, set_text/get_text, on_change
- `hydrogen::Checkbox` / `hg.Checkbox` — native checkbox, on_change
- `hydrogen::ComboBox` / `hg.ComboBox` — native combobox, add_item, on_change
- `hydrogen::ProgressBar` / `hg.ProgressBar` — set_value, set_range
- `hydrogen::Slider` / `hg.Slider` — set_value, set_range, on_change
- `hydrogen::TabWidget` / `hg.TabWidget` — native tab control, add_tab
- `hydrogen::VerticalLayout` / `hg.VerticalLayout`, `HorizontalLayout`
- `hydrogen::MessageBox` / `hg.MessageBox.show` — native message box
- `hydrogen::FileDialog` / `hg.FileDialog.open_file/save_file` — native file dialogs
- `hydrogen::log` / `hg.log`
- Python bindings with GIL-safe callbacks

## G. Incomplete Features

- Menus: `Menu`/`MenuBar`/`MenuItem` objects exist but are not attached to a window / no native `HMENU` created.
- ListView/TreeView: constructed as EDIT placeholders; real `SysListView32`/`SysTreeView32` not wired.
- Dialogs: `SaveDialog`, `DirectoryDialog`, `ColorDialog` return empty; `AboutDialog` delegates to MessageBox.
- TabWidget selection change event not wired.
- Custom widgets, drawing canvas, themes, toolbar, status bar, splitter, docking, drag-drop, clipboard, accessibility, plugins — not started.

## H. Known Bugs

- `Window::add` sizes controls using the widget's requested size only; no automatic best-fit sizing for labels/buttons.
- Default (no layout) vertical stacking uses requested widget size; controls may overlap if sizes unset.
- No minimum/maximum tracking enforcement beyond WM_GETMINMAXINFO stub.
- Automated GUI interaction tests are not available (manual verification only).

(Fixed: native controls are now created only after the window HWND exists in `show()`/`create_window()`, so `window.add(button)` followed by `app.run(window)` correctly displays the button inside the window.)

## I. Architecture

- `include/hydrogen/` — public C++ API headers (clean, PIMPL-style where needed)
- `src/` — core implementation: app.cpp, window.cpp, widget.cpp, widget backends, layout.cpp, menu.cpp, dialog.cpp, logging.cpp
- `backends/win32/` — Win32 backend: win32_backend.cpp (native control creation: BUTTON/STATIC/EDIT/COMBOBOX/progress/trackbar/tab)
- `bindings/module.cpp` — pybind11 bindings for App, Window, Widget, Button, Label, TextInput, Checkbox, ComboBox, ProgressBar, Slider, TabWidget, Layouts, Menu, MenuBar, MessageBox, FileDialog, etc.
- `python/hydrogen_gui/` — Python package re-exporting `_hydrogen_gui` with `py.typed`
- Window procedure routes `WM_COMMAND`/`WM_NOTIFY`/`WM_SIZE`/`WM_CLOSE`/`WM_DESTROY` to widgets by HWND; `std::function` handlers fire callbacks (GIL-safe via pybind11 for Python).

## J. Current Working Test Application

- **Source:** `tests/hello_hydrogen.cpp` (also `examples/cpp/hello.cpp`, `examples/python/hello.py`)
- **How to build:** `cmake --build build --config Release` (produces `build\hello_hydrogen.exe`, `build\cpp_hello.exe`, `build\hydrogen_tests.exe`)
- **How to run:** `.\build\hello_hydrogen.exe` (or `python examples/python/hello.py` with `PYTHONPATH` pointing at `python/`)
- **What it demonstrates:** A native Windows window containing native Button, Label, Checkbox, TextInput, ComboBox, ProgressBar, and Slider controls; button click opens a native MessageBox; controls dispatch on_change events.
- **Expected behavior:** A real Windows desktop window appears; clicking "Click Me" shows a native MessageBox; toggling the checkbox and changing the combo box log events.

## K. Next Tasks

1. [ ] Attach native `HMENU` to Window and wire `Window::set_menu(Menu&)` — Completion: menu bar appears and item clicks fire callbacks.
2. [ ] Replace ListView/TreeView edit placeholders with real `SysListView32`/`SysTreeView32` — Completion: columns/items render and selection fires.
3. [ ] Wire TabWidget selection change (TCN_SELCHANGE) — Completion: tab change fires on_change.
4. [ ] Implement `SaveDialog`, `DirectoryDialog`, `ColorDialog` natively — Completion: each returns a path/color.
5. [ ] Add `ListView`, `TreeView` to tests — Completion: construction + item/selection tests pass.
6. [ ] Implement `CustomWidget` + `Canvas` drawing API — Completion: custom widget can draw text/rectangles.
7. [ ] Add `Toolbar`, `StatusBar`, `GroupBox`, `ScrollArea` — Completion: each native control creatable.
8. [ ] Update `IMPLEMENTATION_STATUS.md` after each task.

## L. Latest Development Log

- **2026-12-21:** Stage 1 complete. Implemented core API (App, Window, Widget), Win32 backend (native window + HWND controls), widgets (Button, Label, TextInput, Checkbox, ComboBox, ProgressBar, Slider, TabWidget), layouts (Vertical, Horizontal), menus, dialogs, events/std::function handlers, and pybind11 Python bindings. CMake config + full build passes (hydrogen, hello_hydrogen, cpp_hello, _hydrogen_gui, hydrogen_tests). `hydrogen_tests.exe` — ALL TESTS PASSED. Python `import hydrogen_gui as hg` verified; `examples/python/hello.py` launches a real native window.

- **2026-12-21:** Release prep. Switched license to Apache 2.0 (LICENSE + pyproject classifier + source headers). Renamed Python package `hydrogen` -> `hydrogen_gui` (extension `_hydrogen_gui.pyd`, package `python/hydrogen_gui/`). Moved detailed .md docs to `documentation/`. Removed empty stub binding files (bindings now consolidated in module.cpp). Added clean modern website under `docs/website/`. Updated README.md and IMPLEMENTATION_STATUS.md. Build + tests still pass.
