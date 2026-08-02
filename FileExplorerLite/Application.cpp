#include "Application.h"
#include <windows.h>

/// <summary>
/// Processes messages sent to the application's main window.
///
/// Windows calls this callback whenever an event occurs, such as window
/// creation, painting, resizing, keyboard input, mouse input, or closing.
///
/// Unhandled messages should be passed to DefWindowProc() to perform the
/// default window processing.
/// </summary>
/// <param name="hwnd">
/// Handle to the window receiving the message.
/// </param>
/// <param name="message">
/// Specifies the type of window message.
/// </param>
/// <param name="wParam">
/// Contains additional message-specific information.
/// </param>
/// <param name="lParam">
/// Contains additional message-specific data.
/// </param>
/// <returns>
/// Returns the result of message processing.
/// </returns>
LRESULT CALLBACK Application::WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}

	return DefWindowProc(hwnd, message, wParam, lParam);
}

Application::Application(HINSTANCE hInstance)
	: hInstance(hInstance)
{
	
}

int Application::Run(int nShowCmd)
{
	// Implementation for running the application
	if (!RegisterWindowClass())
	{
		return -1;
	}

	HWND hwnd = CreateWindowEx(
		0,                      // Extended window styles
		L"MainWindowClass",     // Registered class name
		L"File Explorer Lite",     // Window title
		WS_OVERLAPPEDWINDOW,    // Window style
		CW_USEDEFAULT,          // X position
		CW_USEDEFAULT,          // Y position
		800,                    // Width
		600,                    // Height
		nullptr,                // Parent window
		nullptr,                // Menu
		hInstance,              // Application instance
		nullptr                 // Additional creation data
	);

	// Check if the window was created successfully
	ShowWindow(hwnd, nShowCmd);

	// Update the window to ensure it is displayed correctly
	UpdateWindow(hwnd);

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

bool Application::RegisterWindowClass()
{
	// Implementation for registering the window class
	// Initialize application state here
	/// <summary>
	/// Register a window class for the main application window.
	/// </summary>
	WNDCLASSEX wc{};
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.lpfnWndProc = WndProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"MainWindowClass";

	// Register the window class with the operating system
	RegisterClassEx(&wc);

	return true;
}