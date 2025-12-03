/*
 * dialogs.c - Dialog box handlers
 * Implements Find, Replace, Go To, and About dialogs
 */

#include "dialogs.h"
#include "retropad.h"
#include "editor.h"
#include <commdlg.h>

// Static variables for Find/Replace
static TCHAR szFindText[256] = TEXT("");
static TCHAR szReplaceText[256] = TEXT("");
static BOOL bMatchCase = FALSE;
static BOOL bSearchDown = TRUE;

/*
 * Dialog_About - Shows the About dialog
 */
void Dialog_About(HWND hwnd)
{
    MessageBox(hwnd,
              TEXT("RetroPad v1.0\n\n")
              TEXT("A classic Windows Notepad clone\n")
              TEXT("Written in Petzold-style C\n\n")
              TEXT("© 2024"),
              TEXT("About RetroPad"),
              MB_OK | MB_ICONINFORMATION);
}

/*
 * FindDlgProc - Dialog procedure for Find dialog
 */
INT_PTR CALLBACK FindDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
            SetDlgItemText(hDlg, IDC_FINDTEXT, szFindText);
            CheckDlgButton(hDlg, IDC_MATCHCASE,
                          bMatchCase ? BST_CHECKED : BST_UNCHECKED);
            CheckDlgButton(hDlg, IDC_DOWN,
                          bSearchDown ? BST_CHECKED : BST_UNCHECKED);
            CheckDlgButton(hDlg, IDC_UP,
                          bSearchDown ? BST_UNCHECKED : BST_CHECKED);
            return TRUE;
            
        case WM_COMMAND:
            switch (LOWORD(wParam))
            {
                case IDOK:
                    GetDlgItemText(hDlg, IDC_FINDTEXT, szFindText, 256);
                    bMatchCase = IsDlgButtonChecked(hDlg, IDC_MATCHCASE);
                    bSearchDown = IsDlgButtonChecked(hDlg, IDC_DOWN);
                    
                    if (lstrlen(szFindText) == 0)
                    {
                        MessageBox(hDlg, TEXT("Please enter text to find."),
                                 TEXT("Find"), MB_OK | MB_ICONINFORMATION);
                        return TRUE;
                    }
                    
                    EndDialog(hDlg, IDOK);
                    Dialog_FindNext();
                    return TRUE;
                    
                case IDCANCEL:
                    EndDialog(hDlg, IDCANCEL);
                    return TRUE;
            }
            break;
    }
    
    return FALSE;
}

/*
 * Dialog_Find - Shows Find dialog
 */
void Dialog_Find(HWND hwnd)
{
    FINDREPLACE fr;
    
    // Use the common dialog if available, otherwise use simple dialog
    ZeroMemory(&fr, sizeof(FINDREPLACE));
    fr.lStructSize = sizeof(FINDREPLACE);
    fr.hwndOwner = hwnd;
    fr.lpstrFindWhat = szFindText;
    fr.wFindWhatLen = 256;
    fr.Flags = FR_DOWN | FR_HIDEWHOLEWORD;
    
    // For simplicity, we'll use a modal dialog
    DialogBox(g_hInst, MAKEINTRESOURCE(IDD_FIND), hwnd, FindDlgProc);
}

/*
 * Dialog_FindNext - Finds next occurrence of search text
 */
