#pragma once
#include <Windows.h>
#include <iostream>

#define IMC_GETCONVERSIONMODE 0x001

//函数声明***************************************
//获取聚焦窗口中/英文状态
int GetChineseStatus();
