#include "ConsoleUI.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>
#include <future>
#include <thread>
#include <stdexcept>
#include <algorithm>
#include "../async/ActionLogger.h"
#include "../core/Student.h"
#include "../core/Group.h"
#include "../core/LabWork.h"
#include "../storage/Repository.h"
#include "../rating/SimpleAverageStrategy.h"
#include "../rating/WeightedStrategy.h"
#include "../async/ReportLogger.h"
#include "../rating/RatingCalculator.h"
#include "../async/StudentCoroutine.h"
#include "../core/Exceptions.h"
#include <ctime>

static int nextStudentId = 4;
static int nextLabId = 5;
static int nextGroupId = 3;

static std::string formatDate(std::chrono::system_clock::time_point tp) {
    auto time_t = std::chrono::system_clock::to_time_t(tp);
    std::tm* tm = std::localtime(&time_t);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%d.%m.%Y", tm);
    return std::string(buffer);
}

#define RESET   "\033[0m"
#define RED     "\033[91m"
#define GREEN   "\033[92m"
#define YELLOW  "\033[93m"
#define BLUE    "\033[94m"
#define MAGENTA "\033[95m"
#define CYAN    "\033[96m"
#define BOLD    "\033[1m"

static void setGradeForAll();
static Repository<Student> m_studentRepo;
static Repository<LabWork> m_labRepo;
static Repository<Group> m_groupRepo;
static RatingCalculator m_ratingCalc;

static void showStudentLabs(int studentId) {
    auto student = m_studentRepo.findById(studentId);
    if (!student) return;
    
    std::cout << "  Лабораторные работы студента " << student.value()->getName() << ":\n";
    auto labs = student.value()->getLabs();
    if (labs.empty()) {
        std::cout << "    (нет привязанных работ)\n";
    } else {
        for (const auto& l : labs) {
            std::cout << "    " << l->getId() << ". " << l->getTitle() 
                      << " - оценка: " << l->getScore() << "/" << l->getMaxScore();
        }
    }
}

static void showAvailableStudents() {
    std::cout << "  Доступные студенты:\n";
    for (const auto& s : m_studentRepo.findAll()) {
        std::cout << "    " << s->getId() << ". " << s->getName() << "\n";
    }
}

static void showAvailableGroups() {
    std::cout << "  Доступные группы:\n";
    for (const auto& g : m_groupRepo.findAll()) {
        std::cout << "    " << g->getId() << ". " << g->getName() << "\n";
    }
}

static void showAvailableLabs() {
    std::cout << "  Доступные лабораторные работы:\n";
    for (const auto& l : m_labRepo.findAll()) {
        std::cout << "    " << l->getId() << ". " << l->getTitle() << "\n";
    }
}

static void initDemoData() {
    auto group1 = std::make_shared<Group>(1, "ПМ-101");
    auto group2 = std::make_shared<Group>(2, "ПМ-102");
    m_groupRepo.add(group1);
    m_groupRepo.add(group2);
    
    auto now = std::chrono::system_clock::now();
    
    auto lab1 = std::make_shared<LabWork>(1, "Программирование на C++", 100, now + std::chrono::hours(24 * 7));  
    auto lab2 = std::make_shared<LabWork>(2, "Алгоритмы и структуры данных", 100, now + std::chrono::hours(24 * 3));
    auto lab3 = std::make_shared<LabWork>(3, "Базы данных", 100, now - std::chrono::hours(24 * 2));
    auto lab4 = std::make_shared<LabWork>(4, "ООП на C++", 100, now + std::chrono::hours(24 * 14));
    
    m_labRepo.add(lab1);
    m_labRepo.add(lab2);
    m_labRepo.add(lab3);
    m_labRepo.add(lab4);
    
    auto student1 = std::make_shared<Student>(1, "Иванов Иван");
    auto s1_lab1 = lab1->clone();
    auto s1_lab2 = lab2->clone();
    auto s1_lab3 = lab3->clone();
    auto s1_lab4 = lab4->clone();
    
    s1_lab1->setScore(95);
    s1_lab1->setPassed(true);
    s1_lab2->setScore(88);
    s1_lab2->setPassed(true);
    s1_lab3->setScore(75);
    s1_lab3->setPassed(true);
    s1_lab4->setScore(0);
    s1_lab4->setPassed(false);
    
    student1->addLabWork(s1_lab1);
    student1->addLabWork(s1_lab2);
    student1->addLabWork(s1_lab3);
    student1->addLabWork(s1_lab4);
    
    auto student2 = std::make_shared<Student>(2, "Петрова Анна");
    auto s2_lab1 = lab1->clone();
    auto s2_lab2 = lab2->clone();
    auto s2_lab3 = lab3->clone();
    
    s2_lab1->setScore(65);
    s2_lab1->setPassed(true);
    s2_lab2->setScore(0);
    s2_lab2->setPassed(false);
    s2_lab3->setScore(0);
    s2_lab3->setPassed(false);
    
    student2->addLabWork(s2_lab1);
    student2->addLabWork(s2_lab2);
    student2->addLabWork(s2_lab3);
    
    auto student3 = std::make_shared<Student>(3, "Сидоров Петр");
    auto s3_lab1 = lab1->clone();
    
    s3_lab1->setScore(45);
    s3_lab1->setPassed(true);
    
    student3->addLabWork(s3_lab1);
    
    m_studentRepo.add(student1);
    m_studentRepo.add(student2);
    m_studentRepo.add(student3);
    
    group1->addStudent(student1);
    group1->addStudent(student2);
    group2->addStudent(student3);
}

