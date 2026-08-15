#include "Menu.h"

Menu::Menu()
{

}

/// <summary>
/// Creates the main menu for the application.
/// </summary>
/// <returns>Handle to the created menu</returns>
HMENU Menu::CreateMainMenu()
{
	HMENU hMenu = CreateMenu(); // Create the main menu

	HMENU hFileMenu = CreatePopupMenu(); // Create the "File" submenu

	// Add items to the "File" submenu
	AppendMenu(hFileMenu, MF_STRING, IDM_FILE_EXIT, L"Exit");

	// Add the "File" submenu to the main menu
	AppendMenu(hMenu, MF_POPUP, (UINT_PTR)hFileMenu, L"File");

	return hMenu;
}