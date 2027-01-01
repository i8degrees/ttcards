# Changelog

## [Unreleased]

### Changed
- Updated the `--version` banner in `Game::Game()` to print `TTcards vX.Y.Z git #<rev> DEBUG|RELEASE`.
- Removed the unused `libRocket_FOUND` fallback check in `CMakeLists.txt` and the obsolete commented-out `TTCARDS_VERSION_GIT_REV` macro in `cmake/templates/version.hpp.in`.

## [v0.12.0] - 2026-12-30

### Added
- Added Linux port support with CMake presets (`CMakePresets.json`) using shared `common`, `vcpkg`, and `clang` base presets and vendored `vcpkg` submodule integration (`vendor/vcpkg`).
- Added the `TTCARDS_ENABLE_AUDIO_UNIT` CMake option (enabled by default), `BUILD_STATIC_EXE` option, and explicit `vcpkg.json` platform dependencies (`openal-soft`, `libsndfile[external-libs]`, `sdl2[wayland]`, `sdl2-image[tiff]`, `sdl2-ttf`, `librocket`).
- Added `Resources/SharedSupport/gamecontrollerdb.txt` SDL game controller database resource and `NOM_GCDB_RESOURCE_FILE` / `GCDB_RES_FILE` path handling in `version.hpp`.
- Added `Game::play_sound()`, `Game::play_music()`, and `Game::stop_music()` helpers for the `nom::audio` v2 API, and paused/resumed active music tracks (`theme_track_` / `winning_track`) in `PauseState` without overriding manually paused tracks.
- Added common `GameState` base class, `Game::state_machine()` accessor, mouse wheel and game-controller button bindings in `CardsMenuState`, game controller subsystem shutdown in `Game::~Game()`, `__builtin_trap` debug action (`F12` in debug builds), and `TTCARDS_ENABLE_AUDIO_PLAYSTOP`.
- Added `AGENTS.md` (including the GitFlow + SemVer release preparation workflow), `.github/commit.md`, `.github/version.md`, `.omp/RULES.md`, and `wiki/build-logs/segfault_findings.md`.

### Changed
- Migrated `ttcards` to the `nomlib` v0.15.2 API:
  - Engine initialization via `nom::init()` (`nom::InitResult`, `nom::InitHints::NO_CHDIR`, `--priority`, `--ratelimit`, `--no-ratelimit`).
  - Logging via `nom::ConsoleLogger`, two-argument `NOM_LOG_TRACE(category, priority)`, and built-in `nomlib` log categories in `src/debug.hpp`.
  - Direct SDL2 constants (`SDLK_*`, `KMOD_*`, `SDL_WINDOW_OPENGL`, `SDL_TEXTUREACCESS_TARGET`) replaced with `nom::Key`, `nom::KeyMod`, `nom::WINDOW_OPENGL`, and `nom::Texture::Access::RenderTarget`.
  - Filesystem API migrated from deprecated `nom::File`/`nom::Path` and POSIX `::realpath()`/`PATH_MAX` to `nom::filesystem::path`, `exists()`, `current_path()`, and `weakly_canonical()`.
  - State machine migrated to `nom::StateMachine` v2 stack API (`Game::register_states()`, `nom::StateDescriptor`, `replace()`, `push_state()`, `pop()`, `clear()`, `bool on_update()`, `StateMachine::set_input_mapper()`, and `std::make_unique`).
- Migrated audio subsystem from legacy pre-v0.14 `nom::AudioDevice`/`Listener`/`SoundBuffer`/`Music` to `nom::audio` v2 (`init_audio`, `shutdown_audio`, `AudioDeviceLocator`, `SoundManager`, `nom::audio::Sound` for WAV SFX and streaming OGG tracks, steady-clock `audio_dev_->update()`, and normalized `0.0..1.0` volume controls).
- Derived the `nomlib` include directory from `nomlib_DIR`, resolved `OpenAL`, `SndFile`, and `Vorbis` in `CONFIG` mode, removed duplicate `nomlib-core`/`nomlib-system` link entries, relaxed `cmake/doxygen.cmake` so Doxygen is optional, and converted `TTCARDS_VERSION_GIT_REV` to `std::string`.
- Updated `Game::~Game()` teardown order (`state()->clear()`, `set_input_mapper(nullptr)`, `input_mapper.remove_event_handler()`) and reordered/cleaned up keyboard/controller input mappings in `CardsMenuState`.

### Fixed
- Fixed silent audio playback on startup by updating `GameConfig::get_real32()` and `GameConfig::get_real64()` to handle integer-typed `nom::Value` entries (such as `"AUDIO_VOLUME": 50.0`), validating loaded sound metadata in `Game::load_sound()`, and flushing `audio_dev_->update(0.0f)` in `Game::play_sound()`/`play_music()` so short SFX attach at `0.0s` with immediate `AL_GAIN`.
- Fixed game controllers failing to respond after disconnect/reconnect by loading `SharedSupport/gamecontrollerdb.txt` on startup, updating `Game::joystick_id_` on `GAME_CONTROLLER_ADDED`/`GAME_CONTROLLER_REMOVED` (falling back to remaining connected controllers), and refreshing all stacked `GameState` input contexts in-place across all connected controllers while preserving active/disabled state.
- Fixed startup crash caused by stale `nomlib` static-library ABI mismatch and freed `ConfirmationDialogState` responses unconditionally in `CardsMenuState::on_resume()` and `GameOverState::on_resume()`.
- Fixed configuration path search precedence in `Game::init_config_paths()`.
