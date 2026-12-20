#pragma once

#include <cstdint>

#include "addresses.h"

#include <windows.h>

struct saved_settings {
    bool disable_gui = false;
};

inline void disable_gui() {
    
    uint8_t DisableGuiNewFunction[40] = {
        0x80, 0x3D, 0xF0, 0x66, 0x8D, 0x00, 0x04,
        0x74, 0x1A,
        0x80, 0x3D, 0xF0, 0x66, 0x8D, 0x00, 0x05,
        0x74, 0x11,
        0x80, 0x3D, 0xF0, 0x66, 0x8D, 0x00, 0x0A,
        0x74, 0x08,
        0xD9, 0x44, 0x24, 0x28,
        0xD8, 0x4C, 0x24, 0x20,
        0xE9, 0x1F, 0xA4, 0xDA, 0xFF
    };
    memcpy(reinterpret_cast<void*>(shmemeditor::EmptyAreaDisableGui), DisableGuiNewFunction, 40);

    uint8_t JumpToNewFunction[8] = {
        0xE9, 0xBC, 0x5B, 0x25, 0x00,
        0x90,
        0x90,
        0x90
    };
    DWORD old_protect;
    if (!VirtualProtect(reinterpret_cast<LPVOID>(0x006AA46F), 8, PAGE_EXECUTE_READWRITE, &old_protect)) {
        // Error
        return;
    }
    memcpy(reinterpret_cast<void*>(0x006AA46F), JumpToNewFunction, 8);
    VirtualProtect(reinterpret_cast<LPVOID>(0x006AA46F), 8, old_protect, &old_protect);

}