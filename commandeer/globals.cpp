#include "globals.h"

#include "modules.h"

void globals::resolve()
{
	cl = static_cast<clientActive_t*>(modules::quakelive_steam.at(0x1071ED0));
	Com_Error = reinterpret_cast<Com_Error_t>(modules::quakelive_steam.at(0xC9B60));
}
