# plugin-repository
Free plugins for DataTransformPro application


## Stuff
Imports plugin-api static library

## Plugins

Each plugin under `plugin/<name>` is a standalone CMake project:

| Plugin                            | Output                           |
|-----------------------------------|----------------------------------|
| `plugin/basic-report`             | `basic_report_plugin`            |
| `plugin/kernel-density`           | `kernel_density_plugin`          |
| `plugin/script-generator-python`  | `script_generator_python_plugin` |
| `plugin/script-generator-r`       | `script_generator_r_plugin`      |

Every build copies the plugin library to `pluginLibrary/`.

## Requirements

- CMake 4.2+
- Ninja
- Qt 6.11 - 6.12 (Core, Gui, Widgets, Test)
- Catch2 3. The tests are always built: each `CMakeLists.txt` forces `BUILD_TESTING` to `ON`
- vcpkg (Windows, to install Catch2)
- SSH access to GitHub: `plugin-api` is fetched with `FetchContent` on the first configure

## Setup on Windows (MSVC + Git Bash)

The plugins are built with MSVC on Windows. The Qt kit and compiler must match: an
`msvc2022_64` Qt kit with the MSVC compiler. Don't use Qt's `mingw_64` kit with MSVC, or the other
way round.

### 1. Visual Studio Build Tools

