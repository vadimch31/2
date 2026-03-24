#include "Directory.h"
#include "ArchiveException.h"
#include "File.h"
#include "stdafx.h"
// ... остальной код

Directory::Directory(const std::string& name, const Date& created, AccessLevel access)
    : Resource(name, created), accessLevel(access) {
}

void Directory::addChild(std::unique_ptr<Resource> child) {
    if (findChild(child->getName()) != NULL) {
        throw ArchiveException("Resource already exists: " + child->getName());
    }
    children.push_back(std::move(child));
}

void Directory::removeChild(const std::string& name) {
    for (size_t i = 0; i < children.size(); ++i) {
        if (children[i]->getName() == name) {
            children.erase(children.begin() + i);
            return;
        }
    }
    throw ArchiveException("Resource not found: " + name);
}

Resource* Directory::findChild(const std::string& name) {
    for (size_t i = 0; i < children.size(); ++i) {
        if (children[i]->getName() == name) {
            return children[i].get();
        }
    }
    return NULL;
}

const std::vector<std::unique_ptr<Resource>>& Directory::getChildren() const {
    return children;
}

size_t Directory::getSize() const {
    size_t total = 0;
    for (size_t i = 0; i < children.size(); ++i) {
        total += children[i]->getSize();
    }
    return total;
}

char Directory::getType() const {
    return 'D';
}

AccessLevel Directory::getAccessLevel() const {
    return accessLevel;
}

void Directory::setAccessLevel(AccessLevel level) {
    accessLevel = level;
}

void Directory::serialize(std::ostream& os) const {
    uint32_t nameLen = static_cast<uint32_t>(name.length());
    os.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
    os.write(name.c_str(), nameLen);

    os.write(reinterpret_cast<const char*>(&creationDate), sizeof(creationDate));

    uint32_t accessLevelInt = static_cast<uint32_t>(accessLevel);
    os.write(reinterpret_cast<const char*>(&accessLevelInt), sizeof(accessLevelInt));

    uint32_t childrenCount = static_cast<uint32_t>(children.size());
    os.write(reinterpret_cast<const char*>(&childrenCount), sizeof(childrenCount));

    for (size_t i = 0; i < children.size(); ++i) {
        char type = children[i]->getType();
        os.write(&type, sizeof(type));
        children[i]->serialize(os);
    }
}

void Directory::deserialize(std::istream& is) {
    uint32_t nameLen;
    is.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
    char* nameBuf = new char[nameLen + 1];
    is.read(nameBuf, nameLen);
    nameBuf[nameLen] = '\0';
    name = nameBuf;
    delete[] nameBuf;

    is.read(reinterpret_cast<char*>(&creationDate), sizeof(creationDate));

    uint32_t accessLevelInt;
    is.read(reinterpret_cast<char*>(&accessLevelInt), sizeof(accessLevelInt));
    accessLevel = static_cast<AccessLevel>(accessLevelInt);

    uint32_t childrenCount;
    is.read(reinterpret_cast<char*>(&childrenCount), sizeof(childrenCount));

    children.clear();
    for (uint32_t i = 0; i < childrenCount; ++i) {
        char type;
        is.read(&type, sizeof(type));

        std::unique_ptr<Resource> child;
        if (type == 'F') {
            child.reset(new File("", Date::now(), "", 0));
        }
        else if (type == 'D') {
            child.reset(new Directory("", Date::now(), AccessLevel::GUEST));
        }
        else {
            throw ArchiveException("Unknown resource type");
        }

        child->deserialize(is);
        children.push_back(std::move(child));
    }
}