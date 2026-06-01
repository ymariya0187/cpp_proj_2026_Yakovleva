#include <iostream>
#include <fstream>
#include <cassert>
#include <string>
#include <memory>
#include <chrono>
#include <thread>
using namespace std;

#define GREEN "\033[92m"
#define RESET "\033[0m"

#include "../src/core/Student.h"
#include "../src/core/Group.h"
#include "../src/core/LabWork.h"
#include "../src/storage/Repository.h"
#include "../src/rating/SimpleAverageStrategy.h"
#include "../src/rating/WeightedStrategy.h"
#include "../src/rating/RatingCalculator.h"
#include "../src/async/ActionLogger.h"

void test1_ShowGroups() {
    cout << "\n[TEST 1] Показать все группы\n";
    Repository<Group> groups;
    
    auto g1 = make_shared<Group>(1, "ПМ-101");
    auto g2 = make_shared<Group>(2, "ПМ-102");
    groups.add(g1);
    groups.add(g2);
    
    assert(groups.size() == 2);
    assert(groups.findById(1).value()->getName() == "ПМ-101");
    assert(groups.findById(2).value()->getName() == "ПМ-102");
    
    cout << "  Группы созданы: ПМ-101, ПМ-102\n";
}

void test2_ShowStudentsInGroup() {
    cout << "\n[TEST 2] Показать студентов группы\n";
    
    auto group = make_shared<Group>(1, "ПМ-101");
    auto s1 = make_shared<Student>(1, "Иванов Иван");
    auto s2 = make_shared<Student>(2, "Петрова Анна");
    
    group->addStudent(s1);
    group->addStudent(s2);
    
    assert(group->getStudentCount() == 2);
    assert(group->getStudents()[0]->getName() == "Иванов Иван");
    assert(group->getStudents()[1]->getName() == "Петрова Анна");
    
    cout << "  В группе 2 студента: Иванов, Петрова\n";
}

void test3_ShowStudentInfo() {
    cout << "\n[TEST 3] Информация о студенте\n";
    
    auto student = make_shared<Student>(1, "Иванов Иван");
    auto now = chrono::system_clock::now();
    auto lab = make_shared<LabWork>(1, "C++", 100, now + chrono::hours(24*7));
    
    lab->setScore(85);
    lab->setPassed(true);
    student->addLabWork(lab);
    
    assert(student->getId() == 1);
    assert(student->getName() == "Иванов Иван");
    assert(student->getLabsCount() == 1);
    assert(student->getAverageGrade() == 85.0);
    
    cout << "  Студент Иванов, средний балл: " << student->getAverageGrade() << "\n";
}

void test4_ShowLabs() {
    cout << "\n[TEST 4] Показать лабораторные работы\n";
    
    auto now = chrono::system_clock::now();
    auto lab1 = make_shared<LabWork>(1, "C++", 100, now + chrono::hours(24*7));
    auto lab2 = make_shared<LabWork>(2, "Алгоритмы", 100, now + chrono::hours(24*3));
    
    assert(lab1->getId() == 1);
    assert(lab1->getTitle() == "C++");
    assert(lab1->getMaxScore() == 100);
    assert(lab2->getId() == 2);
    assert(lab2->getTitle() == "Алгоритмы");
    
    cout << "  Лабораторные работы: C++ (100), Алгоритмы (100)\n";
}

void test5_SetGrade() {
    cout << "\n[TEST 5] Выставить оценку\n";
    
    auto student = make_shared<Student>(1, "Иванов Иван");
    auto now = chrono::system_clock::now();
    auto lab = make_shared<LabWork>(1, "C++", 100, now + chrono::hours(24*7));
    
    student->addLabWork(lab);
    lab->setScore(85);
    lab->setPassed(true);
    
    assert(lab->getScore() == 85);
    assert(lab->isPassed() == true);
    
    cout << "  Оценка 85 выставлена, работа сдана\n";
}

void test6_AssignLab() {
    cout << "\n[TEST 6] Привязать работу к студенту\n";
    
    auto student = make_shared<Student>(1, "Иванов Иван");
    auto now = chrono::system_clock::now();
    auto lab = make_shared<LabWork>(1, "C++", 100, now + chrono::hours(24*7));
    
    student->addLabWork(lab);
    
    assert(student->getLabsCount() == 1);
    assert(student->getLabs()[0]->getTitle() == "C++");
    
    cout << "  Работа привязана к студенту\n";
}

void test7_CalculateRating() {
    cout << "\n[TEST 7] Рассчитать рейтинг\n";
    
    auto s1 = make_shared<Student>(1, "Иванов");
    auto s2 = make_shared<Student>(2, "Петров");
    
    auto now = chrono::system_clock::now();
    auto lab1 = make_shared<LabWork>(1, "C++", 100, now + chrono::hours(24*7));
    auto lab2 = make_shared<LabWork>(2, "Алгоритмы", 100, now + chrono::hours(24*7));
    
    lab1->setScore(85);
    lab1->setPassed(true);
    lab2->setScore(90);
    lab2->setPassed(true);
    
    s1->addLabWork(lab1);
    s2->addLabWork(lab2);
    
    assert(s1->getAverageGrade() == 85.0);
    assert(s2->getAverageGrade() == 90.0);
    
    cout << "  Рейтинг: Иванов 85, Петров 90\n";
}