static void showMenu() {
    std::cout << "\n" << CYAN << "========================================" << RESET << "\n";
    std::cout << CYAN << BOLD << "   СИСТЕМА УЧЁТА ЛАБОРАТОРНЫХ РАБОТ" << RESET << "\n";
    std::cout << CYAN << "========================================" << RESET << "\n";
    
    std::cout << CYAN << "\n ПРОСМОТР" << RESET << "\n";
    std::cout << "  " << GREEN << "1." << RESET << " Показать все группы\n";
    std::cout << "  " << GREEN << "2." << RESET << " Показать студентов группы\n";
    std::cout << "  " << GREEN << "3." << RESET << " Показать информацию о студенте\n";
    std::cout << "  " << GREEN << "4." << RESET << " Показать лабораторные работы\n";
    
    std::cout << YELLOW << "\nОЦЕНКИ" << RESET << "\n";
    std::cout << "  " << GREEN << "5." << RESET << " Выставить оценку\n";
    std::cout << "  " << GREEN << "6." << RESET << " Привязать работу к студенту\n";
    std::cout << "  " << GREEN << "7." << RESET << " Рассчитать рейтинг группы\n";
    std::cout << "  " << GREEN << "8." << RESET << " Показать студентов с самым низким баллом\n";    
    
    std::cout << MAGENTA << "\n УПРАВЛЕНИЕ" << RESET << "\n";
    std::cout << "  " << GREEN << "9." << RESET << " Добавить студента\n";
    std::cout << "  " << GREEN << "10." << RESET << " Добавить лабораторную работу\n";
    std::cout << "  " << GREEN << "11." << RESET << " Добавить группу\n";
    std::cout << "  " << GREEN << "12." << RESET << " Переместить студента в группу\n";
    std::cout << "  " << GREEN << "13." << RESET << " Удалить студента\n";
    
    std::cout << RED << "\n ВЫХОД" << RESET << "\n";
    std::cout << "  " << RED << "0." << RESET << " Выход\n";
    
    std::cout << CYAN << "\n========================================" << RESET << "\n";
    std::cout << BOLD << "Выберите действие: " << RESET;
}

static void showGroups() {
    std::cout << "\n" << CYAN << "--- Список групп ---" << RESET << "\n";
    for (const auto& g : m_groupRepo.findAll()) {
        std::cout << "  " << g->getId() << ". " << BOLD << g->getName() << RESET 
                  << " (студентов: " << g->getStudentCount() << ")" << "\n";
    }
}

