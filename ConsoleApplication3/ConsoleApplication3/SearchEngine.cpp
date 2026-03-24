#include "SearchEngine.h"
#include <vector>

// Глобальные переменные для поиска
static std::string g_searchName;
static std::string g_searchExt;
static Date g_searchFrom;
static Date g_searchTo;

// Предикаты поиска
static bool namePredicate(Resource* res) {
    return res->getName() == g_searchName;
}

static bool extensionPredicate(Resource* res) {
    if (res->getType() == 'F') {
        File* file = static_cast<File*>(res);
        return file->getExtension() == g_searchExt;
    }
    return false;
}

static bool datePredicate(Resource* res) {
    Date created = res->getCreationDate();
    return (g_searchFrom <= created && created <= g_searchTo);
}

// Рекурсивная функция поиска
static void searchRecursive(Directory& dir,
    bool (*predicate)(Resource*),
    std::vector<Resource*>& results) {
    const std::vector<std::unique_ptr<Resource>>& children = dir.getChildren();
    for (size_t i = 0; i < children.size(); ++i) {
        if (predicate(children[i].get())) {
            results.push_back(children[i].get());
        }

        if (children[i]->getType() == 'D') {
            Directory* subdir = static_cast<Directory*>(children[i].get());
            searchRecursive(*subdir, predicate, results);
        }
    }
}

std::vector<Resource*> SearchEngine::searchByName(Directory& root, const std::string& name) {
    std::vector<Resource*> results;
    g_searchName = name;
    searchRecursive(root, namePredicate, results);
    return results;
}

std::vector<Resource*> SearchEngine::searchByExtension(Directory& root, const std::string& ext) {
    std::vector<Resource*> results;
    g_searchExt = ext;
    searchRecursive(root, extensionPredicate, results);
    return results;
}

std::vector<Resource*> SearchEngine::searchByDateRange(Directory& root, const Date& from, const Date& to) {
    std::vector<Resource*> results;
    g_searchFrom = from;
    g_searchTo = to;
    searchRecursive(root, datePredicate, results);
    return results;
}