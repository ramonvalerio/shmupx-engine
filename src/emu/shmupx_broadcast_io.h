// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_broadcast_io.h

    ShmupX Engine match broadcast: the operating system calls (files the
    Client reads while the engine writes them, thread priority, sleeping).
    Kept apart from emu.h so the Windows headers never meet MAME's.

***************************************************************************/

#ifndef MAME_EMU_SHMUPX_BROADCAST_IO_H
#define MAME_EMU_SHMUPX_BROADCAST_IO_H

#pragma once

#include <cstdint>
#include <cstdio>
#include <string>

namespace shmupx_broadcast::io {

// Opens a file by UTF-8 path that other processes can read (and, for
// reading, keep appending to) while it is open. `write` creates or
// truncates it.
std::FILE *open_shared(const std::string &path, bool write);

// Drops the calling thread below normal priority, so it only runs when the
// emulation thread does not need the core.
void lower_current_thread_priority();

void sleep_ms(int ms);

} // namespace shmupx_broadcast::io

#endif // MAME_EMU_SHMUPX_BROADCAST_IO_H
