// Basic input testing using windows.h RegisterHotkey and GetMessage
// This registers Ctrl + F1 as a global hotkey that can be pressed from any app

#include <Windows.h>
#include <iostream>

#include "Audio.hpp"

int main()
{
    auto& audio_ctx = AudioContext::Get();

    for (auto& i : audio_ctx.GetPlaybackInfos()) {
        std::cout << i.name << '\n';
    }
    for (auto& i : audio_ctx.GetCaptureInfos()) {
        std::cout << i.name << '\n';
    }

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
