// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_broadcast_io.cpp

    ShmupX Engine match broadcast: operating system calls.

***************************************************************************/

#include "shmupx_broadcast_io.h"

#include <chrono>
#include <thread>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <share.h>
#else
#include <pthread.h>
#include <sched.h>
#endif

namespace shmupx_broadcast::io {

std::FILE *open_shared(const std::string &path, bool write)
{
#ifdef _WIN32
	// MAME paths are UTF-8; the ANSI _fsopen would break on a user folder with accents
	int const length = MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, nullptr, 0);
	if (length <= 0)
		return nullptr;
	std::wstring wide(size_t(length), L'\0');
	MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, wide.data(), length);
	return _wfsopen(wide.c_str(), write ? L"wb" : L"rb", _SH_DENYNO);
#else
	return std::fopen(path.c_str(), write ? "wb" : "rb");
#endif
}

void lower_current_thread_priority()
{
#ifdef _WIN32
	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_LOWEST);
#elif defined(__linux__)
	sched_param param{};
	pthread_setschedparam(pthread_self(), SCHED_IDLE, &param);
#endif
}

void sleep_ms(int ms)
{
	std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

} // namespace shmupx_broadcast::io
