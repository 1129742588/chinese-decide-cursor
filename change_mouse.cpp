#include"change_mouse.h"
using namespace std;

struct CURSOR_FILE
{
    LPCWSTR filename;
    int cursorid;
};

vector<CURSOR_FILE> cursor_file_zh =
{
    {L"./chinese/32512_zh.ani",32512},//光标
    {L"./chinese/32513_zh.ani",32513},//文本
    {L"./chinese/32514_zh.ani",32514},//忙碌
    {L"./chinese/32515_zh.ani",32515},//精确
    {L"./chinese/32649_zh.ani",32649} //手势
};
vector<CURSOR_FILE> cursor_file_zh_cur =
{
    {L"./chinese/32512_zh.cur",32512},//光标
    {L"./chinese/32513_zh.cur",32513},//文本
    {L"./chinese/32514_zh.cur",32514},//忙碌
    {L"./chinese/32515_zh.cur",32515},//精确
    {L"./chinese/32649_zh.cur",32649} //手势
};
vector<CURSOR_FILE> cursor_file_en =
{
    {L"./english/32512_en.ani",32512},//光标
    {L"./english/32513_en.ani",32513},//文本
    {L"./english/32514_en.ani",32514},//忙碌
    {L"./english/32515_en.ani",32515},//精确
    {L"./english/32649_en.ani",32649} //手势
};
vector<CURSOR_FILE> cursor_file_en_cur =
{
    {L"./english/32512_en.cur",32512},//光标
    {L"./english/32513_en.cur",32513},//文本
    {L"./english/32514_en.cur",32514},//忙碌
    {L"./english/32515_en.cur",32515},//精确
    {L"./english/32649_en.cur",32649} //手势
};
static int lastStatus = -1; // 上次状态




// 加载cur或ani文件并替换系统光标零零零零LLLL
bool LoadAndSetCursor(LPCWSTR curFileName, int cursorId)
{
    // 加载文件
    HCURSOR newCursor = LoadCursorFromFile(curFileName);
    if (!newCursor) 
    {
        //没有对应文件就跳过
        return false;
    }

    // 替换系统光标
    if (!SetSystemCursor(newCursor, cursorId))
    {
        //int result = MessageBoxW(NULL, L"替换系统光标失败，即将退出！", L"警告", MB_OKCANCEL | MB_ICONWARNING);
        return true;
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
        for (size_t i = 0; i < cursor_file_zh.size(); i++)
        {
            bool is_ani= LoadAndSetCursor(cursor_file_zh[i].filename, cursor_file_zh[i].cursorid);
            if (!is_ani)
            {
                LoadAndSetCursor(cursor_file_zh_cur[i].filename, cursor_file_zh_cur[i].cursorid);
            }
        }
        return;
    }
    else 
    {
        //英文
        for (size_t j = 0; j < cursor_file_en.size(); j++)
        {
            bool is_ani= LoadAndSetCursor(cursor_file_en[j].filename, cursor_file_en[j].cursorid);
            if (!is_ani)
            {
                LoadAndSetCursor(cursor_file_en_cur[j].filename, cursor_file_en_cur[j].cursorid);
            }
        }
        return;
    }

    int result = MessageBoxW(NULL, L"改变鼠标颜色出错，即将退出！", L"警告", MB_OKCANCEL | MB_ICONWARNING);

}

void RestoreMouse()
{
    SystemParametersInfo(SPI_SETCURSORS, 0, NULL, SPIF_SENDCHANGE);
}

