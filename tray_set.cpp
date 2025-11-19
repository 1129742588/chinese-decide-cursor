#include"tray_set.h"


// 全局变量
NOTIFYICONDATA g_trayData;
HMENU g_trayMenu = NULL;





// 添加托盘图标
void AddTrayIcon(HWND hwnd) 
{
    ZeroMemory(&g_trayData, sizeof(NOTIFYICONDATA));
    g_trayData.cbSize = sizeof(NOTIFYICONDATA);
    g_trayData.hWnd = hwnd;
    g_trayData.uID = ID_TRAYICON;
    g_trayData.uFlags = NIF_MESSAGE | NIF_TIP;
    g_trayData.uCallbackMessage = WM_TRAYICON;
    wcscpy_s(g_trayData.szTip, L"鼠标随中英文改变");

    Shell_NotifyIcon(NIM_ADD, &g_trayData);
}

// 删除托盘图标
void RemoveTrayIcon()
{
    Shell_NotifyIcon(NIM_DELETE, &g_trayData);
}

// 创建托盘菜单
void CreateTrayMenu() 
{
    g_trayMenu = CreatePopupMenu();
    AppendMenu(g_trayMenu, MF_STRING, IDM_EXIT, L"退出");
}

// 显示托盘菜单
void ShowTrayMenu(HWND hwnd) 
{
    POINT pt;
    GetCursorPos(&pt);

    SetForegroundWindow(hwnd);
    TrackPopupMenu(g_trayMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, NULL);
    PostMessage(hwnd, WM_NULL, 0, 0);
}


