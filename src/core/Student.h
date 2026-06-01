#pragma once
#include <string>
#include <vector>
#include <memory>

class LabWork;

class Student {
public:
    Student(int id, std::string name);
    ~Student();
    Student(const Student& other);
    Student& operator=(const Student& other);
    Student(Student&& other) noexcept;
    Student& operator=(Student&& other) noexcept;
    
    int getId() const { return m_id; }
    const std::string& getName() const { return m_name; }
    void addLabWork(std::shared_ptr<LabWork> lab);
    double getAverageGrade() const;
    size_t getLabsCount() const { return m_labs.size(); }
    const std::vector<std::shared_ptr<LabWork>>& getLabs() const { return m_labs; }
    
private:
    int m_id;
    std::string m_name;
    std::vector<std::shared_ptr<LabWork>> m_labs;
};
