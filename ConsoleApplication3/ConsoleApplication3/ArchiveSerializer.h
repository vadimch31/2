#pragma once
#include <memory>
#include <string>
#include "Directory.h"

class ArchiveSerializer {
public:
    static const uint32_t MAGIC = 0x41524348;

    static void save(const Directory& root, const std::string& filename);
    static std::unique_ptr<Directory> load(const std::string& filename);
};