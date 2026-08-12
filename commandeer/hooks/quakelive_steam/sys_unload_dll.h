#pragma once

#include <Windows.h>

#include <safetyhook.hpp>

namespace sys_unload_dll
{
	inline SafetyHookInline hook{};
	void destination(HMODULE dllHandle);
}
