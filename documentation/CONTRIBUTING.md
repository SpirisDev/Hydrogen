# Contributing

Hydrogen is a native Windows GUI framework. Contributions are welcome.

## Development workflow

1. Inspect the existing repository and `IMPLEMENTATION_STATUS.md`.
2. Implement incrementally — do not generate large unverified code dumps.
3. After each stage: update `IMPLEMENTATION_STATUS.md`, compile, run `python tools/test.py`, and keep the test entry point working.
4. Never commit without a working build and passing tests.
5. Keep documentation synchronized with the code.
6. Use real Windows controls; no Dear ImGui, no web/Electron frontends, no fake widgets.

## Build & test

```cmd
cmake -S . -B build
cmake --build build --config Release
python tools/test.py
```

## Submitting

Open a pull request or issue describing the change. Ensure `IMPLEMENTATION_STATUS.md` reflects the new state and the test entry point still works.
