# Changelog

## [Unreleased]

### Build system
- Refactored `CMakePresets.json` to use shared `common`, `vcpkg`, and `clang` base presets and added vcpkg toolchain integration.
- Updated `CMakeLists.txt` for static-linked executables, added the `BUILD_STATIC_EXE` option, and switched to vcpkg-installed `libRocket`, `SDL2`, and `nomlib` discovery.
- Relaxed `cmake/doxygen.cmake` so Doxygen is optional at configure time instead of a fatal error.
- Expanded `vcpkg.json` with license, homepage, maintainers, `supports`, and explicit platform dependencies including `openal-soft`, `sdl2-image`, `sdl2-ttf`, and Wayland support on Linux.
- Derived the `nomlib` include directory from `nomlib_DIR`, removed duplicate `nomlib-core`/`nomlib-system` link entries, fixed `target_compile_definitions` for `TTCARDS_ENABLE_AUDIO_UNIT`, and removed the stale `nomlib` 0.14.0 dependency from `vcpkg.json`.
- Added the `TTCARDS_ENABLE_AUDIO_UNIT` CMake option (enabled by default), added `libsndfile` (`external-libs`) to `vcpkg.json`, resolved `OpenAL`, `SndFile`, and `Vorbis` in `CONFIG` mode, and linked `nomlib-audio`.

### Added
- Added `Resources/SharedSupport/gamecontrollerdb.txt` SDL game controller database resource.
- Added `NOM_GCDB_RESOURCE_FILE` path handling in `src/CMakeLists.txt` and exposed it as `GCDB_RES_FILE` in `version.hpp`.
- Added `__builtin_trap` debug action bound to `F12` in debug builds.
- Added `TTCARDS_ENABLE_AUDIO_PLAYSTOP` compile definition.
- Added shutdown of the game controller subsystem in `Game::~Game`.
- Added mouse wheel and game-controller button bindings to `CardsMenuState`.

### Changed
- Converted `TTCARDS_VERSION_GIT_REV` from a preprocessor macro to a `std::string` constant in `version.hpp.in`.
- Reordered and cleaned up keyboard/controller input mappings in `CardsMenuState`.
- Migrated engine initialization to `nom::init()` with `nom::InitResult` and `nom::InitHints::NO_CHDIR`, exposing `--priority`, `--ratelimit`, and `--no-ratelimit` CLI flags.
- Migrated logging from `nom::SDL2Logger` and `NOM_LOG_TRACE_PRIO` to `nom::ConsoleLogger`, two-argument `NOM_LOG_TRACE(category, priority)`, and built-in `nomlib` log categories in `src/debug.hpp`.
- Replaced direct SDL2 constants (`SDLK_*`, `KMOD_*`, `SDL_WINDOW_OPENGL`, `SDL_TEXTUREACCESS_TARGET`) with `nom::Key`, `nom::KeyMod`, `nom::WINDOW_OPENGL`, and `nom::Texture::Access::RenderTarget`.
- Updated `Game::~Game()` to flush `state()->clear()`, detach `set_input_mapper(nullptr)`, and call `input_mapper.remove_event_handler()` before teardown, and freed `ConfirmationDialogState` responses unconditionally in `CardsMenuState::on_resume()` and `GameOverState::on_resume()`.

### Audio
- Migrated the audio subsystem from legacy pre-v0.14 `nom::AudioDevice`/`nom::Listener`/`nom::SoundBuffer`/`nom::Music` to `nom::audio` v2 (`init_audio`, `shutdown_audio`, `AudioDeviceLocator`, `SoundManager`, and `nom::audio::Sound` for WAV SFX and streaming OGG tracks).
- Added `Game::play_sound()`, `Game::play_music()`, and `Game::stop_music()` helpers, added steady-clock frame-delta `audio_dev_->update()` in `Game::Run()`, migrated mute/pause/volume controls to `IAudioDevice` (normalizing legacy `0..100` `AUDIO_VOLUME` configs to `0.0..1.0`), and updated all state audio call sites.
- Fixed silent audio playback on startup: updated `GameConfig::get_real32()` and `GameConfig::get_real64()` to handle integer-typed `nom::Value` entries (preventing whole-number JSON values such as `"AUDIO_VOLUME": 50.0` from returning `0.0f` and muting master volume), validated loaded sound metadata in `Game::load_sound()`, and flushed `audio_dev_->update(0.0f)` in `Game::play_sound()`/`play_music()` so short SFX attach at `0.0s` with immediate `AL_GAIN`.
- Paused active music tracks (`theme_track_` / `winning_track`) upon entering `PauseState` and resumed them on exit without overriding tracks manually paused beforehand.

### State machine
- Introduced a common `GameState` base class and modernized state creation in `Game::set_state()` from raw `new`/typedef pointer aliases to `std::make_unique`.
- Added `Game::state_machine()` accessor.
- Migrated to the `nom::StateMachine` v2 stack API: registered states via `Game::register_states()` (`nom::StateDescriptor`), started `Game::State` symbols at `1` (`0` reserved for `nom::NO_STATE`), switched transitions to `replace()`, `push_state()`, `pop()`, and `clear()`, updated `on_update()` overrides to return `bool`, and delegated per-state input context management to `StateMachine::set_input_mapper()`.

### Input handling
- Fixed startup crash caused by stale `nomlib` static-library ABI mismatch; debug and debug-dynamic presets now produce working executables.
- Fixed game controllers failing to respond after disconnect/reconnect: load `SharedSupport/gamecontrollerdb.txt` on startup, handle `GAME_CONTROLLER_ADDED` and `GAME_CONTROLLER_REMOVED` in `Game::on_input_event()` to update `Game::joystick_id_` with the newly assigned SDL instance ID (falling back to remaining connected controllers on disconnect), and refresh all stacked `GameState` input contexts in-place across all connected controllers while preserving active/disabled state.

### Filesystem
- Replaced deprecated `nom::File`/`nom::Path` usage with `nom::filesystem::path` and `nom::filesystem::exists`/`current_path` APIs, and improved resource-directory discovery relative to the executable.
- Replaced POSIX-only `::realpath()`/`PATH_MAX` executable path resolution in `Game::Game()` with `nom::filesystem::weakly_canonical()`.

### Documentation
- Added `AGENTS.md` project instructions for automated agents.
- Added `.omp/RULES.md` with the rule that `nomlib.git` is read-only.
- Recorded segfault investigation notes in `wiki/build-logs/segfault_findings.md`.
