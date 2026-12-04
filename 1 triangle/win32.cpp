#include"win32.h"




Window::Window(int width, int height)
{
    const char* NAME = "Class Name.";

    //struct
    WNDCLASS window_class =
    {
        0,                      //UINT      style;
        window_procedure,       //WNDPROC   lpfnWndProc;
        0,                      //int       cbClsExtra;
        0,                      //int       cbWndExtra;
        instance,               //HINSTANCE hInstance;
        0,                      //HICON     hIcon;
        0,                      //HCURSOR   hCursor;
        0,                      //HBRUSH    hbrBackground;
        0,                      //LPCWSTR   lpszMenuName;
        (LPCWSTR)NAME           //LPCWSTR   lpszClassName;
    };

    this->instance = (HINSTANCE)GetModuleHandle(NULL);

    RegisterClass(&window_class);

    this->hwnd = CreateWindowEx
    (
        0,                      //DWORD     dwExStyle,
        (LPCWSTR)NAME,          //LPCWSTR   lpClassName,
        L"Window Name.",        //LPCWSTR   lpWindowName,
        WS_OVERLAPPEDWINDOW,    //DWORD     dwStyle,
        CW_USEDEFAULT,          //int       X,
        CW_USEDEFAULT,          //int       Y,
        width,                  //int       nWidth,
        height,                 //int       nHeight,
        NULL,                   //HWND      hWndParent,
        NULL,                   //HMENU     hMenu,
        this->instance,         //HINSTANCE hInstance,
        NULL                    //LPVOID    lpParam
    );

    ShowWindow(hwnd, SW_SHOW);
}



/*
int main()
{
    Window window(800, 600);

    while (message_loop(window.msg))
    {

    }

    return 0;
}




int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nShowCmd)
{
    Window window(800, 600);

    while (message_loop(window.msg))
    {

    }

    return 0;
}
*/



LRESULT CALLBACK window_procedure(HWND window, UINT message, WPARAM w_param, LPARAM l_param)
{
    if (message == WM_DESTROY)
    {
        PostQuitMessage(0);
        return 0;
    }
    else if (message == WM_PAINT)
    {
        PAINTSTRUCT paint_struct;

        HDC handle_device_context = BeginPaint(window, &paint_struct);

        FillRect(handle_device_context, &paint_struct.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));

        EndPaint(window, &paint_struct);

        return 0;
    }

    return DefWindowProc(window, message, w_param, l_param);
}




bool message_loop(MSG& msg)
{
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (msg.message == WM_QUIT)
    {
        return false;
    }

    return true;
}