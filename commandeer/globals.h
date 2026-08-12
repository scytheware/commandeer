#pragma once

#include <cstdint>

#include "sdk/client.h"

using Com_Error_t = void(*)(int code, const char *fmt, ...);

namespace globals
{
	inline constexpr std::uint32_t new_cmd_backup = 512;
	inline constexpr std::uint32_t new_cmd_mask = new_cmd_backup - 1;

	inline clientActive_t *cl;
	inline Com_Error_t Com_Error;
	inline usercmd_t new_command_buffer[new_cmd_backup];

	void resolve();
}
