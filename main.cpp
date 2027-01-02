#include <Windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

// Functions from Section4_Port.cpp
void DrawSection4();
void Port4_Update(float deltaTime);

// Window procedure
LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (msg)
    {
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// Main program
int main()
{
    HINSTANCE instance = GetModuleHandle(NULL);

    WNDCLASSA wc = {};
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = "PortWindow";

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA(
        "PortWindow",
        "Section 4 - Marine Port",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        100, 100, 1100, 750,
        NULL, NULL, instance, NULL
    );

    if (!hwnd)
        return 1;

    HDC dc = GetDC(hwnd);

    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW |
                  PFD_SUPPORT_OPENGL |
                  PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 24;
    pfd.iLayerType = PFD_MAIN_PLANE;

    int format = ChoosePixelFormat(dc, &pfd);

    if (!format || !SetPixelFormat(dc, format, &pfd))
        return 2;

    HGLRC context = wglCreateContext(dc);

    if (!context || !wglMakeCurrent(dc, context))
        return 3;

    glEnable(GL_DEPTH_TEST);

    glClearColor(0.05f, 0.08f, 0.18f, 1.0f);

    MSG msg = {};
    DWORD previousTime = GetTickCount();

    while (true)
    {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                goto ExitLoop;

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        DWORD currentTime = GetTickCount();

        float deltaTime =
            (currentTime - previousTime) / 1000.0f;

        previousTime = currentTime;

        if (deltaTime > 0.05f)
            deltaTime = 0.05f;

        Port4_Update(deltaTime);

        glClear(GL_COLOR_BUFFER_BIT |
                GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        gluPerspective(45.0, 1100.0 / 750.0,
                       0.1, 100.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        gluLookAt(
            12, 10, 16,
            0, 2, 0,
            0, 1, 0
        );

        DrawSection4();

        SwapBuffers(dc);
    }

ExitLoop:

    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(context);
    ReleaseDC(hwnd, dc);

    return 0;
}