#include <windows.h>

#define internal static
#define local_persist static
#define global_variable static

// TODO: Global for now
global_variable bool isRunning;
global_variable BITMAPINFO bitmapInfo;
global_variable void *bitmapMemory;
global_variable HBITMAP bitmapHandle;
global_variable HDC bitmapDeviceContext;

internal void Win32ResizeDIBSection(int width, int height) {
  // TODO: Bulletproof this
  // Maybe don't free first, free after, then free first if that fails

  if (bitmapHandle) {
    DeleteObject(bitmapHandle);
  }

  if (!bitmapDeviceContext) {
    // TODO: Should we recreate these under certain special circumstances
    bitmapDeviceContext = CreateCompatibleDC(0);
  }

  bitmapInfo.bmiHeader.biSize = sizeof(bitmapInfo.bmiHeader);
  bitmapInfo.bmiHeader.biWidth = width;
  bitmapInfo.bmiHeader.biHeight = height;
  bitmapInfo.bmiHeader.biPlanes = 1;
  bitmapInfo.bmiHeader.biBitCount = 32;
  bitmapInfo.bmiHeader.biCompression = BI_RGB;

  bitmapHandle = CreateDIBSection(bitmapDeviceContext, &bitmapInfo,
                                  DIB_RGB_COLORS, &bitmapMemory, 0, 0);
}

internal void Win32UpdateWindow(HDC deviceContext, int x, int y, int width,
                                int height) {
  StretchDIBits(deviceContext, x, y, width, height, x, y, width, height,
                bitmapMemory, &bitmapInfo, DIB_RGB_COLORS, SRCCOPY);
}

LRESULT CALLBACK MainWindowCallback(HWND window, UINT message, WPARAM wParam,
                                    LPARAM lParam) {

  LRESULT result = 0;

  switch (message) {
  case WM_SIZE: {
    RECT clientRect;
    GetClientRect(window, &clientRect);
    int width = clientRect.right - clientRect.left;
    int height = clientRect.bottom - clientRect.top;
    Win32ResizeDIBSection(width, height);
  } break;

  case WM_CLOSE: {
    // TODO: Handle this with a message to the user
    isRunning = false;
  } break;

  case WM_ACTIVATEAPP: {
    OutputDebugStringA("WM_ACTIVATEAPP\n");
  } break;

  case WM_DESTROY: {
    // TODO: Hand this as an error
    isRunning = false;
  } break;

  case WM_PAINT: {
    PAINTSTRUCT paint;
    HDC deviceContext = BeginPaint(window, &paint);
    int x = paint.rcPaint.left;
    int y = paint.rcPaint.top;
    int height = paint.rcPaint.bottom - paint.rcPaint.top;
    int width = paint.rcPaint.right - paint.rcPaint.left;
    Win32UpdateWindow(deviceContext, x, y, width, height);
    EndPaint(window, &paint);
  } break;

  default: {
    // OutputDebugStringA("default\n");
    result = DefWindowProc(window, message, wParam, lParam);
  } break;
  }

  return result;
}

int WINAPI WinMain(HINSTANCE intance, HINSTANCE prevInstance, LPSTR commandLine,
                   int showCode) {
  WNDCLASSA windowClass = {};

  windowClass.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
  windowClass.lpfnWndProc = MainWindowCallback;
  windowClass.hInstance = intance;
  // windowClass.hIcon;
  windowClass.lpszClassName = "HandmadeHeroWindowClass";

  if (RegisterClassA(&windowClass)) {
    HWND windowHandle = CreateWindowExA(
        0, windowClass.lpszClassName, "Handmade Hero",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT,
        CW_USEDEFAULT, CW_USEDEFAULT, 0, 0, intance, 0);

    if (windowHandle) {
      isRunning = true;
      MSG message;
      while (isRunning) {
        BOOL messageResult = GetMessage(&message, 0, 0, 0);
        if (messageResult > 0) {
          TranslateMessage(&message);
          DispatchMessage(&message);
        } else {
          break;
        }
      }
    } else {
      // TODO: Logging
    }
  } else {
    // TODO: Logging
  }

  return 0;
}