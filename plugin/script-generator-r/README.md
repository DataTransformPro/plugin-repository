# script-generator-r plugin

R script generator plugin for DataTransformPro. It implements `ScriptPluginInterface` and writes
an R script into a `QTextDocument` from a `ScriptSpec` and the file's `FileReport`. The script loads
the libraries and data, converts the column types, summarises the file, defines the statistics
functions and column variables, and prints the outputs.

- `src/generator/RScriptGenerator`: builds the script section by section
- `src/generator/RScriptWriter`: accumulates R source line by line, handling block indentation and
  quoting

## Requirements

- CMake 4.2+
- Qt 6.11 - 6.12 (Core, Gui, Widgets, Test)
- Catch2 3. The tests are always built
- SSH access to GitHub: `plugin-api` is fetched with `FetchContent` on the first configure

For Qt, compiler and environment setup (Windows MSVC + Git Bash, or macOS), see
[Setup in the repo README](../../README.md#setup-on-windows-msvc--git-bash).

## Build the plugin

Run from this directory:

```sh
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug --target script_generator_r_plugin
```

The post-build step copies `script_generator_r_plugin.dylib` (`.dll` on Windows) to
`<repo>/pluginLibrary/`.

`CMakeLists.txt` forces `BUILD_TESTING` to `ON`, so the test targets are always configured and
`-DBUILD_TESTING=OFF` has no effect.

## Run the tests

The test executable is `script_generator_r_plugin_test`, with its entry point in
`src/test/TestMain.cpp`. It defaults `QT_QPA_PLATFORM` to `offscreen`, so the tests run headless.

```sh
cmake --build build-debug --target script_generator_r_plugin_test
./build-debug/script_generator_r_plugin_test
ctest --test-dir build-debug --output-on-failure
```

Catch2 options work as usual, for example `./build-debug/script_generator_r_plugin_test "[RScriptWriter]"`.

`script_generator_r_plugin` is a shared library and can't be run directly.

## Versioning and releases

The plugin has two versions:

- **Interface version**: `DTP_PLUGIN_VERSION`, defined by the `plugin-api` tag in
  `FetchContent_Declare`. It is used for the interface IIDs in the generated `RScriptGenerator.json`,
  from `src/plugin/RScriptPlugin.json.in`. It always matches the `Q_DECLARE_INTERFACE` IIDs, so
  never set it in this plugin.
- **Plugin version**: `DTP_R_SCRIPT_GENERATOR_VERSION` in `CMakeLists.txt`, in `major.minor.patch`
  form (configure fails otherwise). It is used only for `RScriptPlugin::version()`, through the
  `DTP_R_SCRIPT_GENERATOR_VERSION_MAJOR`/`_MINOR`/`_PATCH` compile definitions.

Don't hard-code either version in the json template, headers or `version()`.

### Creating a release

1. If moving to a new `plugin-api` release, update `GIT_TAG` in `FetchContent_Declare` in
   `CMakeLists.txt`.
2. Set `DTP_R_SCRIPT_GENERATOR_VERSION` in `CMakeLists.txt` to the new plugin version.
3. Build and test a Release build from this directory:

   ```sh
   cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
   cmake --build build-release
   ctest --test-dir build-release --output-on-failure
   ```

   The post-build step copies the plugin library to `<repo>/pluginLibrary/`.
4. Check the generated `build-release/RScriptGenerator.json` shows the new version.
5. Commit, then tag the release with the plugin name and version, and push:

   ```sh
   git commit -am "script-generator-r <version>"
   git tag script-generator-r-<version>
   git push origin main script-generator-r-<version>
   ```
