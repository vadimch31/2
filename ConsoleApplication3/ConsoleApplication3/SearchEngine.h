#pragma once
#include "Directory.h"
#include "File.h"
#include <vector>
#include <string>

class SearchEngine {
public:
    static std::vector<Resource*> searchByName(Directory& root, const std::string& name);
    static std::vector<Resource*> searchByExtension(Directory& root, const std::string& ext);
    static std::vector<Resource*> searchByDateRange(Directory& root, const Date& from, const Date& to);
};