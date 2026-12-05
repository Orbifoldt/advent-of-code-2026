This project is me learning C++. I'm using C++23, Conan, CMake and Visual Studio MSVC. Not using any AI coding tools for writing code, just some intermittent chat to ask about C++ as a language.

# Add a puzzle day

Run `python new_day.py 2` (only vibe-coded part of this repo) to create `src/day02/solve.h`, `src/day02/solve.cpp`, `inputs/day02.txt`, and
`tests/day02_tests.cpp`, then registers the solver and tests with CMake and adds
day 2 to the executable's dispatch. 

# Build and run

Using a Developer PowerShell terminal, build using:

```powershell
cmake --preset conan-default
```
```powershell
cmake --build --preset conan-debug
```

The executable is generated under `./build/Debug/Debug/`

# Setup
Writing it down as it was a bit of pain for me to figure out...

## Configure Conan

Check that Conan has a default profile:

```powershell
conan profile detect --force
```

Inspect the detected profile:

```powershell
conan profile show -pr default
```

Then check that: `compiler=msvc`

## Install dependencies
```powershell
conan install . -of build/Debug -s:h build_type=Debug -s:h compiler.cppstd=23 --build=missing
```


## Configure CLion
Set the toolchain in: **Settings -> Build, Execution, Deployment -> Toolchains**

Configure:
- Toolchain: Visual Studio
- Visual Studio installation: Visual Studio 2026 Build Tools

### CMake profile

In Build, Execution, Deployment go to CMake, configure a custom profile with:
- Name: `Debug-MSVC`
- Toolchain: Visual Studio
- Generator: `Visual Studio 18 2026`
- Build type: `Debug`
- Build directory: `build/Debug`

Add the following CMake options:

```text
-DCMAKE_CONFIGURATION_TYPES=Debug
-DCMAKE_TOOLCHAIN_FILE=<project-directory>/build/Debug/conan_toolchain.cmake
```
