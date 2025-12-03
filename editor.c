/*
 * editor.c - Edit control creation and management
 * Handles the multi-line edit control that forms the core of the editor
 */

#include "editor.h"
#include "retropad.h"

/*
 * Editor_OnCreate - Creates the edit control
 * Called during WM_CREATE processing
 */
LRESULT Editor_OnCreate(HWND hwnd)
{
    DWORD dwStyle;
    
    // Create the edit control with appropriate styles
    dwStyle = WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
              ES_LEFT | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL;
    
    g_hwndEdit = CreateWindow(TEXT("EDIT"), NULL,
                             dwStyle,
                             0, 0, 0, 0,
                             hwnd, (HMENU)IDC_EDIT,
                             g_hInst, NULL);
    
    if (g_hwndEdit == NULL)
        return -1;
    
    // Set a reasonable font
    SendMessage(g_hwndEdit, WM_SETFONT,
                (WPARAM)GetStockObject(SYSTEM_FIXED_FONT), FALSE);
    
    // Remove the text limit (default is 32KB)
    SendMessage(g_hwndEdit, EM_LIMITTEXT, 0, 0);
    
    return 0;
}

/*
 * Editor_OnSize - Resizes the edit control to fill the client area
 */
LRESULT Editor_OnSize(HWND hwnd, int cx, int cy)
{
    MoveWindow(g_hwndEdit, 0, 0, cx, cy, TRUE);
    return 0;
}

/*
 * Editor_SetModified - Marks the document as modified or unmodified
 */
void Editor_SetModified(BOOL bModified)
{
    g_bModified = bModified;
    SendMessage(g_hwndEdit, EM_SETMODIFY, bModified, 0);
    UpdateTitle(g_hwndMain);
}

/*
 * Editor_GetModified - Returns whether the document has been modified
 */
BOOL Editor_GetModified(void)
{
    return (BOOL)SendMessage(g_hwndEdit, EM_GETMODIFY, 0, 0);
}

/*
 * Editor_Clear - Clears all text from the edit control
 */
void Editor_Clear(void)
{
    SetWindowText(g_hwndEdit, TEXT(""));
    Editor_SetModified(FALSE);
}

/*
 * Editor_GetText - Gets the text from the edit control
 * Caller is responsible for freeing the returned buffer
 */
TCHAR* Editor_GetText(void)
{
    int iLength;
    TCHAR* pszText;
    
    iLength = GetWindowTextLength(g_hwndEdit);
    
    pszText = (TCHAR*)malloc((iLength + 1) * sizeof(TCHAR));
    if (pszText != NULL)
    {
        GetWindowText(g_hwndEdit, pszText, iLength + 1);
    }
    
    return pszText;
}

/*
 * Editor_SetText - Sets the text in the edit control
 */
void Editor_SetText(LPCTSTR pszText)
{
    SetWindowText(g_hwndEdit, pszText);
}

/*
 * Editor_SetWordWrap - Toggles word wrap mode
 */
void Editor_SetWordWrap(BOOL bWrap)
{
    RECT rect;
    DWORD dwStyle;
    TCHAR* pszText;
    int iVscroll, iHscroll;
    
    // Save current text and scroll position
    pszText = Editor_GetText();
    iVscroll = GetScrollPos(g_hwndEdit, SB_VERT);
    iHscroll = GetScrollPos(g_hwndEdit, SB_HORZ);
    
    // Destroy and recreate the edit control with new styles
    GetClientRect(g_hwndMain, &rect);
    DestroyWindow(g_hwndEdit);
    
    if (bWrap)
    {
        dwStyle = WS_CHILD | WS_VISIBLE | WS_VSCROLL |
                  ES_LEFT | ES_MULTILINE | ES_AUTOVSCROLL;
    }
    else
    {
        dwStyle = WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
                  ES_LEFT | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL;
    }
    
    g_hwndEdit = CreateWindow(TEXT("EDIT"), NULL,
                             dwStyle,
                             0, 0, rect.right, rect.bottom,
                             g_hwndMain, (HMENU)IDC_EDIT,
                             g_hInst, NULL);
    
    SendMessage(g_hwndEdit, WM_SETFONT,
                (WPARAM)GetStockObject(SYSTEM_FIXED_FONT), FALSE);
    SendMessage(g_hwndEdit, EM_LIMITTEXT, 0, 0);
    
    // Restore text
    if (pszText != NULL)
    {
        SetWindowText(g_hwndEdit, pszText);
        free(pszText);
    }
    
    // Restore scroll position
    if (!bWrap)
    {
        SendMessage(g_hwndEdit, EM_LINESCROLL, iHscroll, iVscroll);
    }
    else
    {
        SendMessage(g_hwndEdit, EM_LINESCROLL, 0, iVscroll);
    }
    
    SetFocus(g_hwndEdit);
    g_bWordWrap = bWrap;
}
