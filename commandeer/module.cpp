#include "module.h"

#include <cstdint>

bool Module::init(LPCSTR lpModuleName)
{
	m_hModule = GetModuleHandleA(lpModuleName);
	if(!m_hModule)
		return false;

	return true;
}

void Module::init(HMODULE hModule)
{
	m_hModule = hModule;
}

void Module::reset()
{
	m_hModule = NULL;
}

HMODULE Module::get()
{
	return m_hModule;
}

void *Module::at(std::ptrdiff_t offset)
{
	return reinterpret_cast<std::uint8_t*>(m_hModule) + offset;
}
