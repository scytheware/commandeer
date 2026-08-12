#pragma once

#include <safetyhook.hpp>

#include <sdk/client.h>

namespace cl_get_user_cmd
{
	inline SafetyHookInline hook{};
	int destination(std::int32_t cmdNumber, usercmd_t *ucmd);
}
