#include "Database.h"
#include <sstream>

void Database::saveToFile(const std::string& filename, const std::vector<std::shared_ptr<Student>>& students) {
    std::ofstream file(filename);
    for (const auto& s : students) {
        file << s->getId() << "|" << s->getName() << "|" << s->getAverageGrade() << "\n";
    }
}

std::vector<std::shared_ptr<Student>> Database::loadFromFile(const std::string& filename) {
    std::vector<std::shared_ptr<Student>> students;
    std::ifstream file(filename);
    if (!file.is_open()) return students;
    
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idStr, name, avgStr;
        std::getline(ss, idStr, '|');
        std::getline(ss, name, '|');
        std::getline(ss, avgStr, '|');
        
        int id = std::stoi(idStr);
        auto student = std::make_shared<Student>(id, name);
        students.push_back(student);
    }
    return students;
}
