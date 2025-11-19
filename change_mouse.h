#pragma once
#include <Windows.h>
#include <iostream>
#include<vector>


//加载鼠标样式并替换
bool LoadAndSetCursor(LPCWSTR curFileName, int cursorId);

//替换函数
void ChangeMouse(int imeStatus);

//恢复鼠标
void RestoreMouse();