/*
 * menu_handlers.c - Menu command handlers
 * Processes all menu commands and keyboard accelerators
 */

#include "menu_handlers.h"
#include "retropad.h"
#include "editor.h"
#include "file_ops.h"
#include "dialogs.h"
#include <commdlg.h>

/*
 * Menu_OnCommand - Handles WM_COMMAND messages
 */
LRESULT Menu_OnCommand(HWND hwnd, WPARAM wParam, LPARAM lParam)
{
    int wmId = LOWORD(wParam);
    int wmEvent = HIWORD(wParam);
    
    // Handle edit control notifications
    if (lParam == (LPARAM)g_hwndEdit && wmEvent == EN_CHANGE)
    {
        g_bModified = TRUE;
        UpdateTitle(hwnd);
        return 0;
    }
    
    switch (wmId)
    {
        // File menu
        case IDM_FILE_NEW:
            File_New(hwnd);
            return 0;
            
        case IDM_FILE_OPEN:
            File_Open(hwnd);
            return 0;
            
        case IDM_FILE_SAVE:
            File_Save(hwnd);
            return 0;
            
        case IDM_FILE_SAVEAS:
            File_SaveAs(hwnd);
            return 0;
            
        case IDM_FILE_EXIT:
            SendMessage(hwnd, WM_CLOSE, 0, 0);
            return 0;
            
        // Edit menu
        case IDM_EDIT_UNDO:
            SendMessage(g_hwndEdit, WM_UNDO, 0, 0);
            return 0;
            
        case IDM_EDIT_CUT:
            SendMessage(g_hwndEdit, WM_CUT, 0, 0);
            return 0;
            
        case IDM_EDIT_COPY:
            SendMessage(g_hwndEdit, WM_COPY, 0, 0);
            return 0;
            
        case IDM_EDIT_PASTE:
            SendMessage(g_hwndEdit, WM_PASTE, 0, 0);
            return 0;
            
        case IDM_EDIT_DELETE:
            SendMessage(g_hwndEdit, WM_CLEAR, 0, 0);
            return 0;
            
        case IDM_EDIT_SELECTALL:
            SendMessage(g_hwndEdit, EM_SETSEL, 0, -1);
            return 0;
            
        case IDM_EDIT_TIMEDATE:
            Menu_InsertTimeDate();
            return 0;
            
        case IDM_EDIT_FIND:
            Dialog_Find(hwnd);
            return 0;
            
        case IDM_EDIT_FINDNEXT:
            Dialog_FindNext();
            return 0;
            
        case IDM_EDIT_REPLACE:
            Dialog_Replace(hwnd);
            return 0;
            
        case IDM_EDIT_GOTO:
            Dialog_Goto(hwnd);
            return 0;
            
        // Format menu
        case IDM_FORMAT_WORDWRAP:
            Menu_ToggleWordWrap(hwnd);
            return 0;
            
        case IDM_FORMAT_FONT:
            Menu_ChooseFont(hwnd);
            return 0;
            
        // Help menu
        case IDM_HELP_ABOUT:
            Dialog_About(hwnd);
            return 0;
    }
    
    return 0;
}

/*
 * Menu_OnClose - Handles WM_CLOSE message
 */
LRESULT Menu_OnClose(HWND hwnd)
{
    if (Editor_GetModified())
    {
        int iRet = MessageBox(hwnd,
                             TEXT("The text has been changed.\n\n")
                             TEXT("Do you want to save the changes?"),
                             TEXT("RetroPad"),
                             MB_YESNOCANCEL | MB_ICONWARNING);
        
        if (iRet == IDYES)
        {
            if (!File_Save(hwnd))
                return 0;
        }
        else if (iRet == IDCANCEL)
        {
            return 0;
        }
    }
    
    DestroyWindow(hwnd);
    return 0;
}

/*
 * Menu_InsertTimeDate - Inserts current time and date at cursor
 */
void Menu_InsertTimeDate(void)
{
    SYSTEMTIME st;
    TCHAR szDateTime[256];
    DWORD dwStart, dwEnd;
    
    GetLocalTime(&st);
    
    // Format: "10:45 AM 12/3/2024"
    wsprintf(szDateTime, TEXT("%d:%02d %s %d/%d/%d"),
             (st.wHour % 12) ? (st.wHour % 12) : 12,
             st.wMinute,
             (st.wHour < 12) ? TEXT("AM") : TEXT("PM"),
             st.wMonth,
             st.wDay,
             st.wYear);
    
    // Get current selection
    SendMessage(g_hwndEdit, EM_GETSEL, (WPARAM)&dwStart, (LPARAM)&dwEnd);
    
    // Replace selection with time/date
    SendMessage(g_hwndEdit, EM_REPLACESEL, TRUE, (LPARAM)szDateTime);
}

/*
 * Menu_ToggleWordWrap - Toggles word wrap on/off
 */
void Menu_ToggleWordWrap(HWND hwnd)
{
    HMENU hMenu;
    
    g_bWordWrap = !g_bWordWrap;
    
    // Update menu check mark
    hMenu = GetMenu(hwnd);
    CheckMenuItem(hMenu, IDM_FORMAT_WORDWRAP,
                 g_bWordWrap ? MF_CHECKED : MF_UNCHECKED);
    
    // Recreate edit control with new style
    Editor_SetWordWrap(g_bWordWrap);
}

/*
 * Menu_ChooseFont - Shows font selection dialog
 */
void Menu_ChooseFont(HWND hwnd)
{
    CHOOSEFONT cf;
    LOGFONT lf;
    static HFONT hFont = NULL;
    HFONT hFontNew;
    
    // Get current font if any
    if (hFont == NULL)
    {
        hFont = (HFONT)GetStockObject(SYSTEM_FIXED_FONT);
    }
    
    GetObject(hFont, sizeof(LOGFONT), &lf);
    
    // Initialize CHOOSEFONT structure
    ZeroMemory(&cf, sizeof(CHOOSEFONT));
    cf.lStructSize = sizeof(CHOOSEFONT);
    cf.hwndOwner = hwnd;
    cf.lpLogFont = &lf;
    cf.Flags = CF_INITTOLOGFONTSTRUCT | CF_SCREENFONTS | CF_EFFECTS;
    
    if (ChooseFont(&cf))
    {
        hFontNew = CreateFontIndirect(&lf);
        
        if (hFontNew != NULL)
        {
            if (hFont != NULL && hFont != GetStockObject(SYSTEM_FIXED_FONT))
            {
                DeleteObject(hFont);
            }
            
            hFont = hFontNew;
            SendMessage(g_hwndEdit, WM_SETFONT, (WPARAM)hFont, TRUE);
        }
    }
}
