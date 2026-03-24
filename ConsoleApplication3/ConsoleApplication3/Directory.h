#pragma once
#include "Resource.h"
#include "AccessLevel.h"
#include <vector>
#include <memory>

class Directory : public Resource {
public:
    Directory(const std::string& name, const Date& created, AccessLevel access);

    void addChild(std::unique_ptr<Resource> child);
    void removeChild(const std::string& name);
    Resource* findChild(const std::string& name);
    const std::vector<std::unique_ptr<Resource>>& getChildren() const;

    size_t getSize() const;
    char getType() const;
    AccessLevel getAccessLevel() const;
    void setAccessLevel(AccessLevel level);

    void serialize(std::ostream& os) const;
    void deserialize(std::istream& is);

private:
    AccessLevel accessLevel;
    std::vector<std::unique_ptr<Resource>> children;
};