#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <memory>
#include <fstream>
#include <string>
#include <vector>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Directory.h"
#include "File.h"
#include "Date.h"
#include "Logger.h"
#include "ArchiveSerializer.h"
#include "ArchiveException.h"
#include "SearchEngine.h"

// Функция для установки русской локали
void setRussianLocale() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    system("chcp 1251 > nul");
#else
    setlocale(LC_ALL, "ru_RU.UTF-8");
#endif
}

// Функция для вывода дерева
void printTree(const Directory& dir, int depth) {
    for (int i = 0; i < depth; ++i) {
        std::cout << "  ";
    }
    std::cout << "+- " << dir.getName() << "/ (Доступ: "
        << static_cast<int>(dir.getAccessLevel()) << ")" << std::endl;

    const std::vector<std::unique_ptr<Resource>>& children = dir.getChildren();
    for (size_t i = 0; i < children.size(); ++i) {
        for (int j = 0; j <= depth; ++j) {
            std::cout << "  ";
        }

        if (children[i]->getType() == 'F') {
            File* file = static_cast<File*>(children[i].get());
            std::cout << "+- " << file->getName() << "." << file->getExtension()
                << " (" << file->getFileSize() << " байт)" << std::endl;
        }
        else {
            Directory* subdir = static_cast<Directory*>(children[i].get());
            printTree(*subdir, depth + 1);
        }
    }
}

// Структура для статистики
struct Stats {
    size_t files;
    size_t dirs;
    size_t size;
};

// Функция подсчета статистики
void calculateStats(const Directory& dir, Stats& stats) {
    stats.dirs++;

    const std::vector<std::unique_ptr<Resource>>& children = dir.getChildren();
    for (size_t i = 0; i < children.size(); ++i) {
        if (children[i]->getType() == 'F') {
            stats.files++;
            stats.size += children[i]->getSize();
        }
        else {
            Directory* subdir = static_cast<Directory*>(children[i].get());
            calculateStats(*subdir, stats);
        }
    }
}

void showStatistics(const Directory& root) {
    Stats stats = { 0, 0, 0 };
    calculateStats(root, stats);

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "         СТАТИСТИКА АРХИВА             " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Всего папок: " << stats.dirs << std::endl;
    std::cout << "Всего файлов: " << stats.files << std::endl;
    std::cout << "Общий размер: " << stats.size << " байт" << std::endl;
    if (stats.files > 0) {
        std::cout << "Средний размер: " << (stats.size / stats.files) << " байт" << std::endl;
    }
    std::cout << "========================================" << std::endl;
}

// Функция экспорта в CSV
void exportToCSV(const Directory& root, const std::string& filename) {
    std::ofstream csv(filename.c_str());
    if (!csv.is_open()) {
        std::cout << "Ошибка: не удалось создать файл CSV" << std::endl;
        return;
    }

    csv << "Тип,Имя,Путь,Размер,Дата создания" << std::endl;

    // Используем стек для обхода
    struct StackItem {
        const Directory* dir;
        std::string path;
    };

    std::vector<StackItem> stack;
    StackItem rootItem;
    rootItem.dir = &root;
    rootItem.path = root.getName();
    stack.push_back(rootItem);

    while (stack.size() > 0) {
        StackItem current = stack.back();
        stack.pop_back();

        const std::vector<std::unique_ptr<Resource>>& children = current.dir->getChildren();
        for (size_t i = 0; i < children.size(); ++i) {
            std::string fullPath = current.path + "/" + children[i]->getName();

            if (children[i]->getType() == 'F') {
                File* file = static_cast<File*>(children[i].get());
                csv << "Файл," << file->getName() << "." << file->getExtension()
                    << "," << fullPath << "," << file->getFileSize() << ","
                    << children[i]->getCreationDate().toString() << std::endl;
            }
            else {
                Directory* subdir = static_cast<Directory*>(children[i].get());
                csv << "Папка," << children[i]->getName()
                    << "," << fullPath << ",0,"
                    << children[i]->getCreationDate().toString() << std::endl;

                StackItem newItem;
                newItem.dir = subdir;
                newItem.path = fullPath;
                stack.push_back(newItem);
            }
        }
    }

    csv.close();
    std::cout << "Экспорт в CSV выполнен успешно!" << std::endl;
}

