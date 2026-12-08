#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tchar.h>

static const TCHAR kWindowClass[] = _T("CilipoMainWindow");
static const TCHAR kWindowTitle[] = _T("Cilipo");
static const int kButtonCopy = 1001;
static const int kButtonClear = 1002;
static const int kHistoryList = 1003;

static HWND g_list = NULL;
static HWND g_status = NULL;
static WINDOWPLACEMENT g_previousPlacement;
static DWORD g_previousStyle = 0;
static BOOL g_fullscreen = FALSE;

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
        MONITORINFO mi;
        mi.cbSize = sizeof(MONITORINFO);
        if (GetMonitorInfo(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi))
        {
            SetWindowLong(hwnd, GWL_STYLE, g_previousStyle & ~WS_OVERLAPPEDWINDOW);
            SetWindowPos(hwnd, HWND_TOP,
                mi.rcMonitor.left, mi.rcMonitor.top,
                mi.rcMonitor.right - mi.rcMonitor.left,
                mi.rcMonitor.bottom - mi.rcMonitor.top,
                SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
            g_fullscreen = TRUE;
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

static void CopySelectedText(HWND hwnd)
{
    if (!g_list) return;

    int index = (int)SendMessage(g_list, LB_GETCURSEL, 0, 0);
    if (index == LB_ERR)
    {
        SetStatus(_T("Select an entry first."));
        return;
    }

    int length = (int)SendMessage(g_list, LB_GETTEXTLEN, index, 0);
    if (length == LB_ERR || length < 0) return;

    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, (SIZE_T)(length + 1) * sizeof(TCHAR));
    if (!memory) return;

    LPTSTR text = (LPTSTR)GlobalLock(memory);
    if (!text)
    {
        GlobalFree(memory);
        return;
    }

    SendMessage(g_list, LB_GETTEXT, index, (LPARAM)text);
    GlobalUnlock(memory);

    if (!OpenClipboard(hwnd))
    {
        GlobalFree(memory);
        SetStatus(_T("Clipboard is busy."));
        return;
    }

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

static void ClearHistory()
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
            HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
            HWND copyButton = CreateWindow(_T("BUTTON"), _T("Copy"),
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                12, 12, 88, 28, hwnd, (HMENU)kButtonCopy,
                ((LPCREATESTRUCT)lParam)->hInstance, NULL);
            HWND clearButton = CreateWindow(_T("BUTTON"), _T("Clear history"),
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                108, 12, 110, 28, hwnd, (HMENU)kButtonClear,
                ((LPCREATESTRUCT)lParam)->hInstance, NULL);
            g_list = CreateWindow(_T("LISTBOX"), NULL,
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER |
                LBS_NOTIFY | LBS_NOINTEGRALHEIGHT,
                12, 50, 560, 300, hwnd, (HMENU)kHistoryList,
                ((LPCREATESTRUCT)lParam)->hInstance, NULL);
            g_status = CreateWindow(_T("STATIC"), _T("Cilipo is ready."),
                WS_CHILD | WS_VISIBLE,
                12, 360, 560, 22, hwnd, NULL,
                ((LPCREATESTRUCT)lParam)->hInstance, NULL);

            if (copyButton) SendMessage(copyButton, WM_SETFONT, (WPARAM)font, TRUE);
            if (clearButton) SendMessage(clearButton, WM_SETFONT, (WPARAM)font, TRUE);
            if (g_list) SendMessage(g_list, WM_SETFONT, (WPARAM)font, TRUE);
            if (g_status) SendMessage(g_status, WM_SETFONT, (WPARAM)font, TRUE);

            // Clipboard capture and history persistence will be added in the next milestone.
            return 0;
        }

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
        switch (LOWORD(wParam))
        {
        case kButtonCopy:
            CopySelectedText(hwnd);
            return 0;
        case kButtonClear:
            ClearHistory();
            return 0;
        }
        break;

    case WM_KEYDOWN:
        if (wParam == VK_F11 ||
            (wParam == VK_RETURN && (GetKeyState(VK_MENU) & 0x8000)))
        {
            ToggleFullscreen(hwnd);
            return 0;
        }
        if (wParam == VK_ESCAPE && g_fullscreen)
        {
            ToggleFullscreen(hwnd);
            return 0;
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, message, wParam, lParam);
}

int APIENTRY _tWinMain(HINSTANCE instance, HINSTANCE, LPTSTR, int showCommand)
{
    WNDCLASS wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = kWindowClass;

    if (!RegisterClass(&wc)) return 1;

    HWND hwnd = CreateWindow(kWindowClass, kWindowTitle,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 600, 440,
        NULL, NULL, instance, NULL);

    if (!hwnd) return 1;

    ShowWindow(hwnd, showCommand);
    UpdateWindow(hwnd);

    MSG message;
    while (GetMessage(&message, NULL, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessage(&message);
    }
    return (int)message.wParam;
}
