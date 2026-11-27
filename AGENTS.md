# Project instructions

ttcards is a video game remake of Triple Triad, a side-game of the
Final Fantasy VIII console game released in 1998 by Square for the
PlayStation (PS1).

- https://github.com/i8degrees/ttcards.git

## Build and test

- Any time a JSON file is updated, ensure that it lints correctly by using
the `json5-validator` tool or a JSON3 with comments parsing enabled.

- `json5 CMakePresets.json && echo $?`
- `json5 vcpkg-configuration.json && echo $?`
- `json5 vcpkg.json && echo $?`

### Dependencies

Ensure the following build dependencies are installed:

- Linux
    - `cmake`, `git`, `clang++`, `vcpkg`
- Windows
    - `cmake.exe`, `git.exe`, `vcpkg.exe`, `cl.exe`
- macOS
    - `cmake`, `git`, `clang++`, `vcpkg`, `brew`

Optional, only when building documentation:

- `doxygen`, `graphviz`

vcpkg should be bootstrapped locally and `VCPKG_ROOT` set so that CMake can
locate the toolchain file at
`$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake`. ttcards dependencies are
managed by vcpkg; see `vcpkg.json` and `vcpkg-configuration.json`. Do
not modify `vcpkg_installed/` directly.

## vcpkg

- This repository checks out the latest version of `vcpkg` via git submodule
at `vendor/vcpkg`. Even if you find another existing copy of `vcpkg`, i.e.:
`VCPKG_ROOT`, you must disregard this and use the vendored version supplied
here.

- bootstrap of vcpkg goes like this -- from this project's repository root:

```bash
git submodule sync
git submodule update --init
vendor/vcpkg/bootstrap-vcpkg.sh
```
Use vcpkg like this:

```bash
vendor/vcpkg/vcpkg version
```

### Configure and build

Generate build files and compile from the project root using CMake presets:

Debug build:

```sh
cmake -S . --preset debug
cmake --build --preset debug
```

Release build:

```sh
cmake -S . --preset release
cmake --build --preset release
```

Build output lands under `build/<presetName>` because the presets set
`binaryDir` to `${sourceDir}/build/${presetName}`.

Temporary debug build:

```sh
cmake -S . --preset debug -B /tmp/ttcards
```

Temporary release build:

```sh
cmake -S . --preset release -B /tmp/ttcards
```

If a custom configuration path is needed:
```sh
# json configuration files
TTCARDS_DIR=$HOME/.config/ttcards
```

### Documentation

To generate the Doxygen HTML documentation, enable the `DOCS` option:

```sh
cmake -S . --preset debug -DDOCS=ON
cmake --build --preset debug
```

### Public API documentation

```shell
cmake -S . --preset <preset> -DBUILD_DOCS=1
cmake --build build/<preset> --target docs
```

Generated docs are in `build/<preset>/docs/html`; Doxygen creates that
directory itself, so it does not need to be created beforehand. LaTeX output
is disabled in `cmake/templates/Doxyfile.in` (`GENERATE_LATEX = NO`); enable
it there and create `build/<preset>/docs/latex` before building the `docs`
target if the LaTeX output is wanted.

## Unit Tests

- No official unit tests exist in this project. nomlib's API is extensively
tested in its repo.

## git commits style

@.github/commit.md

## semantic versioning

@.github/version.md

## Conventions

- All existing source files must be valid C++14 and must be able to compile
using the `clang` toolchain on Linux, macOS, and Windows.

- New source files are permitted to use C++17 (without extensions) **only
if** the build is updated to compile as C++17 on all supported platforms
triplets. Until then, the effective standard remains C++14 because
`cmake/StandardProjectSettings.cmake` sets `CMAKE_CXX_STANDARD 14` and
`CMAKE_CXX_STANDARD_REQUIRED ON`.

- Windows 10 and 11 use Microsoft Visual C++ Build Tools 2022 with the
`clang-cl` dialect. Consult `CMakePresets.json` for the general build
environment.

- ttcards has a wiki at https://github.com/i8degrees/ttcards/wiki of which
is also available as a submodule called `wiki.git` in the repository root.
This path is intended to be a collection of thoughts, ideas, and
experiments that have happened during the life of this project. It should
be considered read-only except by explicit consult for me to review.

- ttcards dependencies should always be handled by `vcpkg`. See also:
`vcpkg.json` and `vcpkg-configuration.json`. The `vcpkg_installed`
directory should never be modified because it is managed by vcpkg.

- Keep public API changes backward compatible.

- Never edit files under the following paths:
`tmp`, `Resources`, `Documentation`, `extra`, `build`, `build.*`

- The `Resources` path is append-only. Do not delete, overwrite, or modify
existing files there; add new files only.

- Prefer CMake presets over the helper scripts in `bin/` for normal builds.
Those scripts exist for historical or platform-specific workflows and
should only be relied on when explicitly requested.

- `compile_commands.json` and `build/` contents are generated. Do not
hand-edit or commit them.

- Do not use ssh key for GPG signing when using `git commit` or `git push` from the agent.

## AI Runtime Artifacts

Whenever a subagent finishes or you complete a review pass, immediately
write the output to disk using the `write` tool:

- **Scout findings & observations:** Save to `.omp/reports/scout/<YYYY-MM-DD>-<topic>.md`
- **Security reviews:** Save to `.omp/reports/security/<YYYY-MM-DD>-<scope>.md`
- **General architectural observations:** Append to `.omp/reports/observations.md`

These directories are gitignored runtime scratch; the artifacts are not
expected to be committed.