Install [Visual Studio Build Tools](https://visualstudio.microsoft.com/downloads/) (2022 or 2026)
with the **Desktop development with C++** workload, including:

- MSVC C++ x64/x86 build tools
- Windows 11 SDK
- C++ CMake tools for Windows. This provides CMake 4.x and Ninja.

Qt's MSVC 2022 kit works with both the 2022 (v143) and 2026 compilers.

### 2. Qt

Install Qt with the [Qt Online Installer](https://www.qt.io/download-qt-installer). Under
**Qt 6.12.x**, select:

- **MSVC 2022 64-bit**

Under **Developer and Designer Tools**, select:

- **Ninja**
- **Qt Creator** (optional)

Leave out the other components unless you need them. The CMake that Qt installs
(`Tools/CMake_64`) is 3.30, which is older than the 4.2 the plugins need, so use the CMake from the
Visual Studio Build Tools instead.

### 3. vcpkg and Catch2 (for the tests)

#### vcpkg

1. Open a terminal and clone the [vcpkg](https://github.com/microsoft/vcpkg) repository from GitHub:

   ```bat
   git clone https://github.com/microsoft/vcpkg.git
   ```

2. Go into the cloned folder:

   ```bat
   cd vcpkg
   ```

3. Run the bootstrap script to build the vcpkg executable:

   ```bat
   bootstrap-vcpkg.bat
   ```

4. Set the `VCPKG_ROOT` environment variable to the vcpkg folder path:

   ```bat
   set "VCPKG_ROOT=C:\path\to\vcpkg"
   ```

5. Add vcpkg to your `PATH` so you can run it from any terminal:

   ```bat
   set PATH=%VCPKG_ROOT%;%PATH%
   ```

6. (Optional) To make the environment variable changes permanent, set them in the Windows System
   Environment Variables panel. For Git Bash, add them to `~/.bashrc` instead (see step 4).
7. Open a new terminal and check the installation:

   ```bat
   vcpkg help
   ```

#### Catch2

Install Catch2 3 with vcpkg:

```sh
vcpkg install catch2:x64-windows
```

This step is required. The tests are always built, so configure fails without Catch2.

### 4. Git Bash environment

Add these lines to `~/.bashrc`, changing the versions and install folders to match your machine. Then
open a new Git Bash window, or run `source ~/.bashrc`.

```sh
# CMake from Visual Studio Build Tools
export PATH="/c/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin:$PATH"

# MSVC compiler (x64 host, x64 target)
export PATH="/c/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/VC/Tools/MSVC/14.51.36231/bin/Hostx64/x64:$PATH"

# Ninja build tool (from Qt)
export PATH="/c/Qt/Tools/Ninja:$PATH"
export CMAKE_GENERATOR=Ninja

# vcpkg
export VCPKG_ROOT="C:/vcpkg"
export PATH="/c/vcpkg:$PATH"

# Qt's bin dir is on PATH for the Qt DLLs, which the test executables and
# catch_discover_tests need at run time. CMakeLists.txt finds the Qt kit and
# Catch2 itself (see step 5)
export PATH="/c/Qt/6.12.0/msvc2022_64/bin:$PATH"
```

Check that the tools are found:

```sh
cmake --version   # 4.2 or newer
cl                # Microsoft (R) C/C++ Optimizing Compiler ... for x64
ninja --version
```

### 5. MSVC compiler, Qt kit and Catch2 paths

Outside a Developer Command Prompt, `cl` can't find the C++ and Windows SDK headers and libraries,
because `vcvars64.bat` hasn't set `INCLUDE` and `LIB`. Each plugin's `CMakeLists.txt` therefore
sets them in a block before `project()`. The same block pins the C and C++ compilers to MSVC's
`cl.exe`, so an IDE can't fall back to its own bundled compiler (e.g. CLion's MinGW, which can't
link against the `msvc2022_64` Qt kit or the vcpkg `x64-windows` packages):

```cmake
set(MSVC_TOOLS_DIR "C:/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/VC/Tools/MSVC/14.51.36231")
set(WINSDK_DIR "C:/Program Files (x86)/Windows Kits/10")
set(WINSDK_VERSION "10.0.26100.0")
```

If your MSVC or Windows SDK version is different, update these three lines in every plugin. A Visual
Studio update changes the MSVC folder name. To find your versions, list these folders:

```sh
ls "/c/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/VC/Tools/MSVC"
ls "/c/Program Files (x86)/Windows Kits/10/Include"
```

When you build from an "x64 Native Tools Command Prompt", the block is skipped, because vcvars has
already set up the environment and put `cl` first on `PATH`.

A second block adds the Qt kit and the vcpkg packages to `CMAKE_PREFIX_PATH`, so `find_package`
finds Qt and Catch2 without any environment variables:

```cmake
list(APPEND CMAKE_PREFIX_PATH
        "C:/Qt612b/6.12.0/msvc2022_64"
        "C:/Users/smerz/tool/vcpkg/installed/x64-windows")
```

If Qt or vcpkg is installed somewhere else, update these two paths in every plugin.

### 6. CLion

CLion's default toolchain is its bundled MinGW. The plugins override the compiler (see step 5), but a
`cmake-build-*` folder first configured with MinGW keeps that compiler in its cache. Delete the
folder before reconfiguring. Use CLion's **Visual Studio** toolchain with CMake 4.2 or newer (Qt's
bundled CMake 3.30 is too old).

## Setup on macOS

Install Qt 6.12 with the Qt Online Installer (the **macOS** component), then install CMake 4.2+,
Ninja and Catch2, e.g. with Homebrew:

```sh
brew install cmake ninja catch2
export CMAKE_PREFIX_PATH="$HOME/Qt/6.12.0/macos"
```

## Setup on Linux

Install a compiler, Ninja, Catch2 and the OpenGL headers that Qt Gui needs:

```sh
sudo apt install build-essential ninja-build catch2 libgl1-mesa-dev
```

The `catch2` package must be version 3 (`apt show catch2`).

The CMake in apt may be older than 4.2. Check with `cmake --version`, and if it is too old, install
it with snap instead:

```sh
sudo snap install cmake --classic
```

Install Qt 6.12 with the [Qt Online Installer](https://www.qt.io/download-qt-installer) (the
**Desktop gcc 64-bit** component) into the default `~/Qt` folder. Each plugin's `CMakeLists.txt`
adds `~/Qt/6.12.0/gcc_64` to `CMAKE_PREFIX_PATH`, so CMake picks it over the older Qt from apt. If Qt
is installed somewhere else, update that path in every plugin.

## Build

To build every plugin, run this from the repo root:

```sh
./build_plugins.sh            # Release; also Debug, RelWithDebInfo, MinSizeRel
```

To build one plugin, run this from `plugin/<name>`:

```sh
cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
ctest --test-dir build/release --output-on-failure
```

Notes:

- On Windows, keep build folders short and inside the plugin (e.g. `build/release`). MSVC object
  file paths have a length limit, and a deep build folder can exceed it.
- If a build folder was first configured with another generator or Qt kit, delete it before
  reconfiguring.
- Include plugin-api headers as `"dtp/..."`. Never use a relative path into another plugin's build
  folder, which IDE auto-imports sometimes insert.
