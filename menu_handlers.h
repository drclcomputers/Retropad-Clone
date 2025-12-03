/*
 * menu_handlers.h - Header file for menu handlers
 */

#ifndef MENU_HANDLERS_H
#define MENU_HANDLERS_H

#include <windows.h>

// Function prototypes
LRESULT Menu_OnCommand(HWND hwnd, WPARAM wParam, LPARAM lParam);
LRESULT Menu_OnClose(HWND hwnd);
void Menu_InsertTimeDate(void);
void Menu_ToggleWordWrap(HWND hwnd);
void Menu_ChooseFont(HWND hwnd);

#endif // MENU_HANDLERS_H
