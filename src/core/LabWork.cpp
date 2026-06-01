#include "LabWork.h"

LabWork::LabWork(int id, std::string title, int maxScore, std::chrono::system_clock::time_point deadline)
    : m_id(id), m_title(std::move(title)), m_maxScore(maxScore), m_deadline(deadline) {}

void LabWork::setScore(int score) {
    if (score >= 0 && score <= m_maxScore) {
        m_score = score;
    }
}

void LabWork::setPassed(bool passed) {
    m_passed = passed;
}

std::shared_ptr<LabWork> LabWork::clone() const {
    auto newLab = std::make_shared<LabWork>(m_id, m_title, m_maxScore, m_deadline);
    newLab->setScore(m_score);
    newLab->setPassed(m_passed);
    return newLab;
}

int LabWork::getDaysOverdue() const {
    auto now = std::chrono::system_clock::now();
    auto diff = now - m_deadline;
    return std::chrono::duration_cast<std::chrono::hours>(diff).count() / 24;
}
double LabWork::getPenalty() const {
    int days = getDaysOverdue();
    if (days <= 0) return 0.0;
    double penalty = days * 0.10;
    return penalty > 0.70 ? 0.70 : penalty;
}
