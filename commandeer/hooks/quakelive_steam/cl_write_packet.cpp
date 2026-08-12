#include "cl_write_packet.h"

#include <globals.h>

void cl_write_packet::destination(SafetyHookContext &context)
{
	std::int32_t j = (static_cast<std::int32_t>(context.edx) + static_cast<std::int32_t>(context.edi) + 1) & globals::new_cmd_mask;
	usercmd_t *cmd = &globals::new_command_buffer[j];
	context.ebx = reinterpret_cast<std::uintptr_t>(cmd);
}