static void showStudentsByLowestGrade() {
    std::cout << "\n" << CYAN << "--- Студенты от худших к лучшим ---" << RESET << "\n";
    
    auto students = m_studentRepo.findAll();
    auto gen = getStudentsPaginated(students, 1);
    
    int place = 1;
    bool hasNext = gen.next();
    
    while (hasNext) {
        auto page = gen.current();
        if (!page.empty()) {
            auto s = page[0];
            double avg = s->getAverageGrade();
            std::string color = (avg >= 60) ? GREEN : (avg >= 40) ? YELLOW : RED;
            
            std::cout << "\n  " << place << ". " << s->getName() 
                      << " - " << color << std::fixed << std::setprecision(2) << avg << RESET << "\n";
            std::cout << "     Лабораторные работы:\n";
            for (const auto& lab : s->getLabs()) {
                std::cout << "       " << lab->getTitle() 
                          << ": " << lab->getScore() << "/" << lab->getMaxScore() << "\n";
            }
        }
        
        hasNext = gen.next();
        
        if (hasNext) {
            std::cout << "\n  Показать следующего студента? (1 - да, 0 - нет): ";
            int choice;
            std::cin >> choice;
            if (!choice) break;
        }
        place++;
    }
    
    std::cout << GREEN << "\n  Просмотр завершён!" << RESET << "\n";
}

static void showStudentsInGroup() {
    showAvailableGroups();
    std::cout << "  ID группы: ";
    int groupId;
    std::cin >> groupId;
    
    auto group = m_groupRepo.findById(groupId);
    if (!group) {
        std::cout << RED << "  Группа не найдена!" << RESET << "\n";
        return;
    }
    
    std::cout << "\n" << CYAN << "--- Студенты группы " << group.value()->getName() << " ---" << RESET << "\n";
    
    auto students = group.value()->getStudents();
    if (students.empty()) {
        std::cout << "  (нет студентов в группе)\n";
        return;
    }
    
    for (const auto& s : students) {
        double avg = s->getAverageGrade();
        std::string color = (avg >= 60) ? GREEN : (avg >= 40) ? YELLOW : RED;
        
        std::cout << "  " << s->getId() << ". " << BOLD << s->getName() << RESET 
                  << " - средний балл: " << color << std::fixed << std::setprecision(2) << avg << RESET << "\n";
    }
}

static void removeStudent() {
    showAvailableStudents();
    
    int studentId;
    std::cout << "  ID студента для удаления: ";
    std::cin >> studentId;
    
    auto student = m_studentRepo.findById(studentId);
    if (!student) {
        std::cout << RED << "  Студент не найден!" << RESET << "\n";
        return;
    }
    
    std::cout << "  Удалить студента \"" << student.value()->getName() 
              << "\"? (1 - да, 0 - нет): ";
    int confirm;
    std::cin >> confirm;
    
    if (!confirm) {
        std::cout << YELLOW << "  Отменено" << RESET << "\n";
        return;
    }
    
    for (const auto& g : m_groupRepo.findAll()) {
        g->removeStudent(studentId);
    }
    
    m_studentRepo.remove(studentId);
    
    std::cout << GREEN << "  Студент удалён!" << RESET << "\n";
}

static void showLabs() {
    std::cout << "\n" << CYAN << "--- Лабораторные работы ---" << RESET << "\n";
    
    auto now = std::chrono::system_clock::now();
    
    for (const auto& l : m_labRepo.findAll()) {
        auto deadline = l->getDeadline();
        
        auto time_t = std::chrono::system_clock::to_time_t(deadline);
        std::tm* tm = std::localtime(&time_t);
        char buffer[20];
        std::strftime(buffer, sizeof(buffer), "%d.%m.%Y", tm);
        std::string dateStr(buffer);
        
        int overdueDays = l->getDaysOverdue();
        std::string deadlineStr;
        std::string color;
        
        if (overdueDays > 0) {
            color = RED;
            deadlineStr = dateStr;
        } else if (overdueDays == 0) {
            color = YELLOW;
            deadlineStr = dateStr;
        } else {
            color = GREEN;
            deadlineStr = dateStr;
        }
        
        std::cout << "  " << color << "[" << l->getId() << "] " << RESET
                  << BOLD << l->getTitle() << RESET
                  << " (макс: " << l->getMaxScore() << ")"
                  << " - дедлайн: " << color << deadlineStr << RESET << "\n";
    }
}

