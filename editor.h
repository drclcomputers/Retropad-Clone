/*
 * editor.h - Header file for editor control functions
 */

#ifndef EDITOR_H
#define EDITOR_H

#include <windows.h>

// Function prototypes
LRESULT Editor_OnCreate(HWND hwnd);
LRESULT Editor_OnSize(HWND hwnd, int cx, int cy);
void Editor_SetModified(BOOL bModified);
BOOL Editor_GetModified(void);
void Editor_Clear(void);
TCHAR* Editor_GetText(void);
void Editor_SetText(LPCTSTR pszText);
void Editor_SetWordWrap(BOOL bWrap);

#endif // EDITOR_H
