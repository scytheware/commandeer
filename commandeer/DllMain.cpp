#include "bootstrap.h"

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpParameter)
{
	switch(fdwReason)
	{
	case DLL_PROCESS_ATTACH:
		CloseHandle(CreateThread(NULL, 0, bootstrap::run, hinstDLL, 0, NULL));
		break;
	}

	return TRUE;
}
