// Basic input testing using windows.h RegisterHotkey and GetMessage
// This registers Ctrl + F1 as a global hotkey that can be pressed from any app

#include <Windows.h>
#include <iostream>

int main()
{
    // Register CTRL + F1
    if (!RegisterHotKey(
        nullptr,
        1,
        MOD_CONTROL,
        VK_F1))
    {
        std::cout << "Failed to register hotkey\n";
        return 1;
    }

    MSG msg = {};

    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (msg.message == WM_HOTKEY)
        {
            switch (msg.wParam)
            {
                case 1:
                    std::cout << "Hotkey pressed!\n";
                    break;
            }
        }
    }

    UnregisterHotKey(nullptr, 1);

    return 0;
}