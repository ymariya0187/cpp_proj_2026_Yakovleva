#include "Group.h"
#include "Student.h"
#include <algorithm>

Group::Group(int id, std::string name) : m_id(id), m_name(std::move(name)) {}

void Group::addStudent(std::shared_ptr<Student> student) {
    m_students.push_back(std::move(student));
}

void Group::removeStudent(int studentId) {
    auto it = std::remove_if(m_students.begin(), m_students.end(),
        [studentId](const auto& s) { return s->getId() == studentId; });
    m_students.erase(it, m_students.end());
}

const std::vector<std::shared_ptr<Student>>& Group::getStudents() const {
    return m_students;
}
