#include "MouseHook.h"

HHOOK MouseHook::mouseHook = nullptr;
MouseHook* MouseHook::instance = nullptr;

MouseHook::MouseHook(QObject *parent) : QObject(parent) {
    instance = this;
}
void MouseHook::leftclick(int x,int y){
    // 1. Lấy độ phân giải màn hình để chuyển đổi tọa độ sang hệ tọa độ của Windows (0 - 65535)
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    // Chuyển đổi tọa độ pixel sang tọa độ tuyệt đối của mảng Input
    LONG fx = x * (65535.0f / (screenWidth - 1));
    LONG fy = y * (65535.0f / (screenHeight - 1));

    // 2. Tạo mảng chứa các hành động của chuột
    INPUT inputs[3] = {};

    // Hành động 1: Di chuyển chuột đến vị trí (x, y)
    inputs[0].type = INPUT_MOUSE;
    inputs[0].mi.dx = fx;
    inputs[0].mi.dy = fy;
    inputs[0].mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;

    // Hành động 2: Nhấn chuột trái xuống
    inputs[1].type = INPUT_MOUSE;
    inputs[1].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

    // Hành động 3: Thả chuột trái ra
    inputs[2].type = INPUT_MOUSE;
    inputs[2].mi.dwFlags = MOUSEEVENTF_LEFTUP;

    // 3. Gửi lệnh đến hệ điều hành
    SendInput(3, inputs, sizeof(INPUT));
}

MouseHook::~MouseHook() {
    stop();
    instance = nullptr;
}

void MouseHook::start() {
    mouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, nullptr, 0);
}

void MouseHook::stop() {
    if (mouseHook)
        UnhookWindowsHookEx(mouseHook);
    mouseHook = nullptr;
}

LRESULT CALLBACK MouseHook::MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0 && wParam == WM_MBUTTONDOWN && instance) {
        emit instance->middleClicked();
    }
    return CallNextHookEx(mouseHook, nCode, wParam, lParam);
}