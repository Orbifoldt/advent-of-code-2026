This project is me learning C++. I'm using C++23, Conan, CMake and Visual Studio MSVC. Not using any AI coding tools for writing code, just some intermittent chat to ask about C++ as a language.

# Add a puzzle day

Run `python new_day.py 2` (only vibe-coded part of this repo) to create `src/day02/solve.h`, `src/day02/solve.cpp`, `inputs/day02.txt`, and
`tests/day02_tests.cpp`, then registers the solver and tests with CMake and adds
day 2 to the executable's dispatch. 

# Results
```
# Solution for day 1

Part 1: 112105312
 >> Execution time: 1.2383ms

Part 2: 142554384
 >> Execution time: 1.1428ms


# Solution for day 2

Part 1: 3544
 >> Execution time: 0.421ms

Part 2: 5683
 >> Execution time: 0.6867ms


# Solution for day 3

Part 1: 343
 >> Execution time: 8.0796ms

Part 2: 1413
 >> Execution time: 32.0155ms


# Solution for day 4

Part 1: 8048
 >> Execution time: 1.9298ms

Part 2: 1846
 >> Execution time: 1.7197ms


# Solution for day 5

Part 1: 24948
 >> Execution time: 0.676ms

Part 2: 37933554
 >> Execution time: 4.3401ms


# Solution for day 6

Part 1: 854
 >> Execution time: 188.301ms

Part 2: 45,57
 >> Execution time: 0.2103ms


# Solution for day 7

Part 1: 14998,12951
 >> Execution time: 154.26ms

Part 2: 17145,11085
 >> Execution time: 151.106ms


# Solution for day 8

Part 1: sgpnwrsgjdgpdrsg
 >> Execution time: 0.3414ms

Part 2: wrrdpgjdnwgsgjdn
 >> Execution time: 0.2438ms


# Solution for day 9

Part 1: 7917554176
 >> Execution time: 2.8302ms

Part 2: 8650695882
 >> Execution time: 129.528ms


# Solution for day 10

Part 1: 42378592256
 >> Execution time: 4.4772ms

Part 2: 901710108
 >> Execution time: 1372.84ms


# Solution for day 11

Part 1: 38347073
 >> Execution time: 0.4236ms

Part 2: 144549295777798
 >> Execution time: 564.696ms


# Solution for day 12

Part 1: 918417571642790
 >> Execution time: 402.758ms

Part 2: 0
 >> Execution time: 0.2377ms

```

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
