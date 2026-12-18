#include "constants.h"

#ifdef _WIN32
#include <sysinfoapi.h>

DWORD getPageSize() {
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwPageSize;
}
#endif