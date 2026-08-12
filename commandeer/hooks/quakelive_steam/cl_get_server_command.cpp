#include "cl_get_server_command.h"

#include <globals.h>

void cl_get_server_command::destination(SafetyHookContext &context)
{
	std::uintptr_t *memset_arguments = reinterpret_cast<std::uintptr_t*>(context.esp);

	memset_arguments[0] = reinterpret_cast<std::uintptr_t>(globals::new_command_buffer);
	memset_arguments[2] = sizeof(globals::new_command_buffer);
}
