#define NOMINMAX

#include <Windows.h>

#include <cstdint>
#include <cstring>

#include "safetyhook.hpp"

namespace offsets
{
	constexpr std::uintptr_t cmds = 0x1071ED0;
	constexpr std::uintptr_t Com_Error = 0xC9B60;
	constexpr std::uintptr_t CL_GetUserCmd = 0xB0180;
	constexpr std::uintptr_t CL_CreateNewCommands = 0xB5E47;
	constexpr std::uintptr_t CL_WritePacket = 0xB61CC;
	constexpr std::uintptr_t CL_GetServerCommand = 0xAFB7A;
	constexpr std::uintptr_t Sys_LoadDll = 0xECEB0;
	constexpr std::uintptr_t Sys_UnloadDll = 0xECE80;
	constexpr std::uintptr_t CG_PredictPlayerState = 0x44874;
	constexpr std::uintptr_t CG_DrawDisconnect = 0xAF12;
}

static constexpr std::uint32_t cmd_backup = 64;
static constexpr std::uint32_t new_cmd_backup = 512;
static constexpr std::uint32_t new_cmd_mask = new_cmd_backup - 1;
static constexpr int ERR_DROP = 1;

struct usercmd_t
{
	std::int32_t serverTime;
	std::int32_t angles[3];
	std::int32_t buttons;
	std::uint8_t weapon;
	std::uint8_t flags;
	std::uint8_t doubleTap;
	std::int8_t forwardmove;
	std::int8_t rightmove;
	std::int8_t upmove;
};

struct clientActive_t
{
	usercmd_t cmds[cmd_backup];
	std::int32_t cmdNumber;
};

using Com_Error_t = void(__cdecl*)(int, const char*, ...);

static usercmd_t g_command_buffer[new_cmd_backup];

static HMODULE g_hcgamex86 = NULL;
static std::uintptr_t g_quakelive_steam = 0;
static std::uintptr_t g_cgamex86 = 0;
static clientActive_t *g_cl = nullptr;
static Com_Error_t Com_Error = nullptr;

static SafetyHookMid g_CL_CreateNewCommands{};
static SafetyHookInline g_CL_GetUserCmd{};
static SafetyHookMid g_CL_WritePacket{};
static SafetyHookMid g_CL_GetServerCommand{};
static SafetyHookMid g_CG_PredictPlayerState{};
static SafetyHookMid g_CG_DrawDisconnect{};
static SafetyHookInline g_Sys_LoadDll{};
static SafetyHookInline g_Sys_UnloadDll{};

static void CL_CreateNewCommands(SafetyHookContext &context)
{
	usercmd_t *cmd = &g_command_buffer[g_cl->cmdNumber & new_cmd_mask];
	context.edi = reinterpret_cast<std::uintptr_t>(cmd);
}

static int __cdecl CL_GetUserCmd(std::int32_t cmdNumber, usercmd_t *ucmd)
{
	if(cmdNumber > g_cl->cmdNumber)
		Com_Error(ERR_DROP, "CL_GetUserCmd: %i >= %i", cmdNumber, g_cl->cmdNumber);

	if(cmdNumber <= g_cl->cmdNumber - static_cast<std::int32_t>(new_cmd_backup))
		return 0;

	*ucmd = g_command_buffer[static_cast<std::uint32_t>(cmdNumber) & new_cmd_mask];

	return 1;
}

static void CL_WritePacket(SafetyHookContext &context)
{
	std::int32_t j = (static_cast<std::int32_t>(context.edx) + static_cast<std::int32_t>(context.edi) + 1) & new_cmd_mask;
	usercmd_t *cmd = &g_command_buffer[j];
	context.ebx = reinterpret_cast<std::uintptr_t>(cmd);
}

static void CL_GetServerCommand(SafetyHookContext &context)
{
	std::uintptr_t *memset_arguments = reinterpret_cast<std::uintptr_t*>(context.esp);

	memset_arguments[0] = reinterpret_cast<std::uintptr_t>(g_command_buffer);
	memset_arguments[2] = sizeof(g_command_buffer);
}

static void CG_PredictPlayerState(SafetyHookContext &context)
{
	context.ebx = context.ebp - new_cmd_mask;
}

static void CG_DrawDisconnect(SafetyHookContext &context)
{
	context.eax -= new_cmd_backup - cmd_backup;
}

static HMODULE __cdecl Sys_LoadDll(const char *name, char *fqpath, int syscall1, int syscall2, int syscall3)
{
	auto hModule = g_Sys_LoadDll.call<HMODULE>(name, fqpath, syscall1, syscall2, syscall3);

	if(hModule && std::strcmp(name, "cgame") == 0)
	{
		g_hcgamex86 = hModule;
		g_cgamex86 = reinterpret_cast<std::uintptr_t>(hModule);

		g_CG_PredictPlayerState = safetyhook::create_mid(g_cgamex86 + offsets::CG_PredictPlayerState, CG_PredictPlayerState);
		g_CG_DrawDisconnect = safetyhook::create_mid(g_cgamex86 + offsets::CG_DrawDisconnect, CG_DrawDisconnect);
	}

	return hModule;
}

static void __cdecl Sys_UnloadDll(HMODULE dllHandle)
{
	if(dllHandle && dllHandle == g_hcgamex86)
	{
		g_CG_DrawDisconnect.reset();
		g_CG_PredictPlayerState.reset();
		g_hcgamex86 = NULL;
		g_cgamex86 = 0;
	}

	g_Sys_UnloadDll.call<void>(dllHandle);
}

static DWORD WINAPI thread(LPVOID)
{
	auto hModule = GetModuleHandle("quakelive_steam.exe");
	if(!hModule)
		return 1;

	g_quakelive_steam = reinterpret_cast<std::uintptr_t>(hModule);
	g_cl = reinterpret_cast<clientActive_t*>(g_quakelive_steam + offsets::cmds);
	Com_Error = reinterpret_cast<Com_Error_t>(g_quakelive_steam + offsets::Com_Error);

	g_CL_GetUserCmd = safetyhook::create_inline(g_quakelive_steam + offsets::CL_GetUserCmd, CL_GetUserCmd);
	g_CL_CreateNewCommands = safetyhook::create_mid(g_quakelive_steam + offsets::CL_CreateNewCommands, CL_CreateNewCommands);
	g_CL_WritePacket = safetyhook::create_mid(g_quakelive_steam + offsets::CL_WritePacket, CL_WritePacket);
	g_CL_GetServerCommand = safetyhook::create_mid(g_quakelive_steam + offsets::CL_GetServerCommand, CL_GetServerCommand);
	g_Sys_LoadDll = safetyhook::create_inline(g_quakelive_steam + offsets::Sys_LoadDll, Sys_LoadDll);
	g_Sys_UnloadDll = safetyhook::create_inline(g_quakelive_steam + offsets::Sys_UnloadDll, Sys_UnloadDll);

	return 0;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	switch(fdwReason)
	{
	case DLL_PROCESS_ATTACH:
		CloseHandle(CreateThread(NULL, 0, thread, NULL, 0, NULL));
		break;
	case DLL_THREAD_ATTACH:
		break;
	case DLL_THREAD_DETACH:
		break;
	case DLL_PROCESS_DETACH:
		break;
	}

	return TRUE;
}