static void setGrade() {
    std::cout << "\n" << CYAN << "--- Выставление оценки ---" << RESET << "\n";
    
    showAvailableGroups();
    std::cout << "  ID группы: ";
    int groupId;
    std::cin >> groupId;
    
    auto group = m_groupRepo.findById(groupId);
    if (!group) {
        std::cout << RED << "  Группа не найдена!" << RESET << "\n";
        return;
    }
    
    std::cout << "\n" << CYAN << "--- Студенты группы " << group.value()->getName() << " ---" << RESET << "\n";
    auto studentsInGroup = group.value()->getStudents();
    if (studentsInGroup.empty()) {
        std::cout << "  (нет студентов в группе)\n";
        return;
    }
    
    for (const auto& s : studentsInGroup) {
        std::cout << "    " << s->getId() << ". " << s->getName() << "\n";
    }
    
    std::cout << "\n  ID студента: ";
    int studentId;
    std::cin >> studentId;
    
    auto student = m_studentRepo.findById(studentId);
    if (!student) {
        std::cout << RED << "  Студент не найден!" << RESET << "\n";
        return;
    }
    
    bool inGroup = false;
    for (const auto& s : group.value()->getStudents()) {
        if (s->getId() == studentId) {
            inGroup = true;
            break;
        }
    }
    if (!inGroup) {
        std::cout << RED << "  Студент не принадлежит выбранной группе!" << RESET << "\n";
        return;
    }
    
    auto labs = student.value()->getLabs();
    if (labs.empty()) {
        std::cout << RED << "  У студента нет привязанных работ! Сначала привяжите (пункт 6)" << RESET << "\n";
        return;
    }
    
    std::cout << "\n" << CYAN << "--- Лабораторные работы студента " << student.value()->getName() << " ---" << RESET << "\n";
    for (const auto& l : labs) {
        int overdue = l->getDaysOverdue();
        std::string overdueMsg = "";
        if (overdue > 0) {
            overdueMsg = " (просрочка: " + std::to_string(overdue) + " дн.)";
        }
        std::cout << "    " << l->getId() << ". " << l->getTitle() 
                  << " - текущая оценка: " << l->getScore() << "/" << l->getMaxScore()
                  << overdueMsg << "\n";
    }
    
    std::cout << "\n  ID работы: ";
    int labId;
    std::cin >> labId;
    
    std::shared_ptr<LabWork> selectedLab;
    for (const auto& l : labs) {
        if (l->getId() == labId) {
            selectedLab = l;
            break;
        }
    }
    
    if (!selectedLab) {
        std::cout << RED << "  Работа не привязана к этому студенту!" << RESET << "\n";
        return;
    }
    
    std::vector<std::shared_ptr<Student>> studentsWithSameLab;
    int templateId = selectedLab->getId();
    
    for (const auto& s : m_studentRepo.findAll()) {
        for (const auto& l : s->getLabs()) {
            if (l->getId() == templateId) {
                studentsWithSameLab.push_back(s);
                break;
            }
        }
    }
    
    std::cout << "\n" << CYAN << "--- Студенты, у которых есть эта работа ---" << RESET << "\n";
    for (const auto& s : studentsWithSameLab) {
        std::cout << "    " << s->getId() << ". " << s->getName() << "\n";
    }
    
    std::cout << "\n  Поставить оценку всем студентам из списка? (1 - да, 0 - только выбранному): ";
    int applyToAll;
    std::cin >> applyToAll;
    
    int maxScore = selectedLab->getMaxScore();
    std::cout << "  Оценка (0-" << maxScore << "): ";
    int score;
    std::cin >> score;
    
    try {
        if (score < 0 || score > maxScore) {
            throw std::runtime_error("Оценка должна быть от 0 до " + std::to_string(maxScore));
        }
        
        int overdueDays = selectedLab->getDaysOverdue();
        int applyPenalty = 0;
        
        if (overdueDays > 0) {
            std::cout << YELLOW << "  Дедлайн просрочен на " << overdueDays 
                      << " дн. Штраф " << (int)(selectedLab->getPenalty() * 100) << "%" << RESET << "\n";
            std::cout << "  Учитывать дедлайн? (1 - да, 0 - нет): ";
            std::cin >> applyPenalty;
        } else {
            std::cout << GREEN << "  Дедлайн не просрочен" << RESET << "\n";
        }
        
        int count = 0;
        if (applyToAll) {
            for (const auto& s : studentsWithSameLab) {
                for (const auto& l : s->getLabs()) {
                    if (l->getId() == templateId) {
                        int finalScore = score;
                        int labOverdue = l->getDaysOverdue();
                        
                        if (applyPenalty && labOverdue > 0 && score > 0) {
                            double penalty = l->getPenalty();
                            int penaltyPoints = (int)(score * penalty);
                            finalScore = score - penaltyPoints;
                            if (finalScore < 0) finalScore = 0;
                        }
                        
                        l->setScore(finalScore);
                        l->setPassed(finalScore > 0);
                        count++;
                        break;
                    }
                }
            }
            std::cout << GREEN << "\n  Оценка выставлена " << count << " студентам!" << RESET << "\n";
        } else {
            int finalScore = score;
            if (applyPenalty && overdueDays > 0 && score > 0) {
                double penalty = selectedLab->getPenalty();
                int penaltyPoints = (int)(score * penalty);
                finalScore = score - penaltyPoints;
                if (finalScore < 0) finalScore = 0;
                std::cout << YELLOW << "  Штраф " << (int)(penalty * 100) << "%: -" << penaltyPoints << " баллов" << RESET << "\n";
            }
            
            selectedLab->setScore(finalScore);
            selectedLab->setPassed(true);
            
            std::cout << GREEN << "Оценка " << finalScore << " выставлена!" << RESET << "\n";
        }
        
    } catch (const std::runtime_error& e) {
        std::cout << RED << "  Ошибка: " << e.what() << RESET << "\n";
        return;
    }
}

