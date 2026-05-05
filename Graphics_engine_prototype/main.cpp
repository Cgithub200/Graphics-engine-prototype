#include "Defines.h"

#pragma comment (lib, "d3d11.lib")

#include "Engine.h"
#include "functions.h"



// Forward declarations of functions included in this code module:
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);





// Bitmap info (describes our buffer to Windows)
BITMAPINFO gBitmapInfo = {};

// Forward declaration
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);


Engine tempengine = Engine();

// Entry point
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow)
{
    const wchar_t CLASS_NAME[] = L"StretchDIBitsExample";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"StretchDIBits Renderer",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        WIDTH, HEIGHT,
        nullptr, nullptr,
        hInstance,
        nullptr
    );

    ShowWindow(hwnd, nCmdShow);

    tempengine.Initialize();
    tempengine.Render(hwnd);
    tempengine.Run(hwnd);

    

    return 0;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        StretchDIBits(
            hdc,
            0, 0, WIDTH, HEIGHT,   // destination
            0, 0, WIDTH, HEIGHT,   // source
            tempengine.renderer.GetPixelData().data(),
            tempengine.renderer.GetBitmapInfo(),
            DIB_RGB_COLORS,
            SRCCOPY
        );

        EndPaint(hwnd, &ps);
        return 0;
    }


    case WM_DESTROY:
    {
        PostQuitMessage(0);
        return 0;
    }

    case WM_KEYDOWN:
    {
        const float moveSpeed = 0.5f;
        const float rotateSpeed = 0.55f;
        DebugOutput("\n\n\n-----\n");
        switch (wParam)
        {
        case 'W': // forward
            tempengine.camera.MoveForward(moveSpeed);
            tempengine.Render(hwnd);
            break;

        case 'S': // backward
            tempengine.camera.MoveBackward(moveSpeed);
            tempengine.Render(hwnd);
            break;

        case 'A': // strafe left
        {
            break;
        }

        case 'D': // strafe right
        {
            break;
        }

        case VK_LEFT: // rotate left
            tempengine.camera.RotateYaw(-rotateSpeed);
            tempengine.Render(hwnd);
            break;

        case VK_RIGHT: // rotate right
            tempengine.camera.RotateYaw(rotateSpeed);
            tempengine.Render(hwnd);
            break;

        case VK_UP: // look up
            tempengine.camera.RotatePitch(-rotateSpeed);
            tempengine.Render(hwnd);
            break;

        case VK_DOWN: // look down
            tempengine.camera.RotatePitch(rotateSpeed);
            tempengine.Render(hwnd);
            break;
        }
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
}


struct Pixel {
    unsigned char b, g, r, a;
};

