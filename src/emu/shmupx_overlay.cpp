// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_overlay.cpp

    See shmupx_overlay.h.

***************************************************************************/

#include "emu.h"
#include "shmupx_overlay.h"

#include "input.h"
#include "unicode.h"

#include <cstring>
#include <utility>

namespace shmupx_overlay {

namespace {

// Typed text nobody reads (no chat on screen) must not grow without bound.
constexpr size_t MAX_TYPED_BYTES = 1024;

std::string g_typed;
std::string g_shown_monitor;
display_request g_display;
bool g_display_pending = false;

} // anonymous namespace


void push_typed_char(char32_t ch)
{
	if (g_typed.size() >= MAX_TYPED_BYTES)
		g_typed.clear();
	g_typed += utf8_from_uchar(ch);
}

std::string take_typed_text()
{
	return std::exchange(g_typed, std::string());
}

bool set_input_default(running_machine &machine, const char *type_token, const char *seq_tokens)
{
	if (!type_token || !seq_tokens)
		return false;
	int player = 0;
	ioport_type const type = machine.ioport().token_to_input_type(type_token, player);
	if (type == IPT_UNKNOWN)
		return false;
	input_seq seq;
	if (std::strcmp(seq_tokens, "NONE") != 0)
	{
		machine.input().seq_from_tokens(seq, seq_tokens);
		if (!seq.is_valid())
			return false;
	}
	machine.ioport().shmupx_set_type_default(type, player, seq);
	return true;
}

void request_display(std::string monitor, bool fullscreen)
{
	g_display.monitor = std::move(monitor);
	g_display.fullscreen = fullscreen;
	g_display_pending = true;
}

bool take_display_request(display_request &request)
{
	if (!g_display_pending)
		return false;
	g_display_pending = false;
	request = g_display;
	return true;
}

void report_shown_monitor(std::string monitor)
{
	g_shown_monitor = std::move(monitor);
}

std::string take_shown_monitor()
{
	return std::exchange(g_shown_monitor, std::string());
}

} // namespace shmupx_overlay
