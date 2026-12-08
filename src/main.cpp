#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tchar.h>
#include "../include/cilipo/resource.h"

static const TCHAR kWindowClass[] = _T("CilipoMainWindow");
static const TCHAR kWindowTitle[] = _T("Cilipo");
static const int kButtonCopy = 1001;
static const int kButtonClear = 1002;
static const int kHistoryList = 1003;

static HWND g_list = NULL;
static HWND g_status = NULL;
static HWND g_nextViewer = NULL;
static WINDOWPLACEMENT g_previousPlacement;
static DWORD g_previousStyle = 0;
static BOOL g_fullscreen = FALSE;
static TCHAR g_historyPath[MAX_PATH];

static BOOL InitializeHistoryPath(void)
{
    TCHAR appData[MAX_PATH];
    DWORD length = GetEnvironmentVariable(_T("APPDATA"), appData, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return FALSE;
    if (_sntprintf(g_historyPath, MAX_PATH, _T("%s\\Cilipo"), appData) < 0) return FALSE;
    CreateDirectory(g_historyPath, NULL);
    if (_sntprintf(g_historyPath, MAX_PATH, _T("%s\\Cilipo\\history.dat"), appData) < 0) return FALSE;
    return TRUE;
}

/* Each record is a character count followed by TCHAR data. */
static BOOL SaveHistoryEntry(LPCTSTR text)
{
    HANDLE file;
    DWORD length = (DWORD)_tcslen(text);
    DWORD written;
    BOOL ok;
    if (!g_historyPath[0]) return FALSE;
    file = CreateFile(g_historyPath, FILE_APPEND_DATA, FILE_SHARE_READ, NULL,
        OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) return FALSE;
    ok = WriteFile(file, &length, sizeof(length), &written, NULL) &&
         written == sizeof(length);
    if (ok)
    {
        DWORD bytes = length * sizeof(TCHAR);
        ok = WriteFile(file, text, bytes, &written, NULL) && written == bytes;
    }
    CloseHandle(file);
    return ok;
}

static void LoadHistory(void)
{
    HANDLE file;
    DWORD length, readBytes;
    TCHAR buffer[32768];
    if (!g_list || !g_historyPath[0]) return;
    file = CreateFile(g_historyPath, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) return;
    while (ReadFile(file, &length, sizeof(length), &readBytes, NULL) &&
           readBytes == sizeof(length))
    {
        DWORD bytes;
        if (length == 0 || length > 32767) break;
        bytes = length * sizeof(TCHAR);
        if (!ReadFile(file, buffer, bytes, &readBytes, NULL) || readBytes != bytes) break;
        buffer[length] = 0;
        SendMessage(g_list, LB_ADDSTRING, 0, (LPARAM)buffer);
    }
    CloseHandle(file);
}

static void DeleteSavedHistory(void)
{
    HANDLE file;
    if (!g_historyPath[0]) return;
    file = CreateFile(g_historyPath, GENERIC_WRITE, FILE_SHARE_READ, NULL,
        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
}


static void SetStatus(LPCTSTR message)
{
    if (g_status) SetWindowText(g_status, message);
}

static void ToggleFullscreen(HWND hwnd)
{
    if (!g_fullscreen)
    {
        g_previousPlacement.length = sizeof(WINDOWPLACEMENT);
        GetWindowPlacement(hwnd, &g_previousPlacement);
        g_previousStyle = (DWORD)GetWindowLong(hwnd, GWL_STYLE);
        {
            MONITORINFO mi;
            mi.cbSize = sizeof(MONITORINFO);
            if (GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi))
            {
                SetWindowLong(hwnd, GWL_STYLE, (LONG)(g_previousStyle & ~WS_OVERLAPPEDWINDOW));
                SetWindowPos(hwnd, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top,
                    mi.rcMonitor.right - mi.rcMonitor.left,
                    mi.rcMonitor.bottom - mi.rcMonitor.top,
                    SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
                g_fullscreen = TRUE;
            }
        }
    }
    else
    {
        SetWindowLong(hwnd, GWL_STYLE, (LONG)g_previousStyle);
        SetWindowPlacement(hwnd, &g_previousPlacement);
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
            SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
        g_fullscreen = FALSE;
    }
}

static void CaptureClipboardText(HWND hwnd)
{
    HANDLE data = NULL;
    LPCTSTR text = NULL;
    int index;
    int length;

    if (!g_list || !OpenClipboard(hwnd)) return;

#ifdef UNICODE
    data = GetClipboardData(CF_UNICODETEXT);
#else
    data = GetClipboardData(CF_TEXT);
#endif
    if (!data)
    {
        CloseClipboard();
        return;
    }

    text = (LPCTSTR)GlobalLock(data);
    if (!text)
    {
        CloseClipboard();
        return;
    }

    length = (int)_tcslen(text);
    if (length > 0 && length <= 32767)
    {
        BOOL duplicate = FALSE;
        int count = (int)SendMessage(g_list, LB_GETCOUNT, 0, 0);
        for (index = 0; index < count; ++index)
        {
            int itemLength = (int)SendMessage(g_list, LB_GETTEXTLEN, index, 0);
            if (itemLength == length)
            {
                LPTSTR existing = (LPTSTR)GlobalAlloc(GPTR, (SIZE_T)(length + 1) * sizeof(TCHAR));
                if (existing)
                {
                    SendMessage(g_list, LB_GETTEXT, index, (LPARAM)existing);
                    if (_tcscmp(existing, text) == 0) duplicate = TRUE;
                    GlobalFree(existing);
                }
            }
            if (duplicate) break;
        }

        if (!duplicate)
        {
            int added = (int)SendMessage(g_list, LB_ADDSTRING, 0, (LPARAM)text);
            if (added != LB_ERR && added != LB_ERRSPACE)
            {
                SendMessage(g_list, LB_SETCURSEL, added, 0);
                SetStatus(_T("Clipboard text added to history."));
            }
        }
    }

    GlobalUnlock(data);
    CloseClipboard();
}

static void CopySelectedText(HWND hwnd)
{
    int index;
    int length;
    HGLOBAL memory;
    LPTSTR text;

    if (!g_list) return;
    index = (int)SendMessage(g_list, LB_GETCURSEL, 0, 0);
    if (index == LB_ERR)
    {
        SetStatus(_T("Select an entry first."));
        return;
    }

    length = (int)SendMessage(g_list, LB_GETTEXTLEN, index, 0);
    if (length == LB_ERR || length < 0) return;

    memory = GlobalAlloc(GMEM_MOVEABLE, (SIZE_T)(length + 1) * sizeof(TCHAR));
    if (!memory) return;
    text = (LPTSTR)GlobalLock(memory);
    if (!text) { GlobalFree(memory); return; }
    SendMessage(g_list, LB_GETTEXT, index, (LPARAM)text);
    GlobalUnlock(memory);

    if (!OpenClipboard(hwnd)) { GlobalFree(memory); SetStatus(_T("Clipboard is busy.")); return; }
    EmptyClipboard();
#ifdef UNICODE
    if (!SetClipboardData(CF_UNICODETEXT, memory))
#else
    if (!SetClipboardData(CF_TEXT, memory))
#endif
    {
        CloseClipboard();
        GlobalFree(memory);
        SetStatus(_T("Could not update the clipboard."));
        return;
    }
    CloseClipboard();
    SetStatus(_T("Copied selected entry."));
}

static void ClearHistory(void)
{
    if (g_list) SendMessage(g_list, LB_RESETCONTENT, 0, 0);
    SetStatus(_T("History cleared."));
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        {
            HINSTANCE instance = ((LPCREATESTRUCT)lParam)->hInstance;
            HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
            HWND copyButton = CreateWindow(_T("BUTTON"), _T("Copy"),
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 12, 12, 88, 28,
                hwnd, (HMENU)kButtonCopy, instance, NULL);
            HWND clearButton = CreateWindow(_T("BUTTON"), _T("Clear history"),
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 108, 12, 110, 28,
                hwnd, (HMENU)kButtonClear, instance, NULL);
            g_list = CreateWindow(_T("LISTBOX"), NULL,
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER |
                LBS_NOTIFY | LBS_NOINTEGRALHEIGHT,
                12, 50, 560, 300, hwnd, (HMENU)kHistoryList, instance, NULL);
            g_status = CreateWindow(_T("STATIC"), _T("Waiting for clipboard text..."),
                WS_CHILD | WS_VISIBLE, 12, 360, 560, 22, hwnd, NULL, instance, NULL);

            if (copyButton) SendMessage(copyButton, WM_SETFONT, (WPARAM)font, TRUE);
            if (clearButton) SendMessage(clearButton, WM_SETFONT, (WPARAM)font, TRUE);
            if (g_list) SendMessage(g_list, WM_SETFONT, (WPARAM)font, TRUE);
            if (g_status) SendMessage(g_status, WM_SETFONT, (WPARAM)font, TRUE);

            /* SetClipboardViewer works on Windows 2000 and later. */
            g_nextViewer = SetClipboardViewer(hwnd);
            return 0;
        }

    case WM_DRAWCLIPBOARD:
        CaptureClipboardText(hwnd);
        if (g_nextViewer) SendMessage(g_nextViewer, message, wParam, lParam);
        return 0;

    case WM_CHANGECBCHAIN:
        if ((HWND)wParam == g_nextViewer)
            g_nextViewer = (HWND)lParam;
        else if (g_nextViewer)
            SendMessage(g_nextViewer, message, wParam, lParam);
        return 0;

    case WM_SIZE:
        if (g_list && g_status)
        {
            int width = LOWORD(lParam);
            int height = HIWORD(lParam);
            MoveWindow(g_list, 12, 50, width - 24, height - 100, TRUE);
            MoveWindow(g_status, 12, height - 38, width - 24, 22, TRUE);
        }
        return 0;

    case WM_COMMAND:
        if (LOWORD(wParam) == kButtonCopy) { CopySelectedText(hwnd); return 0; }
        if (LOWORD(wParam) == kButtonClear) { ClearHistory(); return 0; }
        break;

    case WM_KEYDOWN:
        if (wParam == VK_F11 ||
            (wParam == VK_RETURN && (GetKeyState(VK_MENU) & 0x8000)))
        { ToggleFullscreen(hwnd); return 0; }
        if (wParam == VK_ESCAPE && g_fullscreen)
        { ToggleFullscreen(hwnd); return 0; }
        break;

    case WM_DESTROY:
        ChangeClipboardChain(hwnd, g_nextViewer);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, message, wParam, lParam);
}

int APIENTRY _tWinMain(HINSTANCE instance, HINSTANCE, LPTSTR, int showCommand)
{
    WNDCLASS wc;
    HWND hwnd;
    MSG message;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(instance, MAKEINTRESOURCE(IDI_CILIPO));
    if (!wc.hIcon) wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = kWindowClass;
    if (!RegisterClass(&wc)) return 1;

    hwnd = CreateWindow(kWindowClass, kWindowTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 600, 440, NULL, NULL, instance, NULL);
    if (!hwnd) return 1;
    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);
    while (GetMessage(&message, NULL, 0, 0) > 0)
    { TranslateMessage(&message); DispatchMessage(&message); }
    return (int)message.wParam;
}
