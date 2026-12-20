# Xsv
A C++ library to read *-separated values files.

### Requirements
* A C++ compiler with C++ 23 implemented
* CMake version 3.30 or above
* Only for the tests: Conan 2, which fetches [Catch2](https://github.com/catchorg/Catch2)

Run all commands from the root directory (Xsv).

### Install
```bash
cmake --preset release
cmake --build --preset release
cmake --install build/release --prefix ~/.local
```

Without `--prefix`, the library is installed system-wide (`/usr/local` on Linux), which usually requires `sudo`.

### Use in another CMake project
```cmake
find_package(Xsv 0.0.1 REQUIRED)
target_link_libraries(my_app PRIVATE Xsv::Xsv)
```

```cpp
#include <xsv_parser.hpp>

auto result = Xsv::XsvParser("data.csv", ',').parse();
```

If CMake can't find Xsv, pass the prefix you installed to: `-DCMAKE_PREFIX_PATH=$HOME/.local`.

### Develop
Once, to fetch Catch2 and configure:
```bash
conan profile detect --exist-ok
conan install . --output-folder=build/conan --build=missing -s build_type=Debug
cmake --preset dev
```

Build:
```bash
cmake --build --preset dev
```

Test (doesn't rebuild, so build first):
```bash
ctest --preset dev
ctest --preset dev -R "quote"   # only tests whose name matches
```
