/*
 * file_ops.h - Header file for file operations
 */

#ifndef FILE_OPS_H
#define FILE_OPS_H

#include <windows.h>

// Function prototypes
BOOL File_New(HWND hwnd);
BOOL File_Open(HWND hwnd);
BOOL File_Save(HWND hwnd);
BOOL File_SaveAs(HWND hwnd);
BOOL File_SaveFile(HWND hwnd, LPCTSTR szFile);

#endif // FILE_OPS_H
