### Requirements
* A C++ compiler with C++ 23 implemented
* Conan 2
* CMake version 3.30 or above
* [Catch2](https://github.com/catchorg/Catch2)

### Setup
#### Release library for use in other projects (WIP)
This setup variant will omit the tests by default and builds the library in debug or release mode.


#### Manual build for modification, extension or testing
First, navigate to the root directory (Xsv) and select or create a conan profile by running:
```bash
conan profile detect --force
```

Then install the sole dependency (Catch2):
```bash
conan install . --output-folder=build/x --build=missing -s build_type=x
```

where x is a build type, either `Release` or `Debug`. 

Finally, configure and build with CMake:
```bash
cmake -S . -B build/x -DCMAKE_TOOLCHAIN_FILE=build/x/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=x
cmake --build build/x --config x
```

where x is a build type, either `Release` or `Debug`. 
