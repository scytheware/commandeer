#include "cl_get_user_cmd.h"

#include <globals.h>

int cl_get_user_cmd::destination(std::int32_t cmdNumber, usercmd_t *ucmd)
{
	if(cmdNumber > globals::cl->cmdNumber)
		globals::Com_Error(ERR_DROP, "CL_GetUserCmd: %i >= %i", cmdNumber, globals::cl->cmdNumber);

	if(cmdNumber <= globals::cl->cmdNumber - static_cast<std::int32_t>(globals::new_cmd_backup))
		return 0;

	*ucmd = globals::new_command_buffer[static_cast<std::uint32_t>(cmdNumber) & globals::new_cmd_mask];

	return 1;
}
