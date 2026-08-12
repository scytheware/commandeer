#include "cg_predict_player_state.h"

#include <globals.h>

void cg_predict_player_state::destination(SafetyHookContext &context)
{
	context.ebx = context.ebp - globals::new_cmd_mask;
}
