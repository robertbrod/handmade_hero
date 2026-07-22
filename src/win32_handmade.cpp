#include <windows.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    MessageBoxA(0, "Hello, World!", "Handmade Hero", MB_OK | MB_ICONINFORMATION);

    return 0;
}