#include "io_utils.h"
#include <fcntl.h>
#include <unistd.h>
#include <winbase.h>
#include <cstring>

void creat(const char * path) {
    creat(path, 0644);
}

void read(const char * path, void * buf, size_t size) {
    int fd = open(path, O_RDONLY);
    read(fd, buf, size);
    close(fd);
}

void write(const char * path, void * buf, size_t size) {
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, buf, size);      
    close(fd);
}

void append(const char * path, void * buf, size_t size) {
    int fd = open(path, O_WRONLY | O_APPEND);
    write(fd, buf, size);
    close(fd);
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
