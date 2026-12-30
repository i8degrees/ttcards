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

## Release Preparation Workflow

When tasked with preparing a release, follow this GitFlow + Semantic Versioning workflow strictly. Rules in `@.github/version.md` and `@.github/commit.md` apply to every step.

### 1. Branch & State Verification

1. Ensure `git status` is clean with zero untracked or uncommitted files.
2. Sync `master` and `dev` with `origin`:

```shell
git checkout master && git pull origin master
git checkout dev && git pull origin dev
```

3. Inspect commits since the latest tag (`git describe --tags --abbrev=0`) to determine the next version (`MAJOR.MINOR.PATCH`) per `@.github/version.md`:

	- `feat!`: or `BREAKING CHANGE:` footer -> **MAJOR** (`X.0.0`) (*Note: public API changes in `ttcards` must remain source-compatible unless explicitly authorized*).
	- `feat:` -> **MINOR** (`x.Y.0`)
	- `fix:` / `perf:` -> **PATCH** (`x.y.Z`)

### 2. Cut Release Branch & Bump Version

1. Cut the release branch from `dev` without a `v` prefix:

```shell
git checkout -b release/X.Y.Z dev
```

2. Update the canonical version number in `cmake/project_version.cmake` so CMake propagates `X.Y.Z` across the build and generated headers.

3. Update `CHANGELOG.md` (if present) under `## [vX.Y.Z] - YYYY-MM-DD`, grouping commits by `Breaking Changes`, `Added`, `Fixed`, and `Changed`.

### 3. Build & Quality Gates (Mandatory)

Before committing or merging, configure and verify both debug and release presets using the vendored `vcpkg` toolchain:

```shell
cmake -S . --preset debug -DCMAKE_INSTALL_PREFIX
cmake --build build/debug --target all -j$(nproc)

cmake -S . --preset release-dynamic -DCMAKE_INSTALL_PREFIX=
cmake --build build/release-dynamic --target all -j$(nproc)
```

2. **Example Smoke Checks**: Verify all JSON files validate with `json5` or `json` with comments support in the file spec.

3. **Docs Check**: If public headers changed, verify Doxygen builds cleanly (`cmake -S . --preset release-dynamic -DBUILD_DOCS=1 && cmake --build build/release-dynamic --target docs`). Do not stage or commit anything inside `docs/` or `build/`.

### 4. Commit, Merge Locally & Tag

1. Commit the version bump and changelog on `release/X.Y.Z` following the
**50/72 rule** (`@.github/commit.md`):

```shell
git add cmake/project_version.cmake CHANGELOG.md
git commit -m "chore(release): prepare vX.Y.Z"
```

2. Merge `release/X.Y.Z` locally into `master` with `--no-ff` and create an **annotated** `v`-prefixed tag:

```shell
git checkout master
git merge --no-ff release/X.Y.Z -m "chore(release): merge release/X.Y.Z into master"
git tag -a vX.Y.Z -m "Release vX.Y.Z"
```

3. Back-merge `release/X.Y.Z` locally into `dev` so `dev` receives the updated `cmake/project_version.cmake` and changelog, then delete the temporary release branch:

```shell
git checkout dev
git merge --no-ff release/X.Y.Z -m "chore(release): back-merge release/X.Y.Z into dev"
git branch -d release/X.Y.Z
```

4. Push `master`, `dev`, and the `vX.Y.Z` tag **only when explicitly authorized by the user**:

```shell
git push origin master dev --follow-tags
```

### 5. Release Guardrails

- **Off-Limits Paths**: Never stage or commit changes in `tmp`, `docs`, `extra`, `build*`, `vcpkg_installed`, or `wiki.git`.

- **Runtime Reports**: Save any release verification or audit notes to `.omp/reports/` (gitignored) rather than leaving scratch files in the repo.

- **Immutability**: Never delete, move, or force-push an existing tag (`@.github/version.md` §3).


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
