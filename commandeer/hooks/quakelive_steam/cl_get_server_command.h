#pragma once

#include <safetyhook.hpp>

namespace cl_get_server_command
{
	inline SafetyHookMid hook{};
	void destination(SafetyHookContext &context);
}
