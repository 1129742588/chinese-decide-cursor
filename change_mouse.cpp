#include"change_mouse.h"
using namespace std;

struct CURSOR_FILE
{
    LPCWSTR filename;
    int cursorid;
};

vector<CURSOR_FILE> cursor_file_zn =
{
    {L"./chinese/32512_zn.ani",32512},//光标
    {L"./chinese/32513_zn.ani",32513},//文本
    {L"./chinese/32514_zn.ani",32514},//忙碌
    {L"./chinese/32515_zn.ani",32515},//精确
    {L"./chinese/32649_zn.ani",32649} //手势
};
vector<CURSOR_FILE> cursor_file_en =
{
    {L"./english/32512_en.ani",32512},//光标
    {L"./english/32513_en.ani",32513},//文本
    {L"./english/32514_en.ani",32514},//忙碌
    {L"./english/32515_en.ani",32515},//精确
    {L"./english/32649_en.ani",32649} //手势
};
static int lastStatus = -1; // 上次状态




// 加载cur或ani文件并替换系统光标零零零零LLLL
bool LoadAndSetCursor(LPCWSTR curFileName, int cursorId)
{
    // 加载.cur文件
    HCURSOR newCursor = LoadCursorFromFile(curFileName);
    if (!newCursor) 
    {
        //没有对应文件就跳过
        return false;
    }

    // 替换系统光标
    if (!SetSystemCursor(newCursor, cursorId))
    {
        int result = MessageBoxW(NULL, L"替换系统光标失败，即将退出！", L"警告", MB_OKCANCEL | MB_ICONWARNING);
        return false;
    }

    return true;
}

// 根据IME状态改变鼠标颜色
void ChangeMouse(int imeStatus)
{
    //判断状态是否更新
    if (lastStatus == imeStatus)
    {
        return;
    }
    lastStatus = imeStatus;

    //根据状态调用修改鼠标函数
    if (imeStatus == 1)
    {
        //中文
        for (size_t i = 0; i < cursor_file_zn.size(); i++)
        {
            LoadAndSetCursor(cursor_file_zn[i].filename, cursor_file_zn[i].cursorid); 
        }
        return;
    }
    else 
    {
        //英文
        for (size_t j = 0; j < cursor_file_zn.size(); j++)
        {
            LoadAndSetCursor(cursor_file_en[j].filename, cursor_file_en[j].cursorid); 
        }
        return;
    }

    int result = MessageBoxW(NULL, L"改变鼠标颜色出错，即将退出！", L"警告", MB_OKCANCEL | MB_ICONWARNING);

}

void RestoreMouse()
{
    SystemParametersInfo(SPI_SETCURSORS, 0, NULL, SPIF_SENDCHANGE);
}

