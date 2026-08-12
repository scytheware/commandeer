#pragma once

#include <safetyhook.hpp>

namespace cg_draw_disconnect
{
	inline SafetyHookMid hook{};
	void destination(SafetyHookContext &context);
}
