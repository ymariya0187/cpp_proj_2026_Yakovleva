#pragma once
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include "../core/Student.h"
#include "../core/LabWork.h"

class Database {
public:
    static void saveToFile(const std::string& filename, const std::vector<std::shared_ptr<Student>>& students);
    static std::vector<std::shared_ptr<Student>> loadFromFile(const std::string& filename);
};

