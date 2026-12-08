#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tchar.h>
#include "../include/cilipo/resource.h"

static const TCHAR kWindowClass[] = _T("CilipoMainWindow");
static const TCHAR kWindowTitle[] = _T("Cilipo");
static const int kButtonCopy = 1001;
static const int kButtonClear = 1002;
static const int kButtonShortcut = 1004;
static const int kHistoryList = 1003;
static const int kHotkeyId = 1;

static HWND g_list = NULL;
static HWND g_status = NULL;
static HWND g_mainWindow = NULL;
static HWND g_nextViewer = NULL;
static TCHAR g_historyPath[MAX_PATH];
static TCHAR g_settingsPath[MAX_PATH];
static BOOL g_popupMode = FALSE;
static BOOL g_waitingForHotkey = FALSE;
static BOOL g_hotkeyRegistered = FALSE;
static UINT g_hotkeyModifiers = MOD_CONTROL | MOD_SHIFT;
static UINT g_hotkeyKey = 'V';
static DWORD g_normalStyle = WS_OVERLAPPEDWINDOW;
static DWORD g_normalExStyle = 0;

static BOOL InitializePaths(void)
{
    TCHAR appData[MAX_PATH];
    DWORD length = GetEnvironmentVariable(_T("APPDATA"), appData, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return FALSE;

    if (lstrlen(appData) + 9 >= MAX_PATH) return FALSE;
    lstrcpy(g_historyPath, appData);
    lstrcat(g_historyPath, _T("\\Cilipo"));
    CreateDirectory(g_historyPath, NULL);
    lstrcat(g_historyPath, _T("\\history.dat"));

    lstrcpy(g_settingsPath, appData);
    lstrcat(g_settingsPath, _T("\\Cilipo\\settings.ini"));
    return TRUE;
}

static void LoadSettings(void)
{
    g_hotkeyModifiers = GetPrivateProfileInt(_T("Shortcuts"), _T("Modifiers"),
        MOD_CONTROL | MOD_SHIFT, g_settingsPath);
    g_hotkeyKey = GetPrivateProfileInt(_T("Shortcuts"), _T("Key"), 'V', g_settingsPath);
    if (g_hotkeyKey == 0 || g_hotkeyKey == VK_SHIFT ||
        g_hotkeyKey == VK_CONTROL || g_hotkeyKey == VK_MENU)
    {
        g_hotkeyModifiers = MOD_CONTROL | MOD_SHIFT;
        g_hotkeyKey = 'V';
    }
}

static void SaveSettings(void)
{
    TCHAR value[32];
    wsprintf(value, _T("%u"), g_hotkeyModifiers);
    WritePrivateProfileString(_T("Shortcuts"), _T("Modifiers"), value, g_settingsPath);
    wsprintf(value, _T("%u"), g_hotkeyKey);
    WritePrivateProfileString(_T("Shortcuts"), _T("Key"), value, g_settingsPath);
}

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

static BOOL RegisterCurrentHotkey(HWND hwnd)
{
    if (RegisterHotKey(hwnd, kHotkeyId, g_hotkeyModifiers, g_hotkeyKey))
    {
        g_hotkeyRegistered = TRUE;
        return TRUE;
    }
    g_hotkeyRegistered = FALSE;
    return FALSE;
}

static void TogglePopup(HWND hwnd)
{
    if (!g_popupMode)
    {
        RECT work;
        int width = 420;
        int height = 330;
        int x, y;
        SystemParametersInfo(SPI_GETWORKAREA, 0, &work, 0);
        x = work.right - width - 18;
        y = work.bottom - height - 18;
        g_normalStyle = (DWORD)GetWindowLong(hwnd, GWL_STYLE);
        g_normalExStyle = (DWORD)GetWindowLong(hwnd, GWL_EXSTYLE);
        SetWindowLong(hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE | WS_CLIPCHILDREN);
        SetWindowLong(hwnd, GWL_EXSTYLE, g_normalExStyle | WS_EX_TOPMOST | WS_EX_TOOLWINDOW);
        SetWindowPos(hwnd, HWND_TOPMOST, x, y, width, height,
            SWP_FRAMECHANGED | SWP_SHOWWINDOW);
        g_popupMode = TRUE;
        SetFocus(hwnd);
        SetStatus(_T("Clipboard history"));
    }
    else
    {
        SetWindowLong(hwnd, GWL_STYLE, (LONG)g_normalStyle);
        SetWindowLong(hwnd, GWL_EXSTYLE, (LONG)g_normalExStyle);
        SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 600, 440,
            SWP_NOMOVE | SWP_FRAMECHANGED | SWP_SHOWWINDOW);
        g_popupMode = FALSE;
    }
}

