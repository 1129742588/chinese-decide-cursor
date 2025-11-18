#include <Windows.h>
#include <iostream>

#define IMC_GETCONVERSIONMODE 0x001
using namespace std;

void getstatus()
{

	HWND win = GetForegroundWindow();
    if (!win)
    {
        cout << "HWND失败！" << endl;
        return;
    }

    HWND imewin = ImmGetDefaultIMEWnd(win);
    if (!imewin)
    {
        cout << "imewin获取失败！" << endl;
        return;
    }

    LRESULT status = SendMessage(imewin, WM_IME_CONTROL, (WPARAM)IMC_GETCONVERSIONMODE, 0);
    
    cout << "IME状态: " << status << endl;
    if ((status & IME_CMODE_NATIVE) == 1)
    {
        cout << "中文" << endl;

    }
    else if((status & IME_CMODE_NATIVE) == 0)
    {
        cout << "英文" << endl;
    }

    DWORD win_id = GetWindowThreadProcessId(win, nullptr);
    DWORD imewin_id = GetWindowThreadProcessId(imewin, nullptr);
    cout << "win_id   : " << win_id << std::endl;
    cout << "imewin_id: " << imewin_id << std::endl;

    if (!win_id)
    {
        cout << "thread_id失败！" << endl;
        return;
    }

}
int main()
{
    while (1)
    {
        
        Sleep(2000);
        system("cls");
        getstatus();
        //break;
    }
}