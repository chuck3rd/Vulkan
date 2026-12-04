#ifndef WIN32_H
#define WIN32_H

/*
-Project-> Properties-> drop down Linker-> All Options-> SubSystem-> Console (/SUBSYSTEM:CONSOLE)
-Console (/SUBSYSTEM:CONSOLE)  main entry point is main function.  Displays window and console.
-Windows (/SUBSYSTEM:WINDOWS)  main entry point is winmain function. Display window without the console.
-entry point from the linker and all options - mainCRTStartup
*/




#include<Windows.h>

LRESULT CALLBACK window_procedure(HWND window, UINT message, WPARAM w_param, LPARAM l_param);

bool message_loop(MSG&);




class Window
{
private:
public:
    HINSTANCE instance = nullptr;
    HWND      hwnd = nullptr;
    MSG       msg = {};

    Window(int, int);
};

#endif // !WIN32_H