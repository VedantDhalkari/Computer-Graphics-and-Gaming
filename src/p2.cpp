#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <vector>

#define WIDTH 800
#define HEIGHT 600
#define MAX_PARTICLES 300

struct Particle {
    int x, y, z;
    int speed;
    COLORREF color;
    char type; // 'r' = rain, 's' = snow
};

std::vector<Particle> particles;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

void InitParticles() {
    for (int i = 0; i < MAX_PARTICLES; ++i) {
        Particle p;
        p.x = rand() % WIDTH;
        p.y = rand() % HEIGHT;
        p.z = rand() % 100;
        p.speed = (rand() % 5) + 2;
        p.type = (i % 2 == 0) ? 'r' : 's';
        p.color = (p.type == 'r') ? RGB(30, 144, 255) : RGB(255, 255, 255);
        particles.push_back(p);
    }
}

void UpdateParticles() {
    for (auto &p : particles) {
        p.y += p.speed;
        if (p.type == 's') p.x += rand() % 3 - 1; // snow drifts
        if (p.y > HEIGHT || p.x < 0 || p.x > WIDTH) {
            p.x = rand() % WIDTH;
            p.y = 0;
            p.z = rand() % 100;
        }
    }
}

void DrawParticles(HDC hdc) {
    for (auto &p : particles) {
        int size = 5 - (p.z / 25); // simulate depth
        HPEN pen = CreatePen(PS_SOLID, 1, p.color);
        SelectObject(hdc, pen);
        if (p.type == 'r') {
            MoveToEx(hdc, p.x, p.y, NULL);
            LineTo(hdc, p.x, p.y + size * 3);
        } else {
            Ellipse(hdc, p.x, p.y, p.x + size, p.y + size);
        }
        DeleteObject(pen);
    }
}

void DrawFog(HDC hdc) {
    HBRUSH fogBrush = CreateSolidBrush(RGB(200, 200, 200));
    BLENDFUNCTION blend = { AC_SRC_OVER, 0, 50, 0 }; // 50 = transparency level
    AlphaBlend(hdc, 0, 0, WIDTH, HEIGHT, hdc, 0, 0, WIDTH, HEIGHT, blend);
    DeleteObject(fogBrush);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    srand((unsigned)time(0));

    const wchar_t CLASS_NAME[] = L"RainSnowFog3D";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(0, CLASS_NAME, L"Rain, Snow, Fog - 3D", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, WIDTH, HEIGHT, NULL, NULL, hInstance, NULL);

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);

    InitParticles();

    MSG msg = {};
    HDC hdc = GetDC(hwnd);

    while (true) {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return 0;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        RECT rect;
        GetClientRect(hwnd, &rect);
        FillRect(hdc, &rect, (HBRUSH)(COLOR_WINDOW + 1)); // Clear background

        UpdateParticles();
        DrawParticles(hdc);
        DrawFog(hdc);

        Sleep(30); // Control frame rate
    }

    ReleaseDC(hwnd, hdc);
    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