static void assignLabToStudent() {
    std::cout << "\n" << CYAN << "--- Привязка работы к студенту ---" << RESET << "\n";
    
    showAvailableStudents();
    std::cout << "  ID студента: ";
    int studentId;
    std::cin >> studentId;
    
    showAvailableLabs();
    std::cout << "  ID работы: ";
    int labId;
    std::cin >> labId;
    
    auto student = m_studentRepo.findById(studentId);
    auto lab = m_labRepo.findById(labId);
    
    if (student && lab) {
        for (const auto& l : student.value()->getLabs()) {
            if (l->getId() == labId) {
                std::cout << YELLOW << "  Работа уже привязана к этому студенту!" << RESET << "\n";
                return;
            }
        }
        
        auto labCopy = lab.value()->clone();
        labCopy->setScore(0);
        labCopy->setPassed(false);
        
        student.value()->addLabWork(labCopy);
        std::cout << GREEN << "  Работа \"" << lab.value()->getTitle() 
                  << "\" привязана к студенту \"" << student.value()->getName() 
                  << "\" (статус: НЕ СДАНО)" << RESET << "\n";
    } else {
        std::cout << RED << "  Студент или работа не найдены!" << RESET << "\n";
    }
}

static void calculateRating() {
    std::cout << "\n" << CYAN << "--- Расчёт рейтинга по группе ---" << RESET << "\n";
    
    showAvailableGroups();
    std::cout << "  ID группы: ";
    int groupId;
    std::cin >> groupId;
    
    auto group = m_groupRepo.findById(groupId);
    if (!group) {
        std::cout << RED << "  Группа не найдена!" << RESET << "\n";
        return;
    }
    
    std::cout << "\n" << CYAN << "--- Рейтинг группы " << group.value()->getName() << " ---" << RESET << "\n";
    
    auto students = group.value()->getStudents();
    if (students.empty()) {
        std::cout << "  (нет студентов в группе)\n";
        return;
    }
    
    std::vector<std::pair<double, std::shared_ptr<Student>>> ranking;
    for (const auto& s : students) {
        double rating = s->getAverageGrade();
        ranking.push_back({rating, s});
    }
    
    std::sort(ranking.begin(), ranking.end(), 
        [](const auto& a, const auto& b) { return a.first > b.first; });
    
    int place = 1;
    for (const auto& [rating, s] : ranking) {
        std::string color = (rating >= 60) ? GREEN : (rating >= 40) ? YELLOW : RED;
        
        std::cout << "  " << place << ". " << s->getName() 
                  << " - рейтинг: " << color << std::fixed << std::setprecision(2) << rating << RESET << "\n";
        place++;
    }
    
    double total = 0;
    for (const auto& s : students) {
        total += s->getAverageGrade();
    }
    double groupAvg = students.empty() ? 0 : total / students.size();
    std::string avgColor = (groupAvg >= 60) ? GREEN : (groupAvg >= 40) ? YELLOW : RED;
    
    std::cout << "\n  Средний рейтинг группы: " << avgColor << std::fixed << std::setprecision(2) << groupAvg << RESET << "\n";
}

