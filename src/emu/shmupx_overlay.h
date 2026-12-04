// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_overlay.h

    What the ShmupX plugin needs from the engine to work over a running
    game: the text typed in the game window (in-game chat), new control
    bindings and a new monitor or screen mode, applied without reopening
    the game. None of it touches emulation.

    Everything here runs on the main thread (window messages, UI events and
    Lua), so there is no locking.

***************************************************************************/

#ifndef MAME_EMU_SHMUPX_OVERLAY_H
#define MAME_EMU_SHMUPX_OVERLAY_H

#pragma once

#include <string>

class running_machine;

namespace shmupx_overlay {

// UI event loop: a character was typed in the game window
void push_typed_char(char32_t ch);

// emu.shmupx_typed_text: what was typed since the last call, as UTF-8
std::string take_typed_text();

// emu.shmupx_set_input_default: new default sequence of an input type ("P1_BUTTON1"), as the
// controller file sets it at launch. A default is not written back to the game's cfg files, so the
// next launch is again decided by the controller file alone.
bool set_input_default(running_machine &machine, const char *type_token, const char *seq_tokens);

struct display_request
{
	std::string monitor;            // Windows device name (\\.\DISPLAY2); empty: the primary one
	bool fullscreen = false;
};

// emu.shmupx_set_display: asks the window system for another monitor or screen mode
void request_display(std::string monitor, bool fullscreen);

// OSD event loop: the pending request, if any
bool take_display_request(display_request &request);

// OSD event loop: the screen mode or monitor of the game changed ("fullscreen|\\.\DISPLAY2")
void report_shown_display(std::string display);

// emu.shmupx_shown_display: the change since the last call; empty: none
std::string take_shown_display();

} // namespace shmupx_overlay

#endif // MAME_EMU_SHMUPX_OVERLAY_H
