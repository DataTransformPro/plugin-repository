# plugin-repository
Free plugins for DataTransformPro application


## Stuff
Imports plugin-api static library

## Plugins

Each plugin under `plugin/<name>` is a standalone CMake project:

| Plugin                       | Output                      |
|------------------------------|-----------------------------|
| `plugin/basic-report`        | `basic_report_plugin`       |
| `plugin/kernel-density`      | `kernel_density_plugin`     |
| `plugin/script-generator-r`  | `script_generator_r_plugin` |

Every build copies the plugin library to `pluginLibrary/`.

## Requirements

- CMake 4.2+
- Ninja
- Qt 6.11 - 6.12 (Core, Gui, Widgets, Test)
- Catch2 3 (only when `BUILD_TESTING` is `ON`, the default)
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

### 3. Catch2 (for the tests)

Install Catch2 3 with [vcpkg](https://github.com/microsoft/vcpkg):

```sh
git clone https://github.com/microsoft/vcpkg C:/vcpkg
C:/vcpkg/bootstrap-vcpkg.bat
C:/vcpkg/vcpkg install catch2:x64-windows
```

To build without the tests, skip this step and configure with `-DBUILD_TESTING=OFF`.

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

# Qt MSVC kit and Catch2. Qt's bin dir is on PATH for the Qt DLLs, which
# the test executables and catch_discover_tests need at run time
export CMAKE_PREFIX_PATH="C:/Qt/6.12.0/msvc2022_64;C:/vcpkg/installed/x64-windows"
export PATH="/c/Qt/6.12.0/msvc2022_64/bin:$PATH"
```

Check that the tools are found:

```sh
cmake --version   # 4.2 or newer
cl                # Microsoft (R) C/C++ Optimizing Compiler ... for x64
ninja --version
```

### 5. MSVC headers and libraries

Outside a Developer Command Prompt, `cl` can't find the C++ and Windows SDK headers and libraries,
because `vcvars64.bat` hasn't set `INCLUDE` and `LIB`. Each plugin's `CMakeLists.txt` therefore
sets them in a block before `project()`:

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
already set up the environment.

## Setup on macOS

Install Qt 6.12 with the Qt Online Installer (the **macOS** component), then install CMake 4.2+,
Ninja and Catch2, e.g. with Homebrew:

```sh
brew install cmake ninja catch2
export CMAKE_PREFIX_PATH="$HOME/Qt/6.12.0/macos"
```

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