static void CaptureClipboardText(HWND hwnd)
{
    HANDLE data = NULL;
    LPCTSTR text = NULL;
    int index, length;
    if (!g_list || !OpenClipboard(hwnd)) return;
#ifdef UNICODE
    data = GetClipboardData(CF_UNICODETEXT);
#else
    data = GetClipboardData(CF_TEXT);
#endif
    if (!data) { CloseClipboard(); return; }
    text = (LPCTSTR)GlobalLock(data);
    if (!text) { CloseClipboard(); return; }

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
                LPTSTR existing = (LPTSTR)GlobalAlloc(GPTR,
                    (SIZE_T)(length + 1) * sizeof(TCHAR));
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
                SaveHistoryEntry(text);
                SetStatus(_T("Clipboard text added to history."));
            }
        }
    }
    GlobalUnlock(data);
    CloseClipboard();
}

static void CopySelectedText(HWND hwnd)
{
    int index, length;
    HGLOBAL memory;
    LPTSTR text;
    if (!g_list) return;
    index = (int)SendMessage(g_list, LB_GETCURSEL, 0, 0);
    if (index == LB_ERR) { SetStatus(_T("Select an entry first.")); return; }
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
    if (g_popupMode) TogglePopup(hwnd);
}

static void ClearHistory(void)
{
    if (g_list) SendMessage(g_list, LB_RESETCONTENT, 0, 0);
    DeleteSavedHistory();
    SetStatus(_T("History cleared."));
}

static void BeginHotkeyChange(void)
{
    g_waitingForHotkey = TRUE;
    if (g_mainWindow) SetFocus(g_mainWindow);
    SetStatus(_T("Press your new shortcut (for example Ctrl+Shift+V)..."));
}

