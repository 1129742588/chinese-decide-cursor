#include"get_chinese_status.h"
using namespace std;
//获取中英文状态
int GetChineseStatus()
{
    int is_chinese = 0;
    HWND win = GetForegroundWindow();
    if (!win)
    {
     //   int result = MessageBoxW(NULL,L"获取聚焦HWND失败，即将退出！",L"警告",MB_OKCANCEL | MB_ICONWARNING);
        return 0;
    }

    HWND imewin = ImmGetDefaultIMEWnd(win);
    if (!imewin)
    {
        //int result = MessageBoxW(NULL, L"获取聚焦ImmHWND失败，即将退出！", L"警告", MB_OKCANCEL | MB_ICONWARNING);
        return 1;
    }

    LRESULT status = SendMessage(imewin, WM_IME_CONTROL, (WPARAM)IMC_GETCONVERSIONMODE, 0);
    if ((status & IME_CMODE_NATIVE) == 1)
    {
        //cout << "中文" << endl;
        is_chinese = 1;
    }
    else if ((status & IME_CMODE_NATIVE) == 0)
    {
        //cout << "英文" << endl;
        is_chinese = 0;
    }
    //结束
    return is_chinese;

}