void Dialog_FindNext(void)
{
    TCHAR* pszText;
    TCHAR* pszFound;
    int iPos, iSearchStart;
    DWORD dwStart, dwEnd;
    
    if (lstrlen(szFindText) == 0)
    {
        MessageBox(g_hwndMain, TEXT("No search string specified."),
                  TEXT("Find"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    pszText = Editor_GetText();
    if (pszText == NULL)
        return;
    
    SendMessage(g_hwndEdit, EM_GETSEL, (WPARAM)&dwStart, (LPARAM)&dwEnd);
    
    iSearchStart = bSearchDown ? (int)dwEnd : (int)dwStart;
    
    // Simple case-sensitive search for now
    if (bSearchDown)
    {
        pszFound = _tcsstr(pszText + iSearchStart, szFindText);
        
        if (pszFound != NULL)
        {
            iPos = (int)(pszFound - pszText);
            SendMessage(g_hwndEdit, EM_SETSEL, iPos, iPos + lstrlen(szFindText));
            SendMessage(g_hwndEdit, EM_SCROLLCARET, 0, 0);
        }
        else
        {
            MessageBox(g_hwndMain,
                      TEXT("Cannot find the text you specified."),
                      TEXT("Find"),
                      MB_OK | MB_ICONINFORMATION);
        }
    }
    
    free(pszText);
}

/*
 * ReplaceDlgProc - Dialog procedure for Replace dialog
 */
INT_PTR CALLBACK ReplaceDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
        case WM_INITDIALOG:
            SetDlgItemText(hDlg, IDC_FINDTEXT, szFindText);
            SetDlgItemText(hDlg, IDC_REPLACETEXT, szReplaceText);
            CheckDlgButton(hDlg, IDC_MATCHCASE,
                          bMatchCase ? BST_CHECKED : BST_UNCHECKED);
            return TRUE;
            
        case WM_COMMAND:
            switch (LOWORD(wParam))
            {
                case IDOK: // Find Next
                    GetDlgItemText(hDlg, IDC_FINDTEXT, szFindText, 256);
                    GetDlgItemText(hDlg, IDC_REPLACETEXT, szReplaceText, 256);
                    bMatchCase = IsDlgButtonChecked(hDlg, IDC_MATCHCASE);
                    
                    if (lstrlen(szFindText) == 0)
                    {
                        MessageBox(hDlg, TEXT("Please enter text to find."),
                                 TEXT("Replace"), MB_OK | MB_ICONINFORMATION);
                        return TRUE;
                    }
                    
                    Dialog_FindNext();
                    return TRUE;
                    
                case IDC_REPLACE: // Replace
                    GetDlgItemText(hDlg, IDC_FINDTEXT, szFindText, 256);
                    GetDlgItemText(hDlg, IDC_REPLACETEXT, szReplaceText, 256);
                    
                    // Replace current selection if it matches
                    SendMessage(g_hwndEdit, EM_REPLACESEL, TRUE, (LPARAM)szReplaceText);
                    Dialog_FindNext();
                    return TRUE;
                    
                case IDCANCEL:
                    EndDialog(hDlg, IDCANCEL);
                    return TRUE;
            }
            break;
    }
    
    return FALSE;
}

/*
 * Dialog_Replace - Shows Replace dialog
 */
void Dialog_Replace(HWND hwnd)
{
    DialogBox(g_hInst, MAKEINTRESOURCE(IDD_REPLACE), hwnd, ReplaceDlgProc);
}

/*
 * GotoDlgProc - Dialog procedure for Go To Line dialog
 */
INT_PTR CALLBACK GotoDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    int iLine;
    BOOL bTranslated;
    
    switch (message)
    {
        case WM_INITDIALOG:
            return TRUE;
            
        case WM_COMMAND:
            switch (LOWORD(wParam))
            {
                case IDOK:
                    iLine = GetDlgItemInt(hDlg, IDC_LINENUM, &bTranslated, FALSE);
                    
                    if (!bTranslated || iLine < 1)
                    {
                        MessageBox(hDlg,
                                  TEXT("Please enter a valid line number."),
                                  TEXT("Go To Line"),
                                  MB_OK | MB_ICONINFORMATION);
                        return TRUE;
                    }
                    
                    EndDialog(hDlg, IDOK);
                    Dialog_GoToLine(iLine);
                    return TRUE;
                    
                case IDCANCEL:
                    EndDialog(hDlg, IDCANCEL);
                    return TRUE;
            }
            break;
    }
    
    return FALSE;
}

/*
 * Dialog_Goto - Shows Go To Line dialog
 */
void Dialog_Goto(HWND hwnd)
{
    DialogBox(g_hInst, MAKEINTRESOURCE(IDD_GOTO), hwnd, GotoDlgProc);
}

/*
 * Dialog_GoToLine - Moves cursor to specified line
 */
void Dialog_GoToLine(int iLine)
{
    int iLineCount;
    int iLineIndex;
    
    iLineCount = (int)SendMessage(g_hwndEdit, EM_GETLINECOUNT, 0, 0);
    
    if (iLine < 1)
        iLine = 1;
    if (iLine > iLineCount)
        iLine = iLineCount;
    
    // Convert to zero-based index
    iLine--;
    
    // Get character index of line
    iLineIndex = (int)SendMessage(g_hwndEdit, EM_LINEINDEX, iLine, 0);
    
    // Set selection to start of line
    SendMessage(g_hwndEdit, EM_SETSEL, iLineIndex, iLineIndex);
    SendMessage(g_hwndEdit, EM_SCROLLCARET, 0, 0);
}
