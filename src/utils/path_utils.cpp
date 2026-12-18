#include "path_utils.h"
#include "log_utils.h"
#include "io_utils.h"
#include "constants.h"
#ifdef _WIN32
#include <errno.h>
#endif

#include <filesystem>
namespace fs = std::filesystem;

fs::path binDir;
fs::path countFile;
fs::path indexFile;

fs::path clockFiles[SEG_COUNT];
fs::path seedFiles[SEG_COUNT];

void initialize_paths(uint32_t skipped) {
    binDir = fs::path("bin") / std::to_string(skipped);
    countFile = binDir / "counts.bin";
    indexFile = binDir / "indices.bin";
    for(uint32_t seg = 0; seg < SEG_COUNT; ++seg) {
        auto segStr = std::to_string(seg);
        clockFiles[seg] = binDir / ("clocks" + segStr + ".bin");
        seedFiles[seg] = binDir / ("seeds" + segStr + ".bin");
    }
}

void setup_filestructure() {
    try {
        if(fs::create_directories(binDir)) {
            LOG(INFO, "Created directory: %s", pathtocstr(binDir));
        } else {
            LOG(INFO, "Directory already exists: %s", pathtocstr(binDir));
        }
    } catch (const fs::filesystem_error &e) {
        LOG(INFO, "Error creating directory: %s", e.what());
    }
    
    for(size_t seg = 0; seg < SEG_COUNT; ++seg) {
        int fd = creat(clockFiles[seg].c_str());
        if(fd < 0) {
            LOG(INFO, "Error creating clock file: %s", pathtocstr(clockFiles[seg]));
            #ifdef _WIN32
            LOG(INFO, "Error code is: %d", -fd);
            #endif
        };
        close(fd);
        fd = creat(seedFiles[seg].c_str());
        if(fd < 0){
            LOG(INFO, "Error creating seed file: %s", pathtocstr(seedFiles[seg]));
            #ifdef _WIN32
            LOG(INFO, "Error code is: %d", -fd);
            #endif
        }
        close(fd);
    }
}


void seeddata::loadfiles(size_t skipped) {
    initialize_paths(skipped);
    void* tmp;
#ifndef _WIN32
    idxfd = make_map(pathtocstr(indexFile), tmp, (MAX_CLOCK + 1) * SIZE32);
    indices = static_cast<uint32_t*>(tmp);
    if(idxfd == -1) valid = false;
#else
    idxhandle = make_map(pathtocstr(indexFile), tmp, (MAX_CLOCK + 1) * SIZE32);
    indices = static_cast<uint32_t*>(tmp);
    if(idxhandle == nullptr) valid = false;

#endif

    for(size_t seg = 0; seg < SEG_COUNT; ++seg) {
#ifndef _WIN32
        seedfds[seg] = make_map(pathtocstr(seedFiles[seg]), tmp, (1 << 30));
        seedfiles[seg] = static_cast<uint32_t*>(tmp);
        if(seedfds[seg] == -1) valid = false;
#else
        seedhandles[seg] = make_map(pathtocstr(seedFiles[seg]), tmp, (1 << 30));
        seedfiles[seg] = static_cast<uint32_t*>(tmp);
        if(seedhandles[seg] == nullptr) valid = false;
#endif
    }
}

void seeddata::close() {
    void* tmp = static_cast<void*>(indices);

#ifndef _WIN32
    close_map(idxfd, tmp, (MAX_CLOCK + 1) * SIZE32);
    
    for(size_t seg = 0; seg < SEG_COUNT; ++seg) {
        tmp = static_cast<void*>(seedfiles[seg]);
        close_map(seedfds[seg], tmp, (1 << 30));
    }
#else
    close_map(idxhandle, tmp);
    
    for(size_t seg = 0; seg < SEG_COUNT; ++seg) {
        tmp = static_cast<void*>(seedfiles[seg]);
        close_map(seedhandles[seg], tmp);
    }
#endif
}