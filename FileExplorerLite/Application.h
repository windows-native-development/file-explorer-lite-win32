#pragma once
#include <Windows.h>

class Application
{
public:
	static LRESULT CALLBACK WndProc(
		HWND hwnd,
		UINT uMsg,
		WPARAM wParam,
		LPARAM lParam);

	explicit Application(HINSTANCE hInstance);

	int Run(int nShowCmd);

private:
	bool RegisterWindowClass();

	HINSTANCE hInstance;
};