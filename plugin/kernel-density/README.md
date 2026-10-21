# kernel-density plugin

Kernel density plot plugin for DataTransformPro.

## Requirements

- CMake 4.2+
- Qt 6.11 - 6.12 (Core, Gui, Widgets, Test)
- Catch2 3 (only when `BUILD_TESTING` is `ON`, the default)
- SSH access to GitHub: `plugin-api` is fetched with `FetchContent` on the first configure

For Qt, compiler and environment setup (Windows MSVC + Git Bash, or macOS), see
[Setup in the repo README](../../README.md#setup-on-windows-msvc--git-bash).

## Build the plugin

Run from this directory:

```sh
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug --target kernel_density_plugin
```

The post-build step copies `kernel_density_plugin.dylib` (`.dll` on Windows) to `<repo>/pluginLibrary/`.

To skip the test targets (and the Catch2 dependency), add `-DBUILD_TESTING=OFF` when configuring.

## Run the tests


This builds `kernel_density_plugin_test` in `build-debug` and runs it. The entry point is
`test/TestMain.cpp`. It defaults `QT_QPA_PLATFORM` to `offscreen`, so the tests run headless.

To do the same by hand, or to run through CTest:

```sh
cmake --build build-debug --target kernel_density_plugin_test
./build-debug/kernel_density_plugin_test
ctest --test-dir build-debug --output-on-failure
```

Catch2 options work as usual, for example `./build-debug/kernel_density_plugin_test "[Axis]"`.

## Other executables

| Target                  | Purpose                                                        |
|-------------------------|----------------------------------------------------------------|
| `run_chart_demo`        | Shows the demo plots from `test/runner/runDemoPlots.cpp`       |
| `kernel_plugin_runner`  | Loads the built plugin through `QPluginLoader` and plots it    |

`kernel_density_plugin` is a shared library and can't be run directly. In CLion, use the targets above
for run configurations.

## Versioning and releases

The plugin has two versions:

- **Interface version**: `DTP_PLUGIN_VERSION`, defined by the `plugin-api` tag in
  `FetchContent_Declare`. It is used for the plugin IID (`DTP_PLUGIN_INTERFACE` in
  `Q_PLUGIN_METADATA`) and for the interface IIDs in the generated `KernelDensityPlugin.json`, from
  `src/plugin/KernelDensityPlugin.json.in`. It always matches the `Q_DECLARE_INTERFACE` IIDs, so
  never set it in this plugin.
- **Plugin version**: `DTP_KDE_PLUGIN_VERSION` in `CMakeLists.txt`, in `major.minor.patch` form
  (configure fails otherwise). It is used only for `KernelDensityPlugin::version()`, through the
  `DTP_KDE_PLUGIN_VERSION_MAJOR`/`_MINOR`/`_PATCH` compile definitions.

Don't hard-code either version in the json template, headers or `version()`.

### Creating a release

1. If moving to a new `plugin-api` release, update `GIT_TAG` in `FetchContent_Declare` in
   `CMakeLists.txt`.
2. Set `DTP_KDE_PLUGIN_VERSION` in `CMakeLists.txt` to the new plugin version.
3. Build and test a Release build from this directory:

   ```sh
   cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
   cmake --build build-release
   ctest --test-dir build-release --output-on-failure
   ```

   The post-build step copies `kernel_density_plugin.dylib` to `<repo>/pluginLibrary/`.
4. Check the generated `build-release/KernelDensityPlugin.json` shows the new version.
5. Commit, then tag the release with the plugin name and version, and push:

   ```sh
   git commit -am "kernel-density <version>"
   git tag kernel-density-<version>
   git push origin main kernel-density-<version>
   ```