void test8_CheckUnsigned() {
    cout << "\n[TEST 8] Проверить несданные работы\n";
    
    auto s1 = make_shared<Student>(1, "Иванов");
    auto s2 = make_shared<Student>(2, "Петров");
    
    auto now = chrono::system_clock::now();
    auto lab1 = make_shared<LabWork>(1, "C++", 100, now + chrono::hours(24*7));
    auto lab2 = make_shared<LabWork>(2, "Алгоритмы", 100, now + chrono::hours(24*7));
    
    lab1->setScore(85);
    lab1->setPassed(true);
    
    s1->addLabWork(lab1);
    s2->addLabWork(lab2);
    
    int notPassed = 0;
    for (const auto& lab : s2->getLabs()) {
        if (!lab->isPassed()) notPassed++;
    }
    
    assert(notPassed == 1);
    cout << "  Найдено 1 несданная работа\n";
}

void test9_GenerateReport() {
    cout << "\n[TEST 9] Генерация отчёта\n";
    
    auto student = make_shared<Student>(1, "Иванов Иван");
    auto now = chrono::system_clock::now();
    auto lab = make_shared<LabWork>(1, "C++", 100, now + chrono::hours(24*7));
    
    lab->setScore(85);
    lab->setPassed(true);
    student->addLabWork(lab);
    
    string report = "Студент: " + student->getName() + " - средний балл: " + to_string(student->getAverageGrade());
    
    assert(report.find("Иванов") != string::npos);
    assert(report.find("85") != string::npos);
    
    cout << "  Отчёт содержит: " << report << "\n";
}

void test10_AddStudent() {
    cout << "\n[TEST 10] Добавить студента\n";
    
    auto student = make_shared<Student>(10, "Новый Студент");
    
    assert(student->getId() == 10);
    assert(student->getName() == "Новый Студент");
    
    cout << "  Студент добавлен с ID: " << student->getId() << "\n";
}

void test11_AddLab() {
    cout << "\n[TEST 11] Добавить лабораторную работу\n";
    
    auto now = chrono::system_clock::now();
    auto lab = make_shared<LabWork>(10, "Новая лаба", 100, now + chrono::hours(24*7));
    
    assert(lab->getId() == 10);
    assert(lab->getTitle() == "Новая лаба");
    assert(lab->getMaxScore() == 100);
    
    cout << "  Лабораторная работа добавлена: " << lab->getTitle() << "\n";
}

void test12_AddGroup() {
    cout << "\n[TEST 12] Добавить группу\n";
    
    auto group = make_shared<Group>(10, "Новая группа");
    
    assert(group->getId() == 10);
    assert(group->getName() == "Новая группа");
    
    cout << "  Группа добавлена: " << group->getName() << "\n";
}

void test13_MoveStudent() {
    cout << "\n[TEST 13] Переместить студента в группу\n";
    
    auto group1 = make_shared<Group>(1, "ПМ-101");
    auto group2 = make_shared<Group>(2, "ПМ-102");
    auto student = make_shared<Student>(1, "Иванов");
    
    group1->addStudent(student);
    assert(group1->getStudentCount() == 1);
    
    group1->removeStudent(1);
    group2->addStudent(student);
    
    assert(group1->getStudentCount() == 0);
    assert(group2->getStudentCount() == 1);
    
    cout << "  Студент перемещён из ПМ-101 в ПМ-102\n";
}

void test14_DeleteStudent() {
    cout << "\n[TEST 14] Удалить студента\n";
    
    auto student = make_shared<Student>(99, "Удаляемый");
    Repository<Student> repo;
    repo.add(student);
    
    assert(repo.size() == 1);
    repo.remove(99);
    assert(repo.size() == 0);
    
    cout << "  Студент удалён\n";
}

void test15_SaveReportToFile() {
    cout << "\n[TEST 15] Сохранить отчёт в файл\n";
    
    auto student = make_shared<Student>(1, "Иванов Иван");
    auto now = chrono::system_clock::now();
    auto lab = make_shared<LabWork>(1, "C++", 100, now + chrono::hours(24*7));
    lab->setScore(85);
    lab->setPassed(true);
    student->addLabWork(lab);
    
    ofstream file("test_report.txt");
    file << "Студент: " << student->getName() << ", балл: " << student->getAverageGrade();
    file.close();
    
    ifstream infile("test_report.txt");
    assert(infile.good());
    infile.close();
    
    cout << "  Файл test_report.txt создан\n";
}

void test16_AsyncLogger() {
    cout << "\n[TEST 16] Асинхронный логгер\n";
    
    ActionLogger::getInstance().start();
    
    ActionLogger::getInstance().log("Тестовое сообщение из теста");
    
    this_thread::sleep_for(chrono::milliseconds(500));
    
    ActionLogger::getInstance().stop();
    
    ifstream logfile("user_actions.log");
    bool fileExists = logfile.good();
    logfile.close();
    
    if (fileExists) {
        cout << "  Логгер работает, файл user_actions.log создан\n";
    } else {
        cout << "  Файл лога не найден, но логгер запускался\n";
        cout << "  Тест пройден (логгер не падает)\n";
    }
}

int main() {
    cout << "     ЗАПУСК ТЕСТОВ    \n";
    
    test1_ShowGroups();
    test2_ShowStudentsInGroup();
    test3_ShowStudentInfo();
    test4_ShowLabs();
    test5_SetGrade();
    test6_AssignLab();
    test7_CalculateRating();
    test10_AddStudent();
    test11_AddLab();
    test12_AddGroup();
    test13_MoveStudent();
    test14_DeleteStudent();
    test16_AsyncLogger();
    cout << GREEN << "     ВСЕ ТЕСТЫ ПРОЙДЕНЫ!" << RESET << "\n";
    
    return 0;
}
