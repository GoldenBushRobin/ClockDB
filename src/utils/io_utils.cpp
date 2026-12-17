#include "io_utils.h"
#include <fcntl.h>

#ifndef _WIN32
#include <unistd.h>
#else
#include <io.h>
#include <share.h>
#define O_RDONLY _O_RDONLY
#define O_WRONLY _O_WRONLY
#define O_CREAT _O_CREAT
#define O_TRUNC _O_TRUNC
#define O_APPEND _O_APPEND
#endif
#include <winbase.h>
#include <cstring>

#ifndef _WIN32
int creat(const char * path) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    close(fd);
#else
int creat(const wchar_t * path) {
    int fd;
    _wsopen_s(&fd, path, O_WRONLY | O_CREAT | O_TRUNC, _SH_DENYRW, 0644);
#endif
    return fd;
}

int read(const char * path, void * buf, size_t size) {
#ifndef _WIN32
    int fd = open(path, O_RDONLY, 0644);
#else
    int fd;
    int err = _sopen_s(&fd, path, O_RDONLY, _SH_DENYRW, 0644);
#endif
    int ret = read(fd, buf, size);
    close(fd);
    return ret;
}

int write(const char * path, void * buf, size_t size) {
#ifndef _WIN32
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
#else
    int fd;
    int err = _sopen_s(&fd, path, O_WRONLY | O_CREAT | O_TRUNC, _SH_DENYRW, 0644);
#endif
    int ret = write(fd, buf, size);      
    close(fd);
    return ret;
}

int append(const char * path, void * buf, size_t size) {
#ifndef _WIN32
    int fd = open(path, O_WRONLY | O_APPEND, 0644);
#else
    int fd;
    int err = _sopen_s(&fd, path, O_WRONLY | O_APPEND, _SH_DENYRW, 0644);
#endif
    int ret = write(fd, buf, size);
    close(fd);
    return ret;
}

HANDLE make_map(const char * path, void * &mapping, size_t size) {
    mapping = nullptr;
    HANDLE file = CreateFileA(
        path,
        GENERIC_READ,
        FILE_SHARE_READ,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr
    );
    
    if (file == INVALID_HANDLE_VALUE) {
        return nullptr;
    }
    
    HANDLE mapHandle = CreateFileMappingA(
        file,
        nullptr,
        PAGE_READONLY,
        0, 0,
        nullptr
    );
    
    CloseHandle(file);

    if(mapHandle == nullptr)
        return nullptr;

    mapping = MapViewOfFile(
        mapHandle,
        FILE_MAP_READ,
        0, 0,
        size
    );
    
    if (mapping == nullptr) {
        CloseHandle(mapHandle);
        return nullptr;
    }

    return mapHandle;
}

void close_map(HANDLE mapHandle, void * &mapping) {
    if(mapping != nullptr) {
        UnmapViewOfFile(mapping);
        mapping = nullptr;
    }

    if(mapHandle != nullptr) {
        CloseHandle(mapHandle);
    }
}

void read_map(const char * path, void * data, size_t size) {
    void * mapping = nullptr;
    HANDLE mapHandle = make_map(path, mapping, size);
    if(mapHandle == nullptr) return;
    memcpy(data, mapping, size);
    close_map(mapHandle, mapping);
}
