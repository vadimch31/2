#pragma once
#include "Resource.h"
#include <cstdint>

class File : public Resource {
public:
    File(const std::string& name, const Date& created,
        const std::string& extension, uint32_t size);

    std::string getExtension() const;
    uint32_t getFileSize() const;
    size_t getSize() const;
    char getType() const;

    void serialize(std::ostream& os) const;
    void deserialize(std::istream& is);

private:
    std::string extension;
    uint32_t size;
};