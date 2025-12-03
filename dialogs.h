/*
 * dialogs.h - Header file for dialog boxes
 */

#ifndef DIALOGS_H
#define DIALOGS_H

#include <windows.h>

// Function prototypes
void Dialog_About(HWND hwnd);
void Dialog_Find(HWND hwnd);
void Dialog_FindNext(void);
void Dialog_Replace(HWND hwnd);
void Dialog_Goto(HWND hwnd);
void Dialog_GoToLine(int iLine);

#endif // DIALOGS_H

