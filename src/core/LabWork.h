#pragma once
#include <string>
#include <chrono>

class LabWork {
public:
    LabWork(int id, std::string title, int maxScore, std::chrono::system_clock::time_point deadline);
    void setScore(int score);
    void setPassed(bool passed);
    int getScore() const { return m_score; }
    int getMaxScore() const { return m_maxScore; }
    int getDaysOverdue() const;
    double getPenalty() const;
    int getId() const { return m_id; }
    const std::string& getTitle() const { return m_title; }
    bool isPassed() const { return m_passed; }
    std::chrono::system_clock::time_point getDeadline() const { return m_deadline; }
    std::shared_ptr<LabWork> clone() const;
    
private:
    int m_id;
    std::string m_title;
    int m_maxScore;
    int m_score = 0;
    bool m_passed = false;
    std::chrono::system_clock::time_point m_deadline;
};
