#pragma once

#include <cstdint>

enum errorParm_t : std::int32_t
{
	ERR_FATAL,
	ERR_DROP,
	ERR_SERVERDISCONNECT,
	ERR_DISCONNECT,
	ERR_NEED_CD
};

struct usercmd_t
{
	std::int32_t serverTime;
	std::int32_t angles[3];
	std::int32_t buttons;
	std::uint8_t weapon;
	std::uint8_t flags;
	std::uint8_t doubleTap;
	std::int8_t forwardmove;
	std::int8_t rightmove;
	std::int8_t upmove;
};
