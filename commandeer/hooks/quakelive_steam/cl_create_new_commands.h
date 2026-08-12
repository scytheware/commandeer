#pragma once

#include <safetyhook.hpp>

namespace cl_create_new_commands
{
	inline SafetyHookMid hook{};
	void destination(SafetyHookContext &context);
}