static void LayoutControls(HWND hwnd)
{
    RECT client;
    int width, height;
    GetClientRect(hwnd, &client);
    width = client.right;
    height = client.bottom;
    if (g_list) MoveWindow(g_list, 12, 48, width - 24, height - 88, TRUE);
    if (g_status) MoveWindow(g_status, 12, height - 30, width - 24, 20, TRUE);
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
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 12, 10, 82, 28,
                hwnd, (HMENU)kButtonCopy, instance, NULL);
            HWND clearButton = CreateWindow(_T("BUTTON"), _T("Clear"),
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 102, 10, 82, 28,
                hwnd, (HMENU)kButtonClear, instance, NULL);
            HWND shortcutButton = CreateWindow(_T("BUTTON"), _T("Shortcut"),
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 192, 10, 100, 28,
                hwnd, (HMENU)kButtonShortcut, instance, NULL);
            g_list = CreateWindow(_T("LISTBOX"), NULL,
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER |
                LBS_NOTIFY | LBS_NOINTEGRALHEIGHT,
                12, 48, 576, 300, hwnd, (HMENU)kHistoryList, instance, NULL);
            g_status = CreateWindow(_T("STATIC"), _T("Waiting for clipboard text..."),
                WS_CHILD | WS_VISIBLE, 12, 410, 576, 20, hwnd, NULL, instance, NULL);
            if (copyButton) SendMessage(copyButton, WM_SETFONT, (WPARAM)font, TRUE);
            if (clearButton) SendMessage(clearButton, WM_SETFONT, (WPARAM)font, TRUE);
            if (shortcutButton) SendMessage(shortcutButton, WM_SETFONT, (WPARAM)font, TRUE);
            if (g_list) SendMessage(g_list, WM_SETFONT, (WPARAM)font, TRUE);
            if (g_status) SendMessage(g_status, WM_SETFONT, (WPARAM)font, TRUE);
            LoadHistory();
            g_nextViewer = SetClipboardViewer(hwnd);
            RegisterCurrentHotkey(hwnd);
            return 0;
        }

    case WM_HOTKEY:
        if (wParam == kHotkeyId && !g_waitingForHotkey) TogglePopup(hwnd);
        return 0;

    case WM_DRAWCLIPBOARD:
        CaptureClipboardText(hwnd);
        if (g_nextViewer) SendMessage(g_nextViewer, message, wParam, lParam);
        return 0;

    case WM_CHANGECBCHAIN:
        if ((HWND)wParam == g_nextViewer) g_nextViewer = (HWND)lParam;
        else if (g_nextViewer) SendMessage(g_nextViewer, message, wParam, lParam);
        return 0;

    case WM_SIZE:
        LayoutControls(hwnd);
        return 0;

    case WM_COMMAND:
        if (LOWORD(wParam) == kButtonCopy) { CopySelectedText(hwnd); return 0; }
        if (LOWORD(wParam) == kButtonClear) { ClearHistory(); return 0; }
        if (LOWORD(wParam) == kButtonShortcut) { BeginHotkeyChange(); return 0; }
        if (LOWORD(wParam) == kHistoryList && HIWORD(wParam) == LBN_DBLCLK)
        { CopySelectedText(hwnd); return 0; }
        break;

    case WM_KEYDOWN:
        if (g_waitingForHotkey)
        {
            UINT modifiers = 0;
            UINT key = (UINT)wParam;
            if (key == VK_SHIFT || key == VK_CONTROL || key == VK_MENU) return 0;
            if (GetKeyState(VK_CONTROL) & 0x8000) modifiers |= MOD_CONTROL;
            if (GetKeyState(VK_SHIFT) & 0x8000) modifiers |= MOD_SHIFT;
            if (GetKeyState(VK_MENU) & 0x8000) modifiers |= MOD_ALT;
            if (modifiers == 0) { SetStatus(_T("Use Ctrl, Alt or Shift with a key.")); return 0; }
            if (g_hotkeyRegistered) UnregisterHotKey(hwnd, kHotkeyId);
            g_hotkeyModifiers = modifiers;
            g_hotkeyKey = key;
            if (RegisterCurrentHotkey(hwnd))
            {
                SaveSettings();
                g_waitingForHotkey = FALSE;
                SetStatus(_T("Shortcut saved."));
            }
            else
            {
                g_hotkeyModifiers = MOD_CONTROL | MOD_SHIFT;
                g_hotkeyKey = 'V';
                RegisterCurrentHotkey(hwnd);
                g_waitingForHotkey = FALSE;
                SetStatus(_T("That shortcut is already in use. Previous shortcut restored."));
            }
            return 0;
        }
        if (wParam == VK_ESCAPE && g_popupMode) { TogglePopup(hwnd); return 0; }
        if (wParam == VK_F11) return 0;
        break;

    case WM_DESTROY:
        if (g_hotkeyRegistered) UnregisterHotKey(hwnd, kHotkeyId);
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
    InitializePaths();
    LoadSettings();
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
    g_mainWindow = hwnd;
    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);
    while (GetMessage(&message, NULL, 0, 0) > 0)
    { TranslateMessage(&message); DispatchMessage(&message); }
    return (int)message.wParam;
}
