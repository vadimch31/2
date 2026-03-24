#pragma once
#include <exception>
#include <string>

class ArchiveException : public std::exception {
public:
    ArchiveException(const std::string& msg);
    virtual const char* what() const throw();

private:
    std::string message;
};