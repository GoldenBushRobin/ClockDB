#include "constants.h"
#include <sysinfoapi.h>

DWORD getPageSize() {
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwPageSize;
}