static void addStudent() {
    try {
        std::string name;
        std::cout << "  Имя студента: ";
        std::cin.ignore();
        std::getline(std::cin, name);
        
        if (name.empty()) {
            throw std::runtime_error("Имя не может быть пустым");
        }
        
        int id = nextStudentId++;
        auto student = std::make_shared<Student>(id, name);
        m_studentRepo.add(student);
        
        std::cout << GREEN << "  Студент добавлен с ID = " << id << RESET << "\n";
    } catch (const std::exception& e) {
        std::cout << RED << "  Ошибка: " << e.what() << RESET << "\n";
    }
}

static void addLab() {
    std::cout << "\n" << CYAN << "--- Добавление лабораторной работы ---" << RESET << "\n";
    
    std::string title;
    int maxScore, days;
    
    std::cout << "  Название работы: ";
    std::cin.ignore();
    std::getline(std::cin, title);
    std::cout << "  Максимальный балл: ";
    std::cin >> maxScore;
    std::cout << "  Дедлайн через дней (отрицательное для просрочки): ";
    std::cin >> days;
    
    int id = nextLabId++;
    auto deadline = std::chrono::system_clock::now() + std::chrono::hours(days * 24);
    auto lab = std::make_shared<LabWork>(id, title, maxScore, deadline);
    m_labRepo.add(lab);
    
    std::cout << GREEN << "  ✓ Лабораторная работа \"" << title << "\" добавлена с ID = " << id << RESET << "\n";
}

static void addGroup() {
    std::cout << "\n" << CYAN << "--- Добавление группы ---" << RESET << "\n";
    
    std::string name;
    std::cout << "  Название группы: ";
    std::cin.ignore();
    std::getline(std::cin, name);
    
    int id = nextGroupId++;
    auto group = std::make_shared<Group>(id, name);
    m_groupRepo.add(group);
    
    std::cout << GREEN << "  ✓ Группа \"" << name << "\" добавлена с ID = " << id << RESET << "\n";
}

static void moveStudentToGroup() {
    std::cout << "\n" << CYAN << "--- Перемещение студента в группу ---" << RESET << "\n";
    
    showAvailableStudents();
    std::cout << "  ID студента: ";
    int studentId;
    std::cin >> studentId;
    
    showAvailableGroups();
    std::cout << "  ID группы: ";
    int groupId;
    std::cin >> groupId;
    
    auto student = m_studentRepo.findById(studentId);
    auto group = m_groupRepo.findById(groupId);
    
    if (student && group) {
        for (auto& g : m_groupRepo.findAll()) {
            g->removeStudent(studentId);
        }
        group.value()->addStudent(student.value());
        std::cout << GREEN << "  ✓ Студент \"" << student.value()->getName() 
                  << "\" перемещён в группу \"" << group.value()->getName() << "\"" << RESET << "\n";
    } else {
        std::cout << RED << "  ✗ Студент или группа не найдены!" << RESET << "\n";
    }
}

