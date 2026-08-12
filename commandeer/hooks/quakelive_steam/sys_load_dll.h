#pragma once

#include <Windows.h>

#include <safetyhook.hpp>

namespace sys_load_dll
{
	inline SafetyHookInline hook{};
	HMODULE destination(const char *name, char *fqpath, int syscall1, int syscall2, int syscall3);
}
