#include<iostream>
#include"change_mouse.h"
#include"get_chinese_status.h"

#define DELAY 50
using namespace std;



int main()
{
    SystemParametersInfo(SPI_SETCURSORS, 0, NULL, SPIF_SENDCHANGE);
    while (1)
    {
        
        Sleep(DELAY);
        system("cls");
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
}