#include "ArchiveSerializer.h"
#include "ArchiveException.h"
#include <fstream>
#include "stdafx.h"
// ... остальной код

void ArchiveSerializer::save(const Directory& root, const std::string& filename) {
    std::ofstream ofs(filename.c_str(), std::ios::binary);
    if (!ofs) {
        throw ArchiveException("Cannot open file for writing: " + filename);
    }

    ofs.write(reinterpret_cast<const char*>(&MAGIC), sizeof(MAGIC));
    root.serialize(ofs);

    if (!ofs) {
        throw ArchiveException("Error writing to file");
    }
}

std::unique_ptr<Directory> ArchiveSerializer::load(const std::string& filename) {
    std::ifstream ifs(filename.c_str(), std::ios::binary);
    if (!ifs) {
        throw ArchiveException("Cannot open file for reading: " + filename);
    }

    uint32_t magic;
    ifs.read(reinterpret_cast<char*>(&magic), sizeof(magic));

    if (magic != MAGIC) {
        throw ArchiveException("Invalid file format: wrong magic number");
    }

    std::unique_ptr<Directory> root(new Directory("", Date::now(), AccessLevel::ADMIN));
    root->deserialize(ifs);

    if (!ifs) {
        throw ArchiveException("Error reading from file");
    }

    return root;
}