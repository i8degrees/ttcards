/******************************************************************************

  TTcards - Triple Triad remake

Copyright (c) 2013, 2014 Jeffrey Carpenter <i8degrees@gmail.com>
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

******************************************************************************/
#include "PauseState.hpp"

#include "helpers.hpp"

// Forward declarations
#include "Game.hpp"

using namespace nom;

namespace tt {

PauseState::PauseState(nom::SDLApp* object) :
  tt::GameState( object, Game::State::Pause, "PauseState" )
{
  NOM_LOG_TRACE( TTCARDS_LOG_CATEGORY_TRACE_STATES, NOM_LOG_PRIORITY_DEBUG );
}

PauseState::~PauseState()
{
  NOM_LOG_TRACE( TTCARDS_LOG_CATEGORY_TRACE_STATES, NOM_LOG_PRIORITY_DEBUG );
}

void PauseState::on_init(nom::void_ptr data)
{
  NOM_LOG_TRACE( TTCARDS_LOG_CATEGORY_TRACE_STATES, NOM_LOG_PRIORITY_DEBUG );

  if( this->game->pause_window_.set_context(&this->game->gui_window_) == false )
  {
    NOM_LOG_CRIT( TTCARDS_LOG_CATEGORY_APPLICATION, "Could set GUI desktop." );
    // return false;
  }

  const auto GUI_PAUSE =
    this->game->res_cfg_->get_string("GUI_PAUSE");
  if( this->game->pause_window_.load_document_file(GUI_PAUSE) == false ) {
    NOM_LOG_CRIT( TTCARDS_LOG_CATEGORY_APPLICATION,
                  "Could not load resource from file:", GUI_PAUSE );
    exit(NOM_EXIT_FAILURE);
    // return false;
  }

  // ...Render a darkened overlay for this state as a nice visual cue...
  this->overlay_sprite_ = nom::make_unique<Sprite>();
  if( this->overlay_sprite_ != nullptr ) {
    this->overlay_sprite_->init_with_color(Color4i::Black, SCREEN_RESOLUTION);
    this->overlay_sprite_->set_position(Point2i::zero);
    this->overlay_sprite_->set_color_blend_mode(BlendMode::BLEND_MODE_BLEND);
    this->overlay_sprite_->set_alpha(128); // 50% opacity
  }

  this->blink_update.start();

  this->install_input_bindings();

  // Stop updating animations and do not show the game cursor
  this->game->actions_.pause();
  this->game->cursor_->set_frame(INTERFACE_CURSOR_HIDDEN);

#if defined(TTCARDS_ENABLE_AUDIO)
  if( this->game->audio_dev_ != nullptr ) {
    if( this->game->theme_track_ != nullptr &&
        this->game->audio_dev_->playback_state(this->game->theme_track_) ==
          nom::audio::SOURCE_STATE_PLAYING )
    {
      this->game->audio_dev_->pause(this->game->theme_track_);
      this->paused_theme_track_ = true;
    }

    if( this->game->winning_track != nullptr &&
        this->game->audio_dev_->playback_state(this->game->winning_track) ==
          nom::audio::SOURCE_STATE_PLAYING )
    {
      this->game->audio_dev_->pause(this->game->winning_track);
      this->paused_winning_track_ = true;
    }
  }
#endif

  this->game->pause_window_.set_title_text("PAUSE");
  this->game->pause_window_.set_message_text( tt::version_string() );
  this->game->pause_window_.show();
}

void PauseState::init_input_bindings(nom::InputActionMapper& state)
{
  auto pause_game( [=](const nom::Event& evt) {
    this->game->state_machine().pop();
  });

  // ...Keyboard mappings ...
  state.insert("pause_game", nom::KeyboardAction(nom::Key::P), pause_game);

  // ...Joystick mappings ...
  for( const auto joystick_id : this->game->connected_controller_ids() ) {
    state.insert( "pause_game", nom::GameControllerButtonAction(joystick_id,
                  nom::GameController::BUTTON_START), pause_game );
  }
}

void PauseState::on_exit(nom::void_ptr data)
{
  NOM_LOG_TRACE( TTCARDS_LOG_CATEGORY_TRACE_STATES, NOM_LOG_PRIORITY_DEBUG );

  this->game->pause_window_.close();

  Rocket::Core::Factory::ClearStyleSheetCache();
  Rocket::Core::Factory::ClearTemplateCache();

  // Resume updating animations and show the game cursor
  this->game->cursor_->set_frame(INTERFACE_CURSOR_SHOWN);
  this->game->actions_.resume();

#if defined(TTCARDS_ENABLE_AUDIO)
  if( this->game->audio_dev_ != nullptr ) {
    if( this->paused_theme_track_ &&
        this->game->theme_track_ != nullptr &&
        this->game->audio_dev_->playback_state(this->game->theme_track_) ==
          nom::audio::SOURCE_STATE_PAUSED )
    {
      this->game->audio_dev_->set_playback_state(
        this->game->theme_track_, nom::audio::SOURCE_STATE_PLAYING );
    }
    this->paused_theme_track_ = false;

    if( this->paused_winning_track_ &&
        this->game->winning_track != nullptr &&
        this->game->audio_dev_->playback_state(this->game->winning_track) ==
          nom::audio::SOURCE_STATE_PAUSED )
    {
      this->game->audio_dev_->set_playback_state(
        this->game->winning_track, nom::audio::SOURCE_STATE_PLAYING );
    }
    this->paused_winning_track_ = false;
  }
#endif
}

void PauseState::on_pause(nom::void_ptr data)
{
  NOM_LOG_TRACE( TTCARDS_LOG_CATEGORY_TRACE_STATES, NOM_LOG_PRIORITY_DEBUG );
}

void PauseState::on_resume(nom::void_ptr data)
{
  NOM_LOG_TRACE( TTCARDS_LOG_CATEGORY_TRACE_STATES, NOM_LOG_PRIORITY_DEBUG );
}

bool PauseState::on_event(const nom::Event& ev)
{
  if( ev.type == nom::Event::GAME_CONTROLLER_ADDED ||
      ev.type == nom::Event::GAME_CONTROLLER_REMOVED )
  {
    return GameState::on_event(ev);
  }

  return true;
}

bool PauseState::on_update(nom::real32 delta_time)
{
  this->game->pause_window_.set_title_text("PAUSE");

  if( this->blink_update.ticks() > 800 ) {
    this->blink_update.stop();
    this->game->pause_window_.set_title_text("");
    this->blink_text = true;
  }

  this->game->gui_window_.update();

  this->game->window.update();

  return false;
}

void PauseState::on_draw(nom::RenderWindow& target)
{
  TT_RENDER_SPRITE(this->overlay_sprite_);

  this->game->gui_window_.draw();

  if( this->blink_text == true ) {
    this->game->pause_window_.set_title_text("");
    this->blink_update.start();
    this->blink_text = false;
  }
}

} // namespace tt
