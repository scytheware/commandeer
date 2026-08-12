#include "cg_draw_disconnect.h"

#include <globals.h>

void cg_draw_disconnect::destination(SafetyHookContext &context)
{
	context.eax -= globals::new_cmd_backup - old_cmd_backup;
}
