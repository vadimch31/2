#pragma once
#include <string>
#include "Date.h"

class Resource {
public:
    Resource(const std::string& name, const Date& created);
    virtual ~Resource() {}

    std::string getName() const;
    Date getCreationDate() const;
    void setName(const std::string& newName);

    static bool isValidName(const std::string& name);

    virtual size_t getSize() const = 0;
    virtual void serialize(std::ostream& os) const = 0;
    virtual void deserialize(std::istream& is) = 0;
    virtual char getType() const = 0;

protected:
    std::string name;
    Date creationDate;
};