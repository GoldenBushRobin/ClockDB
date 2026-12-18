#pragma once
#include "constants.h"
#include <filesystem>
#include <cstdbool>

extern std::filesystem::path binDir, countFile, indexFile;
extern std::filesystem::path clockFiles[SEG_COUNT];
extern std::filesystem::path seedFiles[SEG_COUNT];

#ifdef _WIN32
#include <IntSafe.h>
inline static const char * pathtocstr(std::filesystem::path &path) {
    char* temp = new char[256];
    wcstombs(temp, path.c_str(), 256);
    return temp;
}
#else
#define pathtocstr(path) path.c_str()
#endif

void initialize_paths(uint32_t skipped);
void setup_filestructure();
void remove_clocks();

typedef struct seeddata {
#ifndef _WIN32
    int idxfd;
    uint32_t* indices;
    uint32_t* seedfds[SEG_COUNT];
#else
    HANDLE idxhandle;
    uint32_t* indices;
    HANDLE seedhandles[SEG_COUNT];
#endif
    uint32_t* seedfiles[SEG_COUNT];
    bool valid = true;
    void loadfiles(size_t skipped);
    void close();
} seeddata;

