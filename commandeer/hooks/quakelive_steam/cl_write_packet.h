#pragma once

#include <safetyhook.hpp>

namespace cl_write_packet
{
	inline SafetyHookMid hook{};
	void destination(SafetyHookContext &context);
}
