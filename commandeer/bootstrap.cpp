#include "bootstrap.h"

#include "globals.h"
#include "hooks.h"
#include "modules.h"

DWORD WINAPI bootstrap::run(LPVOID lpParameter)
{
	if(!modules::resolve())
		goto unload;

	globals::resolve();
	hooks::install();

	return 0;
unload:
	FreeLibraryAndExitThread(static_cast<HINSTANCE>(lpParameter), 1);
}
