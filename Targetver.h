#pragma once
// Building with the Visual Studio 2026 platform toolset (v145, MSVC Build Tools 14.50),
// which only supports targeting Windows 10 / Server 2016 or newer. Setting _WIN32_WINNT
// to 0x0A00 (Windows 10) makes the SDK headers declare only the APIs available there,
// so the code cannot use anything newer by accident.
#include <winsdkver.h>
#define _WIN32_WINNT 0x0A00
#include <SDKDDKVer.h>
