#pragma once

#include <Windows.h>

#include <cstddef>

class Module
{
public:
	bool init(LPCSTR lpModuleName);
	void init(HMODULE hModule);
	void reset();

	HMODULE get();
	void *at(std::ptrdiff_t offset);
private:
	HMODULE m_hModule{};
};
