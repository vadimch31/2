#include "ArchiveException.h"

ArchiveException::ArchiveException(const std::string& msg) : message(msg) {}

const char* ArchiveException::what() const throw() {
    return message.c_str();
}