static void showStudentInfo() {
    std::cout << "\n" << CYAN << "--- Информация о студенте ---" << RESET << "\n";
    
    showAvailableGroups();
    std::cout << "  ID группы: ";
    int groupId;
    std::cin >> groupId;
    
    auto group = m_groupRepo.findById(groupId);
    if (!group) {
        std::cout << RED << "  ✗ Группа не найдена!" << RESET << "\n";
        return;
    }
    
    std::cout << "\n" << CYAN << "--- Студенты группы " << group.value()->getName() << " ---" << RESET << "\n";
    auto students = group.value()->getStudents();
    if (students.empty()) {
        std::cout << "  (нет студентов в группе)\n";
        return;
    }
    
    for (const auto& s : students) {
        double avg = s->getAverageGrade();
        std::string color = (avg >= 60) ? GREEN : (avg >= 40) ? YELLOW : RED;
        std::cout << "    " << s->getId() << ". " << s->getName() 
                  << " - средний балл: " << color << std::fixed << std::setprecision(2) << avg << RESET << "\n";
    }
    
    std::cout << "\n  ID студента: ";
    int studentId;
    std::cin >> studentId;
    
    auto student = m_studentRepo.findById(studentId);
    if (!student) {
        std::cout << RED << "  ✗ Студент не найден!" << RESET << "\n";
        return;
    }
    
    bool inGroup = false;
    for (const auto& s : group.value()->getStudents()) {
        if (s->getId() == studentId) {
            inGroup = true;
            break;
        }
    }
    if (!inGroup) {
        std::cout << RED << "  ✗ Студент не принадлежит выбранной группе!" << RESET << "\n";
        return;
    }
    
    double avg = student.value()->getAverageGrade();
    std::string avgColor = (avg >= 60) ? GREEN : (avg >= 40) ? YELLOW : RED;
    
    std::cout << "\n" << BOLD << student.value()->getName() << RESET 
              << " (ID: " << student.value()->getId() << ")" << "\n";
    std::cout << "  Группа: " << group.value()->getName() << "\n";
    std::cout << "  Средний балл: " << avgColor << std::fixed << std::setprecision(2) << avg << RESET << "\n\n";
    
    auto labs = student.value()->getLabs();
    if (labs.empty()) {
        std::cout << "  Лабораторные работы: (нет)\n";
    } else {
        std::cout << "  Лабораторные работы:\n";
        for (const auto& lab : labs) {
            std::string status = lab->isPassed() ? "СДАНО" : "НЕ СДАНО";
            std::string color = lab->isPassed() ? GREEN : RED;
            std::string dateStr = formatDate(lab->getDeadline());
            int daysOverdue = lab->getDaysOverdue();
            
            std::string deadlineInfo;
            if (daysOverdue > 0) {
                deadlineInfo = std::string(RED) + " (дедлайн: " + dateStr + ")" + RESET;
            } else if (daysOverdue == 0) {
                deadlineInfo = std::string(YELLOW) + " (дедлайн: " + dateStr + ")" + RESET;
            } else {
                deadlineInfo = std::string(GREEN) + " (дедлайн: " + dateStr + ")" + RESET;
            }
            
            std::cout << "    " << lab->getId() << ". " << lab->getTitle() << deadlineInfo << "\n";            
            std::cout << "       Оценка: " << lab->getScore() << "/" << lab->getMaxScore() << "\n";
            std::cout << "       Статус: " << color << status << RESET << "\n";
            std::cout << "\n";
        }
    }
}

static void handleChoice(int choice) {
    if (choice != 1 && choice != 2 && choice != 3 && choice != 4) {
        ActionLogger::getInstance().log("Выполнено действие: " + std::to_string(choice));
    }
    switch (choice) {
        case 1: showGroups(); break;
        case 2: showStudentsInGroup(); break;
        case 3: showStudentInfo(); break;
        case 4: showLabs(); break;
        case 5: {
            ReportLogger::getInstance().log("Выставление оценки");
            setGrade();
            break;
        }
        case 6: {
            ReportLogger::getInstance().log("Привязка работы к студенту");
            assignLabToStudent();
            break;
        }
        case 7: calculateRating(); break;
        case 8: showStudentsByLowestGrade(); break;
        case 9: {
            ReportLogger::getInstance().log("Добавление студента");
            addStudent();
            break;
        }
        case 10: {
            ReportLogger::getInstance().log("Добавление лабораторной работы");
            addLab();
            break;
        }
        case 11: {
            ReportLogger::getInstance().log("Добавление группы");
            addGroup();
            break;
        }
        case 12: {
            ReportLogger::getInstance().log("Перемещение студента в группу");
            moveStudentToGroup();
            break;
        }
        case 13: {
            ReportLogger::getInstance().log("Удаление студента");
            removeStudent();
            break;
        }
        case 0: std::cout << GREEN << "\n  До свидания!\n" << RESET; break;
        default: std::cout << RED << "\n  Неверный выбор!\n" << RESET; break;
    }
}

void ConsoleUI::run() {
    ReportLogger::getInstance().start();
    initDemoData();
    int choice;
    do {
        showMenu();
        std::cin >> choice;
        handleChoice(choice);
    } while (choice != 0);
    ReportLogger::getInstance().stop();
}
