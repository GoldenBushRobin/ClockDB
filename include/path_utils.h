#pragma once
#include "constants.h"
#include <filesystem>
#include <cstdbool>
#include <IntSafe.h>

extern std::filesystem::path binDir, countFile, indexFile;
extern std::filesystem::path clockFiles[SEG_COUNT];
extern std::filesystem::path seedFiles[SEG_COUNT];

inline static const char * pathtocstr(std::filesystem::path &path) {
    char* temp = new char[2000];
    wcstombs(temp, path.c_str(), 2000);
    return temp;
}

void initialize_paths(uint32_t skipped);
void setup_filestructure();
void remove_clocks();

typedef struct seeddata {
    HANDLE idxhandle;
    uint32_t* indices;
    HANDLE seedhandles[SEG_COUNT];
    uint32_t* seedfiles[SEG_COUNT];
    bool valid = true;
    void loadfiles(size_t skipped);
    void close();
} seeddata;

