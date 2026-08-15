#include "MainWindow.h"
#include "Menu.h"
#include <windows.h>

MainWindow::MainWindow(HINSTANCE hInstance)
	: m_hInstance(hInstance), m_hWnd(nullptr)
{}

/// <summary>
/// Creates the main application window.
/// </summary>
/// <returns></returns>
bool MainWindow::Create()
{
	// Implementation for running the application
	if (!RegisterWindowClass())
	{
		return false;
	}

	// Create the main application window
	m_hWnd = CreateWindowEx(
		0,                      // Extended window styles
		L"FileExplorerLiteWindow",     // Registered class name
		L"File Explorer Lite",     // Window title
		WS_OVERLAPPEDWINDOW,    // Window style
		CW_USEDEFAULT,          // X position
		CW_USEDEFAULT,          // Y position
		1200,                    // Width
		600,                    // Height
		nullptr,                // Parent window
		nullptr,                // Menu
		m_hInstance,              // Application instance
		nullptr                 // Additional creation data
	);

	if (m_hWnd == nullptr)
	{
		return false;
	}

	HMENU hMenu = m_menu.CreateMainMenu();
	SetMenu(m_hWnd, hMenu);

	return true;
}

/// <summary>
/// Shows the main application window.
/// </summary>
/// <param name="nCmdShow"></param>
void MainWindow::Show(int nCmdShow)
{
	if (m_hWnd == nullptr)
	{
		return;
	}

	// Check if the window was created successfully
	ShowWindow(m_hWnd, nCmdShow);

	// Update the window to ensure it is displayed correctly
	UpdateWindow(m_hWnd);
}

//HWND Window::GetHandle() const
//{
//	return m_hWnd;
//}

/// <summary>
/// Registers the window class for the main application window.
/// </summary>
/// <returns></returns>
bool MainWindow::RegisterWindowClass()
{
	// Implementation for registering the window class
	// Initialize application state here
	/// <summary>
	/// Register a window class for the main application window.
	/// </summary>
	WNDCLASSEX wc{};
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.lpfnWndProc = WndProc;
	wc.hInstance = m_hInstance;
	wc.lpszClassName = L"FileExplorerLiteWindow";
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

	// Register the window class with the operating system
	if (!RegisterClassEx(&wc))
	{
		return false;
	}

	return true;
}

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
LRESULT CALLBACK MainWindow::WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}

	return DefWindowProc(hwnd, message, wParam, lParam);
}
