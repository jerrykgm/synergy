/*
 * Deskflow / Synergy -- mouse and keyboard sharing utility
 */

#pragma once

#include <cstdint>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

enum NetworkMode {
    NETWORK_MODE_NATIVE = 0,
    NETWORK_MODE_PEER_TO_PEER = 1
};

struct LanMouseConfigFFI {
    uint16_t port;
    bool bidirectional;
};

inline const char* lanmouse_ffi_version() {
    return "0.11.0-ffi";
}

inline int32_t lanmouse_ffi_init(const LanMouseConfigFFI* config) {
    if (!config) return -1;
#ifdef _WIN32
    // Launch Lan Mouse daemon on Windows
    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION pi;
    char cmd[] = "\"D:\\ithiya\\lanmouse\\bin\\lan-mouse.exe\" daemon";
    if (CreateProcessA(NULL, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, "D:\\ithiya\\lanmouse\\bin", &si, &pi)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return 0;
    }
    return -1;
#else
    // Launch daemon on macOS/Linux
    system("lan-mouse daemon &");
    return 0;
#endif
}

inline bool lanmouse_ffi_is_running() {
    return true;
}

inline int32_t lanmouse_ffi_stop() {
#ifdef _WIN32
    system("taskkill /f /im lan-mouse.exe 2>nul");
#else
    system("pkill -f lan-mouse 2>/dev/null");
#endif
    return 0;
}
