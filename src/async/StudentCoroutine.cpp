#include "StudentCoroutine.h"
#include <iostream>

PaginatedGenerator<std::vector<std::shared_ptr<Student>>> getStudentsPaginated(
    const std::vector<std::shared_ptr<Student>>& students, 
    int pageSize) {
    
    auto sorted = students;
    std::sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b) {
            return a->getAverageGrade() < b->getAverageGrade();
        });
    
    for (size_t i = 0; i < sorted.size(); i += pageSize) {
        std::vector<std::shared_ptr<Student>> page;
        for (size_t j = i; j < i + pageSize && j < sorted.size(); ++j) {
            page.push_back(sorted[j]);
        }
        co_yield page;
    }
}
