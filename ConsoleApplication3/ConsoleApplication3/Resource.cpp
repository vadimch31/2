#include "Resource.h"
#include "ArchiveException.h"
#include "stdafx.h"
// ... остальной код

Resource::Resource(const std::string& name, const Date& created)
    : creationDate(created) {
    setName(name);
}

std::string Resource::getName() const {
    return name;
}

Date Resource::getCreationDate() const {
    return creationDate;
}

bool Resource::isValidName(const std::string& name) {
    const char* forbidden = "\\/:*?\"<>|";
    for (const char* p = forbidden; *p; ++p) {
        if (name.find(*p) != std::string::npos) {
            return false;
        }
    }
    return true;
}

void Resource::setName(const std::string& newName) {
    if (!isValidName(newName)) {
        throw ArchiveException("Invalid characters in name: " + newName);
    }
    name = newName;
}