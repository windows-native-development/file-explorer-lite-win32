#include "main.h"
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
LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
}




/// <summary>
/// Entry point for the Windows desktop application.
///
/// Windows calls WinMain() after loading the application into memory.
/// This function initializes the application, creates the main window,
/// starts the message loop, and returns the application's exit code.
/// </summary>
/// <param name="hInstance">
/// Handle to the current application instance.
/// </param>
/// <param name="hPrevInstance">
/// Reserved. Always NULL in modern Windows.
/// </param>
/// <param name="lpCmdLine">
/// Pointer to the application's command-line arguments.
/// </param>
/// <param name="nShowCmd">
/// Specifies how the main window should be displayed initially.
/// </param>
/// <returns>
/// Returns the application's exit code.
/// </returns>
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
	/// <summary>
	/// Register a window class for the main application window.
	/// </summary>
	WNDCLASSEX wc{};
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.lpfnWndProc = WndProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"MainWindowClass";
	return 0;
}



