#pragma once

#include <safetyhook.hpp>

namespace cg_predict_player_state
{
	inline SafetyHookMid hook{};
	void destination(SafetyHookContext &context);
}
