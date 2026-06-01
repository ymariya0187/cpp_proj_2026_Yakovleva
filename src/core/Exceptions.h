#pragma once
#include <stdexcept>
#include <string>

class StudentNotFoundException : public std::runtime_error {
public:
    explicit StudentNotFoundException(int id) 
        : std::runtime_error("Студент с ID " + std::to_string(id) + " не найден") {}
};

class LabNotFoundException : public std::runtime_error {
public:
    explicit LabNotFoundException(int id) 
        : std::runtime_error("Лабораторная работа с ID " + std::to_string(id) + " не найдена") {}
};

class GroupNotFoundException : public std::runtime_error {
public:
    explicit GroupNotFoundException(int id) 
        : std::runtime_error("Группа с ID " + std::to_string(id) + " не найдена") {}
};

class InvalidScoreException : public std::runtime_error {
public:
    InvalidScoreException(int score, int maxScore) 
        : std::runtime_error("Оценка " + std::to_string(score) + " должна быть от 0 до " + std::to_string(maxScore)) {}
};
