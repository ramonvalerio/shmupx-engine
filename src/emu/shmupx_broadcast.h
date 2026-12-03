// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_broadcast.h

    ShmupX Engine match broadcast (spectator mode), docs/BROADCAST.md.

    Player (-shmupx_broadcast_out <dir>): from the moment the match's start
    state is loaded, every frame's latched input port values go into a
    pre-allocated lock-free ring. A low-priority thread turns them into
    <dir>/stream.bin, which the ShmupX Client uploads. On the emulation
    thread that is one copy per frame: no allocation, lock, system call,
    file or network I/O, logging or save state.

    Viewer (-shmupx_broadcast_in <dir>): loads the same start state and
    replays the match from <dir>/stream.bin (the Client keeps appending to
    it), putting the player's port values into the ports at every latch,
    like MAME's -playback. Desyncs are caught by comparing the score the
    ShmupX plugin reports on both sides at the same frame.

    The hooks below sit in MAME's hot paths, so each is an inline test of
    a flag that stays false unless broadcasting or watching.

***************************************************************************/

#ifndef MAME_EMU_SHMUPX_BROADCAST_H
#define MAME_EMU_SHMUPX_BROADCAST_H

#pragma once

#include <cstdint>
#include <string>

class running_machine;
class ioport_port;

namespace shmupx_broadcast {

extern bool g_recording;        // player: the start state is loaded and frames go into the ring
extern bool g_spectating;       // viewer: the start state is loaded and ports come from the stream
extern bool g_skip_present;     // viewer catching up: emulate and draw, but do not present

// running_machine::run, around the main loop
void start(running_machine &machine);
void stop(running_machine &machine);

// running_machine::handle_saveload: the -state given at launch was loaded from `path`
void initial_state_loaded(running_machine &machine, const std::string &path);

// emu.shmupx_broadcast_score (ShmupX plugin): the run's score changed
void report_score(int64_t score);

void record_frame();
void spectator_override_port(ioport_port &port);
void spectator_frame_latched(running_machine &machine);
void spectator_boundary(running_machine &machine);

// ioport_manager::frame_update, after each port is latched (and after -playback)
inline void port_latched(ioport_port &port)
{
	if (g_spectating)
		spectator_override_port(port);
}

// ioport_manager::frame_update, after every port is latched
inline void ports_latched(running_machine &machine)
{
	if (g_recording)
		record_frame();
	else if (g_spectating)
		spectator_frame_latched(machine);
}

// running_machine::run, after each timeslice
inline void after_timeslice(running_machine &machine)
{
	if (g_spectating)
		spectator_boundary(machine);
}

// video_manager::frame_update: skip the OSD present (the screens are still drawn)
inline bool skip_present()
{
	return g_skip_present;
}

} // namespace shmupx_broadcast

#endif // MAME_EMU_SHMUPX_BROADCAST_H
