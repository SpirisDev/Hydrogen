# Changelog

## 0.1.0 (2026-12-21)

### Added
- Initial project scaffold under `Hydrogen/`.
- `IMPLEMENTATION_STATUS.md` — continuously maintained implementation status.
- CMake build system (C++20, MinGW/MSVC, Win32 API, pybind11).
- Core API: `App`, `Window`, `Widget`.
- Win32 backend: native window creation, message dispatch, common-controls init.
- Native widgets: `Button`, `Label`, `TextInput`, `Checkbox`, `ComboBox`, `ProgressBar`, `Slider`, `TabWidget`.
- Layouts: `VerticalLayout`, `HorizontalLayout`.
- Menus: `Menu`, `MenuBar`, `MenuItem`.
- Dialogs: `MessageBox`, `FileDialog`, `SaveDialog`, `DirectoryDialog`, `ColorDialog`, `AboutDialog`.
- Events/signals: `on_click`, `on_change`, `on_selection_changed`, `on_close`, `on_resize`.
- pybind11 Python bindings (`_hydrogen` extension + `hydrogen` package with `py.typed`).
- Working test entry point: `tests/hello_hydrogen.cpp` (native window + native controls).
- Examples: `examples/cpp/hello.cpp`, `examples/python/hello.py`.
- Test runner: `tools/test.py`.
- Automated tests: `tests/test_core.cpp` (core/widget/event/layout smoke tests) — pass.
- Docs: `README.md`, `CHANGELOG.md`, `CONTRIBUTING.md`.

### Verified
- CMake config + build succeeds (MinGW GCC 13.2.0).
- `hydrogen_tests.exe` — all smoke tests pass.
- Python `import hydrogen as hg` works; `App`, `Window`, `Button` construct and `app.run(window)` opens a real native window.
