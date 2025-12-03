/*
 * file_ops.c - File I/O operations
 * Handles opening, saving, and file dialogs
 */

#include "file_ops.h"
#include "retropad.h"
#include "editor.h"
#include <commdlg.h>

// Static variables for file dialogs
static OPENFILENAME ofn;

/*
 * File_InitOpenFileName - Initializes the OPENFILENAME structure
 */
static void File_InitOpenFileName(HWND hwnd, LPTSTR szFile, LPCTSTR szFilter,
                                  LPCTSTR szTitle, DWORD dwFlags)
{
    ZeroMemory(&ofn, sizeof(OPENFILENAME));
    
    ofn.lStructSize = sizeof(OPENFILENAME);
    ofn.hwndOwner = hwnd;
    ofn.hInstance = g_hInst;
    ofn.lpstrFilter = szFilter;
    ofn.lpstrFile = szFile;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = szTitle;
    ofn.Flags = dwFlags;
    ofn.lpstrDefExt = TEXT("txt");
}

/*
 * File_New - Creates a new document
 * Prompts to save if the current document is modified
 */
BOOL File_New(HWND hwnd)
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
                return FALSE;
        }
        else if (iRet == IDCANCEL)
        {
            return FALSE;
        }
    }
    
    Editor_Clear();
    g_szFileName[0] = TEXT('\0');
    lstrcpy(g_szTitleName, TEXT("Untitled"));
    UpdateTitle(hwnd);
    
    return TRUE;
}

/*
 * File_Open - Opens a file
 */
