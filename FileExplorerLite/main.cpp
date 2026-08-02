#include "main.h"
#include <windows.h>
#include "Application.h"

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
	Application app(hInstance);
	return app.Run(nShowCmd);
}



