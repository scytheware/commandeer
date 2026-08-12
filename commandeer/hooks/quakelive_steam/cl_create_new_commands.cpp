#include "cl_create_new_commands.h"

#include <globals.h>

void cl_create_new_commands::destination(SafetyHookContext &context)
{
	usercmd_t *cmd = &globals::new_command_buffer[globals::cl->cmdNumber & globals::new_cmd_mask];
	context.edi = reinterpret_cast<std::uintptr_t>(cmd);
}
