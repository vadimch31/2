#pragma once
#include "Resource.h"
#include "File.h"
#include "Directory.h"
#include <memory>

struct SortByName {
    bool operator()(const std::unique_ptr<Resource>& a,
        const std::unique_ptr<Resource>& b) {
        return a->getName() < b->getName();
    }
};

struct SortBySize {
    bool operator()(const std::unique_ptr<Resource>& a,
        const std::unique_ptr<Resource>& b) {
        return a->getSize() < b->getSize();
    }
};

struct SortByDate {
    bool operator()(const std::unique_ptr<Resource>& a,
        const std::unique_ptr<Resource>& b) {
        return a->getCreationDate() < b->getCreationDate();
    }
};