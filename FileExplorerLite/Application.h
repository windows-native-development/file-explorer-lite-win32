#pragma once
#include <Windows.h>

class Application
{
public:
	explicit Application(HINSTANCE hInstance);

	int Run(int nShowCmd);

private:

	HINSTANCE m_hInstance;
};