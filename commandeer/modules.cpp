#include "modules.h"

bool modules::resolve()
{
	if(!quakelive_steam.init("quakelive_steam.exe"))
		return false;

	return true;
}
