#include "File.h"
#include "ArchiveException.h"
#include "stdafx.h"
// ... остальной код

File::File(const std::string& name, const Date& created,
    const std::string& extension, uint32_t size)
    : Resource(name, created), extension(extension), size(size) {

    if (extension.empty() || extension.length() > 5) {
        throw ArchiveException("Invalid file extension length");
    }

    for (size_t i = 0; i < extension.length(); ++i) {
        char c = extension[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))) {
            throw ArchiveException("Invalid file extension characters");
        }
    }
}

std::string File::getExtension() const {
    return extension;
}

uint32_t File::getFileSize() const {
    return size;
}

size_t File::getSize() const {
    return size;
}

char File::getType() const {
    return 'F';
}

void File::serialize(std::ostream& os) const {
    uint32_t nameLen = static_cast<uint32_t>(name.length());
    os.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
    os.write(name.c_str(), nameLen);

    os.write(reinterpret_cast<const char*>(&creationDate), sizeof(creationDate));

    uint32_t extLen = static_cast<uint32_t>(extension.length());
    os.write(reinterpret_cast<const char*>(&extLen), sizeof(extLen));
    os.write(extension.c_str(), extLen);

    os.write(reinterpret_cast<const char*>(&size), sizeof(size));
}

void File::deserialize(std::istream& is) {
    uint32_t nameLen;
    is.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
    char* nameBuf = new char[nameLen + 1];
    is.read(nameBuf, nameLen);
    nameBuf[nameLen] = '\0';
    name = nameBuf;
    delete[] nameBuf;

    is.read(reinterpret_cast<char*>(&creationDate), sizeof(creationDate));

    uint32_t extLen;
    is.read(reinterpret_cast<char*>(&extLen), sizeof(extLen));
    char* extBuf = new char[extLen + 1];
    is.read(extBuf, extLen);
    extBuf[extLen] = '\0';
    extension = extBuf;
    delete[] extBuf;

    is.read(reinterpret_cast<char*>(&size), sizeof(size));
}