int main() {
    setRussianLocale();

    try {
        std::unique_ptr<Directory> root(new Directory("корень", Date::now(), AccessLevel::ADMIN));
        bool running = true;

        while (running) {
            std::cout << std::endl;
            std::cout << "========================================" << std::endl;
            std::cout << "         ВИРТУАЛЬНЫЙ АРХИВ             " << std::endl;
            std::cout << "========================================" << std::endl;
            std::cout << "1. Создать файл" << std::endl;
            std::cout << "2. Создать папку" << std::endl;
            std::cout << "3. Показать дерево" << std::endl;
            std::cout << "4. Сохранить архив" << std::endl;
            std::cout << "5. Загрузить архив" << std::endl;
            std::cout << "6. Поиск по имени" << std::endl;
            std::cout << "7. Поиск по расширению" << std::endl;
            std::cout << "8. Статистика" << std::endl;
            std::cout << "9. Экспорт в CSV" << std::endl;
            std::cout << "0. Выход" << std::endl;
            std::cout << "----------------------------------------" << std::endl;
            std::cout << "Ваш выбор: ";

            int choice;
            std::cin >> choice;

            switch (choice) {
            case 1: {
                std::string name, ext;
                uint32_t size;
                std::cout << "Имя файла: "; std::cin >> name;
                std::cout << "Расширение: "; std::cin >> ext;
                std::cout << "Размер (байт): "; std::cin >> size;

                try {
                    std::unique_ptr<File> file(new File(name, Date::now(), ext, size));
                    root->addChild(std::move(file));
                    Logger::log("create_file", name + "." + ext, true);
                    std::cout << "[OK] Файл успешно создан!" << std::endl;
                }
                catch (const ArchiveException& e) {
                    Logger::log("create_file", e.what(), false);
                    std::cout << "[ERROR] " << e.what() << std::endl;
                }
                break;
            }
            case 2: {
                std::string name;
                int level;
                std::cout << "Имя папки: "; std::cin >> name;
                std::cout << "Уровень доступа (0=GUEST,1=USER,2=ADMIN): "; std::cin >> level;

                try {
                    std::unique_ptr<Directory> dir(new Directory(name, Date::now(),
                        static_cast<AccessLevel>(level)));
                    root->addChild(std::move(dir));
                    Logger::log("create_directory", name, true);
                    std::cout << "[OK] Папка успешно создана!" << std::endl;
                }
                catch (const ArchiveException& e) {
                    Logger::log("create_directory", e.what(), false);
                    std::cout << "[ERROR] " << e.what() << std::endl;
                }
                break;
            }
            case 3:
                std::cout << std::endl;
                std::cout << "=== СТРУКТУРА АРХИВА ===" << std::endl;
                printTree(*root, 0);
                break;
            case 4:
                try {
                    ArchiveSerializer::save(*root, "data/archive.dat");
                    Logger::log("save_archive", "data/archive.dat", true);
                    std::cout << "[OK] Архив успешно сохранен!" << std::endl;
                }
                catch (const ArchiveException& e) {
                    Logger::log("save_archive", e.what(), false);
                    std::cout << "[ERROR] " << e.what() << std::endl;
                }
                break;
            case 5:
                try {
                    root = ArchiveSerializer::load("data/archive.dat");
                    Logger::log("load_archive", "data/archive.dat", true);
                    std::cout << "[OK] Архив успешно загружен!" << std::endl;
                }
                catch (const ArchiveException& e) {
                    Logger::log("load_archive", e.what(), false);
                    std::cout << "[ERROR] " << e.what() << std::endl;
                }
                break;
            case 6: {
                std::string searchName;
                std::cout << "Введите имя для поиска: ";
                std::cin >> searchName;

                std::vector<Resource*> results = SearchEngine::searchByName(*root, searchName);
                std::cout << "Найдено " << results.size() << " объектов:" << std::endl;
                for (size_t i = 0; i < results.size(); ++i) {
                    if (results[i]->getType() == 'F') {
                        File* file = static_cast<File*>(results[i]);
                        std::cout << "  * Файл: " << file->getName() << "." << file->getExtension() << std::endl;
                    }
                    else {
                        std::cout << "  * Папка: " << results[i]->getName() << "/" << std::endl;
                    }
                }
                break;
            }
            case 7: {
                std::string searchExt;
                std::cout << "Введите расширение для поиска: ";
                std::cin >> searchExt;

                std::vector<Resource*> results = SearchEngine::searchByExtension(*root, searchExt);
                std::cout << "Найдено " << results.size() << " файлов с расширением ." << searchExt << ":" << std::endl;
                for (size_t i = 0; i < results.size(); ++i) {
                    if (results[i]->getType() == 'F') {
                        File* file = static_cast<File*>(results[i]);
                        std::cout << "  * " << file->getName() << "." << file->getExtension()
                            << " (" << file->getFileSize() << " байт)" << std::endl;
                    }
                }
                break;
            }
            case 8:
                showStatistics(*root);
                break;
            case 9:
                try {
                    exportToCSV(*root, "data/export.csv");
                    Logger::log("export_csv", "data/export.csv", true);
                    std::cout << "[OK] Экспорт в CSV выполнен успешно!" << std::endl;
                    std::cout << "Файл: data/export.csv" << std::endl;
                }
                catch (const std::exception& e) {
                    Logger::log("export_csv", e.what(), false);
                    std::cout << "[ERROR] " << e.what() << std::endl;
                }
                break;
            case 0:
                running = false;
                Logger::log("exit", true);
                std::cout << "До свидания! Всего доброго!" << std::endl;
                break;
            default:
                std::cout << "[ERROR] Неверный выбор. Попробуйте снова." << std::endl;
            }
        }
    }
    catch (const ArchiveException& e) {
        std::cerr << "[FATAL] " << e.what() << std::endl;
        Logger::log("fatal_error", e.what(), false);
        return 1;
    }

    return 0;
}