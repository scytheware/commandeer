#include "hooks.h"

#include "modules.h"

#include "hooks/quakelive_steam/cl_create_new_commands.h"
#include "hooks/quakelive_steam/cl_get_server_command.h"
#include "hooks/quakelive_steam/cl_get_user_cmd.h"
#include "hooks/quakelive_steam/cl_write_packet.h"
#include "hooks/quakelive_steam/sys_load_dll.h"
#include "hooks/quakelive_steam/sys_unload_dll.h"

void hooks::install()
{
	cl_get_user_cmd::hook = safetyhook::create_inline(modules::quakelive_steam.at(0xB0180), cl_get_user_cmd::destination);
	cl_create_new_commands::hook = safetyhook::create_mid(modules::quakelive_steam.at(0xB5E47), cl_create_new_commands::destination);
	cl_write_packet::hook = safetyhook::create_mid(modules::quakelive_steam.at(0xB61CC), cl_write_packet::destination);
	cl_get_server_command::hook = safetyhook::create_mid(modules::quakelive_steam.at(0xAFB7A), cl_get_server_command::destination);
	sys_load_dll::hook = safetyhook::create_inline(modules::quakelive_steam.at(0xECEB0), sys_load_dll::destination);
	sys_unload_dll::hook = safetyhook::create_inline(modules::quakelive_steam.at(0xECE80), sys_unload_dll::destination);
}
