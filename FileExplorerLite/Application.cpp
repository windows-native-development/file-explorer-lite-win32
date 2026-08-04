#include "Application.h"
#include "MainWindow.h"
#include <windows.h>

Application::Application(HINSTANCE hInstance)
	: m_hInstance(hInstance)
{
	
}

int Application::Run(int nShowCmd)
{
	MainWindow mainWindow(m_hInstance);

	mainWindow.Create();

	mainWindow.Show(nShowCmd); // Get the handle of the main window

	// Start the message loop to process events for the application
	MSG msg{};

	// The message loop retrieves messages from the application's message queue
	while (GetMessage(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	// Return the exit code of the application
	return static_cast<int>(msg.wParam);
}