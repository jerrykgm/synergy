/*
 * Deskflow / Synergy -- mouse and keyboard sharing utility
 */

#pragma once

#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

enum NetworkMode {
    NETWORK_MODE_NATIVE = 0,
    NETWORK_MODE_PEER_TO_PEER = 1
};

struct LanMouseConfigFFI {
    uint16_t port;
    bool bidirectional;
};

const char* lanmouse_ffi_version();
int32_t lanmouse_ffi_init(const LanMouseConfigFFI* config);
bool lanmouse_ffi_is_running();
int32_t lanmouse_ffi_stop();

#ifdef __cplusplus
}
#endif
