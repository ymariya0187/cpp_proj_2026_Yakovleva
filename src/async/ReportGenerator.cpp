#include "ReportGenerator.h"
#include "../core/LabWork.h"
#include <sstream>
#include <iomanip>

Generator<std::string> generateReportLines(const std::vector<std::shared_ptr<Student>>& students) {
    co_yield "========================================\n";
    co_yield "     ОТЧЁТ ПО ЛАБОРАТОРНЫМ РАБОТАМ\n";
    co_yield "========================================\n\n";
    
    for (const auto& student : students) {
        if (!student) continue;
        
        std::ostringstream oss;
        oss << "----------------------------------------\n";
        oss << "Студент: " << student->getName() << " (ID: " << student->getId() << ")\n";
        oss << "----------------------------------------\n";
        
        auto labs = student->getLabs();
        if (labs.empty()) {
            oss << "  (нет привязанных работ)\n";
        } else {
            for (const auto& lab : labs) {
                if (!lab) continue;
                std::string status = lab->isPassed() ? "СДАНО" : "НЕ СДАНО";
                oss << "  " << status << " | " << lab->getTitle() 
                    << " | " << lab->getScore() << "/" << lab->getMaxScore() << "\n";
            }
            oss << "\n  Средний балл: " << std::fixed << std::setprecision(2) 
                << student->getAverageGrade() << "\n";
        }
        oss << "\n";
        co_yield oss.str();
    }
    
    co_yield "========================================\n";
}

std::future<bool> saveReportToFileAsync(const std::vector<std::shared_ptr<Student>>& students, const std::string& filename) {
    return std::async(std::launch::async, [students, filename]() {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        
        auto gen = generateReportLines(students);
        while (gen.next()) {
            file << gen.current();
        }
        file.close();
        return true;
    });
}
