# Copilot instructions for learn_stl

This file provides repository-specific guidance for Copilot sessions: how to build, run, and where to look for architecture and conventions.

---

## Build, test, and lint commands

- Configure (out-of-source build):
  - Windows (recommended): `cmake -S . -B build -G "Visual Studio 17 2022"` (or choose the appropriate generator for your toolchain).
  - Cross-platform (Ninja/Unix): `cmake -S . -B build -G "Ninja"`.
- Build everything: `cmake --build build --config Release` (or `Debug`).
- Build a single example (single target): `cmake --build build --config Debug --target <target-name>` (target names match the subdirectory names, e.g. `static_template_member`, `opt_overload_inc_dec_deref`).
- Run a built executable: binaries are placed in `build\bin` by the subprojects; run `build\bin\<target-name>.exe` (Windows) or `./build/bin/<target-name>` (Unix).
- Tests: this repository currently does not include a test framework or ctest targets. If tests are added, they will likely be organized per-subproject.
- Linting: no lint or formatting tools are configured here. Apply your preferred tooling externally (clang-format, clang-tidy) if needed.

---

## High-level architecture

- This repository is a collection of small, focused C++ example subprojects demonstrating template- and STL-related concepts.
- The top-level `CMakeLists.txt` sets the global policy:
  - Enforces C++17 as the standard for all subprojects.
  - Detects Windows and adds `/utf-8` compile option and links `DbgHelp.lib` on Win32 builds.
  - Adds each example as a subdirectory (each subdirectory is an independent CMake project that produces an executable).
- Typical subproject structure:
  - `subdir/` contains `main.cpp` and a lightweight `CMakeLists.txt` that defines an executable and sets `RUNTIME_OUTPUT_DIRECTORY` to `${CMAKE_BINARY_DIR}/bin`.
  - Examples are intentionally small and self-contained; treat each as a standalone sample to build and run.

---

## Key conventions and patterns

- Directory naming: subproject directories are named to match the target executable (e.g., `static_template_member` -> target `static_template_member`).
- Output layout: executables are directed to `${CMAKE_BINARY_DIR}/bin`. Use that path to find built artifacts across platforms.
- C++ standard: the repo uses `CMAKE_CXX_STANDARD 17` centrally; avoid per-subproject overrides unless necessary.
- Windows specifics: when running on Windows, the root CMake enforces `/utf-8` and links `DbgHelp.lib` — keep this in mind for tooling and linking behavior.
- Educational examples: source files prioritize clarity and small scope over production build complexity; refactors should preserve the one-example-per-folder approach.

---

## Files to check first when exploring

- `README.md` — brief repo description and starting point.
- `CMakeLists.txt` (root) — global build settings and list of subprojects.
- `<subproject>/CMakeLists.txt` and `<subproject>/main.cpp` — each example’s implementation and build metadata.

---

## AI assistant / tooling files

- No AI assistant configuration files (e.g., `CLAUDE.md`, `AGENTS.md`, `.cursorrules`, `.windsurfrules`, `CONVENTIONS.md`) were detected; add or update these if you integrate other assistants.

---

If changes are made to the build system (adding tests, linters, or CI workflows), update this file so future Copilot sessions can pick up the commands and targets precisely.
