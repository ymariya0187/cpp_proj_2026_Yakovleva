#pragma once
#include <string>
#include <vector>
#include <memory>

class Student;

class Group {
public:
    Group(int id, std::string name);
    void addStudent(std::shared_ptr<Student> student);
    void removeStudent(int studentId);
    const std::vector<std::shared_ptr<Student>>& getStudents() const;
    int getId() const { return m_id; }
    const std::string& getName() const { return m_name; }
    size_t getStudentCount() const { return m_students.size(); }
    
private:
    int m_id;
    std::string m_name;
    std::vector<std::shared_ptr<Student>> m_students;
};
