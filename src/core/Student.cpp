#include "Student.h"
#include "LabWork.h"

Student::Student(int id, std::string name) : m_id(id), m_name(std::move(name)) {}
Student::~Student() = default;

Student::Student(const Student& other) : m_id(other.m_id), m_name(other.m_name) {
    for (const auto& lab : other.m_labs) {
        auto newLab = std::make_shared<LabWork>(lab->getId(), lab->getTitle(), lab->getMaxScore(), lab->getDeadline());
        newLab->setScore(lab->getScore());
        newLab->setPassed(lab->isPassed());
        m_labs.push_back(newLab);
    }
}

Student& Student::operator=(const Student& other) {
    if (this != &other) {
        m_id = other.m_id;
        m_name = other.m_name;
        m_labs.clear();
        for (const auto& lab : other.m_labs) {
            auto newLab = std::make_shared<LabWork>(lab->getId(), lab->getTitle(), lab->getMaxScore(), lab->getDeadline());
            newLab->setScore(lab->getScore());
            newLab->setPassed(lab->isPassed());
            m_labs.push_back(newLab);
        }
    }
    return *this;
}

Student::Student(Student&& other) noexcept : m_id(other.m_id), m_name(std::move(other.m_name)), m_labs(std::move(other.m_labs)) {
    other.m_id = 0;
}

Student& Student::operator=(Student&& other) noexcept {
    if (this != &other) {
        m_id = other.m_id;
        m_name = std::move(other.m_name);
        m_labs = std::move(other.m_labs);
        other.m_id = 0;
    }
    return *this;
}

void Student::addLabWork(std::shared_ptr<LabWork> lab) {
    m_labs.push_back(std::move(lab));
}

double Student::getAverageGrade() const {
    if (m_labs.empty()) return 0;
    double sum = 0;
    int count = 0;
    for (const auto& lab : m_labs) {
        if (lab->isPassed()) {
            sum += lab->getScore();
            count++;
        }
    }
    return count > 0 ? sum / count : 0;
}
