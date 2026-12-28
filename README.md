# DON

## Native C++ tests

Run from the repository root with a C++17 compiler, Make and CMake 3.25+.
If using the local CMake installation, run `source .venv/bin/activate` first.
To recreate it, run `uv venv .venv` and `uv pip install 'cmake>=3.25,<4'`.

```sh
cmake -S . -B build/tests -DCMAKE_BUILD_TYPE=Debug
cmake --build build/tests -j4
ctest --test-dir build/tests --output-on-failure
```

Repeat the last two commands after edits. Use `ctest --test-dir build/tests -R Greeter`
to run just the greeting tests. CMake uses an installed GoogleTest package
when available and otherwise downloads GoogleTest 1.17.0 on first configure.
These tests run without Godot, godot-cpp or SCons.

## Godot 4.7 integration

Close the editor before rebuilding. On Linux x86_64, run the following
with Python 3, SCons and CMake available.

```sh
git submodule update --init --recursive
scons -j6
godot --headless --editor --quit-after 60
godot --headless --script res://tests/test_don.gd
```

The editor scan discovers `don.gdextension` on first launch. Opening the
project in the editor also performs this scan. After C++ edits, rerun SCons
and the script. SCons builds the native archive with CMake in a separate
directory with tests disabled. For a release build use
`scons target=template_release -j6`. The current CMake invocation assumes a
native host build. Cross-compiling requires a matching CMake toolchain.

## Adding a calculation

1. Declare the API in `native/include/don/` and implement it in `native/src/`.
   Add new source files to `don_core` in `native/CMakeLists.txt`.
2. Exercise the API directly in `native/tests/`. Add new test files to
   `don_core_tests` in `native/tests/CMakeLists.txt`. GoogleTest provides main.
3. In `src/`, convert Godot types, call the API and bind the method in
   `_bind_methods()`. Register new wrapper classes in `src/register_types.cpp`.
4. Check the GDScript-facing API in `tests/test_don.gd`.

```gdscript
var greeter := DonGreeter.new()
print(greeter.greet("Jack")) # Hello, Jack! Greetings from C++.
```
