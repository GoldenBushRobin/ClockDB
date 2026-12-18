#include "io_utils.h"
#include <fcntl.h>

#ifndef _WIN32
#include <unistd.h>
#include <sys/mman.h>
#else
#include <winbase.h>
#include <io.h>
#include <share.h>
#include <sys\stat.h>
#define O_RDONLY _O_RDONLY
#define O_WRONLY _O_WRONLY
#define O_CREAT _O_CREAT
#define O_TRUNC _O_TRUNC
#define O_APPEND _O_APPEND
#endif
#include <cstring>

#ifndef _WIN32
int creat(const char * path) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    close(fd);
#else
int creat(const wchar_t * path) {
    int fd;
    int err = _wsopen_s(&fd, path, O_WRONLY | O_CREAT | O_TRUNC, _SH_DENYRW, _S_IREAD | _S_IWRITE);
    if(err != 0) fd = -err;
#endif
    return fd;
}

#ifndef _WIN32
int read(const char * path, void * buf, size_t size) {
    int fd = open(path, O_RDONLY, 0644);
#else
int read(const wchar_t * path, void * buf, size_t size) {
    int fd;
    int err = _wsopen_s(&fd, path, O_RDONLY, _SH_DENYRW, NULL);
#endif
    int ret = read(fd, buf, size);
    close(fd);
    return ret;
}

#ifndef _WIN32
int write(const char * path, void * buf, size_t size) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
#else
int write(const wchar_t * path, void * buf, size_t size) {
    int fd;
    int err = _wsopen_s(&fd, path, O_WRONLY | O_CREAT | O_TRUNC, _SH_DENYRW, _S_IREAD | _S_IWRITE);
#endif
    int ret = write(fd, buf, size);      
    close(fd);
    return ret;
}

#ifndef _WIN32
int append(const char * path, void * buf, size_t size) {
    int fd = open(path, O_WRONLY | O_APPEND, 0644);
#else
int append(const wchar_t * path, void * buf, size_t size) {
    int fd;
    int err = _wsopen_s(&fd, path, O_WRONLY | O_APPEND, _SH_DENYRW, NULL);
#endif
    int ret = write(fd, buf, size);
    close(fd);
    return ret;
}
#ifndef _WIN32
int make_map(const char * path, void * &mapping, size_t size) {
    int fd = open(path, O_RDONLY);
    if(fd < 0) return -1;
    mapping = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    return fd;
}
#else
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
#endif

#ifndef _WIN32
void close_map(int fd, void * &mapping, size_t size) {
    if(fd < 0) return;
    munmap(mapping, size);
    mapping = NULL;
    close(fd);
}
#else
void close_map(HANDLE mapHandle, void * &mapping) {
    if(mapping != nullptr) {
        UnmapViewOfFile(mapping);
        mapping = nullptr;
    }

    if(mapHandle != nullptr) {
        CloseHandle(mapHandle);
    }
}
#endif
void read_map(const char * path, void * data, size_t size) {
    void * mapping = nullptr;
#ifndef _WIN32
    int fd = make_map(path, mapping, size);
    if(fd < 0) return;
    memcpy(data, mapping, size);
    close_map(fd, mapping, size);
#else
    HANDLE mapHandle = make_map(path, mapping, size);
    if(mapHandle == nullptr) return;
    memcpy(data, mapping, size);
    close_map(mapHandle, mapping);
#endif
}
