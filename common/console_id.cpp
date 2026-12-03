#include "console_id.hpp"

#include <stdio.h>
#include <string.h>

bool readConsoleId(char out[33]) {
    out[0] = '\0';
    u64 deviceId = 0;
    if (R_FAILED(splGetConfig(SplConfigItem_DeviceId, &deviceId)) || deviceId == 0) return false;

    char seed[64];
    int length = snprintf(seed, sizeof(seed), "gowithme.club/switch-console/v1:%016lx", (unsigned long)deviceId);
    u8 digest[SHA256_HASH_SIZE];
    sha256CalculateHash(digest, seed, (size_t)length);
    for (int i = 0; i < 16; i++) snprintf(out + i * 2, 3, "%02x", digest[i]);
    return true;
}
