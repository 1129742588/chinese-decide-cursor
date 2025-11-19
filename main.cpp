#include<iostream>
#include<thread>
#include<atomic>
#include"tray_set.h"
#include"change_mouse.h"
#include"get_chinese_status.h"

#define DELAY 50
using namespace std;


// 全局变量
extern NOTIFYICONDATA g_trayData;
extern HMENU g_trayMenu;
atomic<bool> g_running{ true };



//函数声明
void run_one();
void run_while();




// 窗口过程
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) 
{
    switch (msg)
    {
    case WM_CREATE:
        // 初始化托盘
        SetTrayIconFromFile(hwnd,L"./ICO/ico.ico");
        CreateTrayMenu();

        // 在这里启动监测线程
        thread(run_while).detach();  // 分离线程，让其独立运行
        break;

    case WM_TRAYICON:
        // 右键点击显示菜单
        if (lParam == WM_RBUTTONUP) {
            ShowTrayMenu(hwnd);
        }
        break;

    case WM_COMMAND:
        // 处理退出命令
        if (LOWORD(wParam) == IDM_EXIT) 
        {
            g_running = false;  // 通知线程停止
            Sleep(50);
            PostMessage(hwnd, WM_CLOSE, 0, 0);
        }
        break;

    case WM_DESTROY:
        // 清理资源
        g_running = false;  // 确保线程停止
        RemoveTrayIcon();
        if (g_trayMenu) 
        {
            DestroyMenu(g_trayMenu);
        }
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// Windows程序入口点（无控制台窗口）
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) 
{ 
    //注册窗口
    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"IMTipTray";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClass(&wc))
    {
        MessageBoxW(NULL, L"失败，即将退出！", L"警告", MB_OKCANCEL | MB_ICONWARNING);
        return 1;
    }

    // 创建隐藏窗口
    HWND hwnd = CreateWindow(
        wc.lpszClassName,
        L"",
        WS_OVERLAPPEDWINDOW,
        0, 0, 0, 0,
        NULL, NULL, hInstance, NULL
    );

    // 消息循环（保持程序运行）
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) 
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}



























void run_one()
{
    Sleep(DELAY);
    int is_chinese = GetChineseStatus();

    if (is_chinese == 1)
    {
        ChangeMouse(1);

    }
    else if (is_chinese == 0)
    {
        ChangeMouse(0);
    }
    else
    {
        SystemParametersInfo(SPI_SETCURSORS, 0, NULL, SPIF_SENDCHANGE);
    }
}



void run_while()
{
    while (g_running)
    {
        
        Sleep(DELAY);
        int is_chinese= GetChineseStatus();

        if (is_chinese==1)
        {
            ChangeMouse(1);
            
        }
        else if (is_chinese==0)
        {
            ChangeMouse(0);
        }
        else
        {
            SystemParametersInfo(SPI_SETCURSORS, 0, NULL, SPIF_SENDCHANGE);
            break;
        }
    }

    SystemParametersInfo(SPI_SETCURSORS, 0, NULL, SPIF_SENDCHANGE);
    int result = MessageBoxW(NULL, L"替换系统光标失败，即将退出！", L"警告", MB_OKCANCEL | MB_ICONWARNING);
    Sleep(1);
    return ;
}