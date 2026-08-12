#pragma once

#include "q_shared.h"

inline constexpr std::uint32_t old_cmd_backup = 64;
inline constexpr std::uint32_t old_cmd_mask = old_cmd_backup - 1;

struct clientActive_t
{
	usercmd_t cmds[old_cmd_backup];
	std::int32_t cmdNumber;
};
