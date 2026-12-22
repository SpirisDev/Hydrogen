# Hydrogen

A lightweight, native Windows GUI framework with a simple C++ API and first-class Python bindings.

Hydrogen uses real Windows controls (HWND-based Win32 API / Windows Common Controls) as its primary backend — not Dear ImGui, not a web frontend, not Electron. It looks and behaves like a conventional Windows desktop application.

## Quick start

```python
import hydrogen_gui as hg

app = hg.App()
window = hg.Window("My Application", 800, 600)

button = hg.Button("Click Me")
button.on_click(lambda: hg.MessageBox.show("Hydrogen", "Hello World!"))
window.add(button)

app.run(window)
```

```cpp
#include <hydrogen/hydrogen.hpp>

int main() {
    hydrogen::App app;
    hydrogen::Window window("Hydrogen Demo", 800, 600);
    hydrogen::Button button("Click Me");
    button.on_click([] {
        hydrogen::MessageBox::show("Hydrogen", "Hello from Hydrogen!");
    });
    window.add(button);
    return app.run(window);
}
```

## Documentation

Full documentation lives in [`documentation/`](documentation/):

- [Overview & status](documentation/IMPLEMENTATION_STATUS.md)
- [Contributing](documentation/CONTRIBUTING.md)
- [Changelog](documentation/CHANGELOG.md)

## Build

```cmd
cmake -S . -B build
cmake --build build --config Release
python tools/test.py
```

## License

Apache License 2.0 — see [`LICENSE`](LICENSE).
