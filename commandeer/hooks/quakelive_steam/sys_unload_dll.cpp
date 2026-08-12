#include "sys_unload_dll.h"

#include <modules.h>

#include <hooks/cgamex86/cg_draw_disconnect.h>
#include <hooks/cgamex86/cg_predict_player_state.h>

void sys_unload_dll::destination(HMODULE dllHandle)
{
	if(dllHandle == modules::cgamex86.get())
	{
		cg_draw_disconnect::hook = {};
		cg_predict_player_state::hook = {};

		modules::cgamex86.reset();
	}

	hook.call<void>(dllHandle);
}
