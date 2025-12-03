/*
 * retropad.h - Main header file for RetroPad
 * Contains global definitions, structures, and function prototypes
 */

#ifndef RETROPAD_H
#define RETROPAD_H

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <tchar.h>

// Resource IDs
#define IDI_RETROPAD        100
#define IDR_MENU            200
#define IDR_ACCELERATORS    300

// Menu IDs - File menu
#define IDM_FILE_NEW        1001
#define IDM_FILE_OPEN       1002
#define IDM_FILE_SAVE       1003
#define IDM_FILE_SAVEAS     1004
#define IDM_FILE_EXIT       1005

// Menu IDs - Edit menu
#define IDM_EDIT_UNDO       2001
#define IDM_EDIT_CUT        2002
#define IDM_EDIT_COPY       2003
#define IDM_EDIT_PASTE      2004
#define IDM_EDIT_DELETE     2005
#define IDM_EDIT_FIND       2006
#define IDM_EDIT_FINDNEXT   2007
#define IDM_EDIT_REPLACE    2008
#define IDM_EDIT_GOTO       2009
#define IDM_EDIT_SELECTALL  2010
#define IDM_EDIT_TIMEDATE   2011

// Menu IDs - Format menu
#define IDM_FORMAT_WORDWRAP 3001
#define IDM_FORMAT_FONT     3002

// Menu IDs - View menu
#define IDM_VIEW_STATUSBAR  4001

// Menu IDs - Help menu
#define IDM_HELP_ABOUT      5001

// Dialog IDs
#define IDD_ABOUTBOX        400
#define IDD_GOTO            401
#define IDD_FIND            402
#define IDD_REPLACE         403

// Control IDs
#define IDC_EDIT            500
#define IDC_STATUSBAR       501

// Dialog control IDs
#define IDC_FINDTEXT        502
#define IDC_REPLACETEXT     503
#define IDC_MATCHCASE       504
#define IDC_UP              505
#define IDC_DOWN            506
#define IDC_LINENUM         507
#define IDC_REPLACE         508

// Global variables (extern declarations)
extern HINSTANCE g_hInst;
extern HWND g_hwndEdit;
extern HWND g_hwndMain;
extern TCHAR g_szFileName[MAX_PATH];
extern TCHAR g_szTitleName[MAX_PATH];
extern BOOL g_bModified;
extern BOOL g_bWordWrap;

// Function prototypes
void UpdateTitle(HWND hwnd);

#endif // RETROPAD_H
