/*
 * retropad.c - Main application file for RetroPad
 * A Windows Notepad clone in classic Petzold style
 * 
 * This file contains the WinMain entry point and main window procedure
 */

#include "retropad.h"
#include "editor.h"
#include "file_ops.h"
#include "menu_handlers.h"
#include <commdlg.h>

// Global variables
HINSTANCE g_hInst;
HWND g_hwndEdit;
HWND g_hwndMain;
TCHAR g_szFileName[MAX_PATH] = TEXT("");
TCHAR g_szTitleName[MAX_PATH] = TEXT("Untitled");
BOOL g_bModified = FALSE;
BOOL g_bWordWrap = FALSE;

// Forward declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
void UpdateTitle(HWND hwnd);

/*
 * WinMain - Application entry point
 * Registers the window class, creates the main window, and runs the message loop
 */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   PSTR szCmdLine, int iCmdShow)
{
    static TCHAR szAppName[] = TEXT("RetroPad");
    HWND hwnd;
    MSG msg;
    WNDCLASS wndclass;
    HACCEL hAccel;
    
    g_hInst = hInstance;
    
    // Register the window class
    wndclass.style = CS_HREDRAW | CS_VREDRAW;
    wndclass.lpfnWndProc = WndProc;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.hInstance = hInstance;
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_RETROPAD));
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wndclass.lpszMenuName = MAKEINTRESOURCE(IDR_MENU);
    wndclass.lpszClassName = szAppName;
    
    if (!RegisterClass(&wndclass))
    {
        MessageBox(NULL, TEXT("This program requires Windows NT!"),
                   szAppName, MB_ICONERROR);
        return 0;
    }
    
    // Create the main window
    hwnd = CreateWindow(szAppName, TEXT("RetroPad - Untitled"),
                       WS_OVERLAPPEDWINDOW,
                       CW_USEDEFAULT, CW_USEDEFAULT,
                       CW_USEDEFAULT, CW_USEDEFAULT,
                       NULL, NULL, hInstance, NULL);
    
    g_hwndMain = hwnd;
    ShowWindow(hwnd, iCmdShow);
    UpdateWindow(hwnd);
    
    // Load accelerators
    hAccel = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDR_ACCELERATORS));
    
    // Message loop
    while (GetMessage(&msg, NULL, 0, 0))
    {
        if (!TranslateAccelerator(hwnd, hAccel, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    
    return msg.wParam;
}

/*
 * WndProc - Main window procedure
 * Handles all messages for the main window
 */
LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_CREATE:
            return Editor_OnCreate(hwnd);
            
        case WM_SIZE:
            return Editor_OnSize(hwnd, LOWORD(lParam), HIWORD(lParam));
            
        case WM_SETFOCUS:
            SetFocus(g_hwndEdit);
            return 0;
            
        case WM_COMMAND:
            return Menu_OnCommand(hwnd, wParam, lParam);
            
        case WM_CLOSE:
            return Menu_OnClose(hwnd);
            
        case WM_QUERYENDSESSION:
            return Menu_OnClose(hwnd);
            
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    
    return DefWindowProc(hwnd, message, wParam, lParam);
}

/*
 * UpdateTitle - Updates the window title with the current filename
 */
void UpdateTitle(HWND hwnd)
{
    TCHAR szTitle[MAX_PATH + 20];
    
    wsprintf(szTitle, TEXT("RetroPad - %s%s"),
             g_szTitleName,
             g_bModified ? TEXT(" *") : TEXT(""));
    
    SetWindowText(hwnd, szTitle);
}
