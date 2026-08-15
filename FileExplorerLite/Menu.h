#pragma once

#include<windows.h>

class Menu
{
public:
	Menu();

	HMENU CreateMainMenu();

private:
	static constexpr UINT IDM_FILE_EXIT = 1001;
};