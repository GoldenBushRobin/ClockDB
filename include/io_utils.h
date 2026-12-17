#pragma once
#include <cstddef>
#include <IntSafe.h>

#ifndef _WIN32
int creat(const char * path);
int read(const char * path, void * buf, size_t size);
int write(const char * path, void * buf, size_t size);
int append(const char * path, void * buf, size_t size);

int make_map(const char * path, void * &mapping, size_t size);
void close_map(int fd, void * &mapping, size_t size);
void read_map(const char * path, void * data, size_t size);
#else
int creat(const wchar_t * path);
int read(const wchar_t * path, void * buf, size_t size);
int write(const wchar_t * path, void * buf, size_t size);
int append(const wchar_t * path, void * buf, size_t size);

HANDLE make_map(const wchar_t * path, void * &mapping, size_t size);
void close_map(HANDLE mapHandle, void * &mapping);
void read_map(const wchar_t * path, void * data, size_t size);
#endif
