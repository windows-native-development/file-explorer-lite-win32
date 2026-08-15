#pragma once

#include <Windows.h>
#include "Menu.h"

class MainWindow
{
public:
	explicit MainWindow(HINSTANCE hInstance);

	bool Create();

	void Show(int nShowCmd);

private:
	bool RegisterWindowClass();

	static LRESULT CALLBACK WndProc(
		HWND hwnd,
		UINT uMsg,
		WPARAM wParam,
		LPARAM lParam);

private:
	HINSTANCE m_hInstance;
	HWND m_hWnd;
	Menu m_menu;
};
