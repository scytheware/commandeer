#include "sys_load_dll.h"

#include <cstring>

#include <modules.h>

#include <hooks/cgamex86/cg_draw_disconnect.h>
#include <hooks/cgamex86/cg_predict_player_state.h>

HMODULE sys_load_dll::destination(const char *name, char *fqpath, int syscall1, int syscall2, int syscall3)
{
	auto hModule = hook.call<HMODULE>(name, fqpath, syscall1, syscall2, syscall3);

	if(std::strcmp(name, "cgame") == 0)
	{
		modules::cgamex86.init(hModule);

		cg_predict_player_state::hook = safetyhook::create_mid(modules::cgamex86.at(0x44874), cg_predict_player_state::destination);
		cg_draw_disconnect::hook = safetyhook::create_mid(modules::cgamex86.at(0xAF12), cg_draw_disconnect::destination);
	}

	return hModule;
}