BOOL File_Open(HWND hwnd)
{
    TCHAR szFile[MAX_PATH] = TEXT("");
    TCHAR szFilter[] = TEXT("Text Files (*.txt)\0*.txt\0")
                       TEXT("All Files (*.*)\0*.*\0\0");
    HANDLE hFile;
    DWORD dwSize, dwRead;
    LPSTR pszFileText;
    TCHAR* pszText;
    
    // Check if current document needs saving
    if (!File_New(hwnd))
        return FALSE;
    
    // Show Open dialog
    File_InitOpenFileName(hwnd, szFile, szFilter, TEXT("Open"),
                         OFN_HIDEREADONLY | OFN_FILEMUSTEXIST);
    
    if (!GetOpenFileName(&ofn))
        return FALSE;
    
    // Open the file
    hFile = CreateFile(szFile, GENERIC_READ, FILE_SHARE_READ, NULL,
                      OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    
    if (hFile == INVALID_HANDLE_VALUE)
    {
        MessageBox(hwnd, TEXT("Cannot open file!"), TEXT("RetroPad"),
                  MB_OK | MB_ICONERROR);
        return FALSE;
    }
    
    // Get file size
    dwSize = GetFileSize(hFile, NULL);
    
    if (dwSize == INVALID_FILE_SIZE)
    {
        CloseHandle(hFile);
        MessageBox(hwnd, TEXT("Cannot read file!"), TEXT("RetroPad"),
                  MB_OK | MB_ICONERROR);
        return FALSE;
    }
    
    // Allocate memory for file contents (ANSI)
    pszFileText = (LPSTR)malloc(dwSize + 1);
    
    if (pszFileText == NULL)
    {
        CloseHandle(hFile);
        MessageBox(hwnd, TEXT("Not enough memory!"), TEXT("RetroPad"),
                  MB_OK | MB_ICONERROR);
        return FALSE;
    }
    
    // Read file
    if (!ReadFile(hFile, pszFileText, dwSize, &dwRead, NULL))
    {
        CloseHandle(hFile);
        free(pszFileText);
        MessageBox(hwnd, TEXT("Cannot read file!"), TEXT("RetroPad"),
                  MB_OK | MB_ICONERROR);
        return FALSE;
    }
    
    pszFileText[dwSize] = '\0';
    CloseHandle(hFile);
    
    // Convert to TCHAR and set text
#ifdef UNICODE
    pszText = (TCHAR*)malloc((dwSize + 1) * sizeof(TCHAR));
    if (pszText != NULL)
    {
        MultiByteToWideChar(CP_ACP, 0, pszFileText, -1, pszText, dwSize + 1);
        Editor_SetText(pszText);
        free(pszText);
    }
#else
    Editor_SetText(pszFileText);
#endif
    
    free(pszFileText);
    
    // Update filename
    lstrcpy(g_szFileName, szFile);
    lstrcpy(g_szTitleName, ofn.lpstrFileTitle);
    Editor_SetModified(FALSE);
    
    return TRUE;
}

/*
 * File_Save - Saves the current file
 */
BOOL File_Save(HWND hwnd)
{
    if (g_szFileName[0] == TEXT('\0'))
        return File_SaveAs(hwnd);
    else
        return File_SaveFile(hwnd, g_szFileName);
}

/*
 * File_SaveAs - Shows Save As dialog and saves the file
 */
BOOL File_SaveAs(HWND hwnd)
{
    TCHAR szFile[MAX_PATH];
    TCHAR szFilter[] = TEXT("Text Files (*.txt)\0*.txt\0")
                       TEXT("All Files (*.*)\0*.*\0\0");
    
    lstrcpy(szFile, g_szTitleName);
    
    File_InitOpenFileName(hwnd, szFile, szFilter, TEXT("Save As"),
                         OFN_OVERWRITEPROMPT);
    
    if (!GetSaveFileName(&ofn))
        return FALSE;
    
    lstrcpy(g_szFileName, szFile);
    lstrcpy(g_szTitleName, ofn.lpstrFileTitle);
    
    return File_SaveFile(hwnd, szFile);
}

/*
 * File_SaveFile - Saves text to a specified file
 */
BOOL File_SaveFile(HWND hwnd, LPCTSTR szFile)
{
    HANDLE hFile;
    DWORD dwWritten;
    TCHAR* pszText;
    LPSTR pszFileText;
    int iLength;
    BOOL bSuccess = TRUE;
    
    // Get text from edit control
    pszText = Editor_GetText();
    
    if (pszText == NULL)
    {
        MessageBox(hwnd, TEXT("Not enough memory!"), TEXT("RetroPad"),
                  MB_OK | MB_ICONERROR);
        return FALSE;
    }
    
    // Convert to ANSI for file writing
#ifdef UNICODE
    iLength = WideCharToMultiByte(CP_ACP, 0, pszText, -1, NULL, 0, NULL, NULL);
    pszFileText = (LPSTR)malloc(iLength);
    
    if (pszFileText == NULL)
    {
        free(pszText);
        MessageBox(hwnd, TEXT("Not enough memory!"), TEXT("RetroPad"),
                  MB_OK | MB_ICONERROR);
        return FALSE;
    }
    
    WideCharToMultiByte(CP_ACP, 0, pszText, -1, pszFileText, iLength, NULL, NULL);
#else
    pszFileText = pszText;
    iLength = lstrlen(pszFileText);
#endif
    
    // Create/overwrite file
    hFile = CreateFile(szFile, GENERIC_WRITE, 0, NULL,
                      CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    
    if (hFile == INVALID_HANDLE_VALUE)
    {
        MessageBox(hwnd, TEXT("Cannot create file!"), TEXT("RetroPad"),
                  MB_OK | MB_ICONERROR);
        bSuccess = FALSE;
    }
    else
    {
        // Write file
        if (!WriteFile(hFile, pszFileText, iLength - 1, &dwWritten, NULL))
        {
            MessageBox(hwnd, TEXT("Cannot write file!"), TEXT("RetroPad"),
                      MB_OK | MB_ICONERROR);
            bSuccess = FALSE;
        }
        
        CloseHandle(hFile);
    }
    
    // Clean up
    free(pszText);
#ifdef UNICODE
    free(pszFileText);
#endif
    
    if (bSuccess)
    {
        Editor_SetModified(FALSE);
    }
    
    return bSuccess;
}
