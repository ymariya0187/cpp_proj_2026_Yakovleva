#include "ActionLogger.h"
#include <fstream>
#include <iostream>
#include <chrono>
#include <iomanip>

ActionLogger& ActionLogger::getInstance() {
    static ActionLogger instance;
    return instance;
}

ActionLogger::~ActionLogger() {
    stop();
}

void ActionLogger::start() {
    if (m_running) return;
    m_running = true;
    m_thread = std::thread(&ActionLogger::workerLoop, this);
    log("=== ПРОГРАММА ЗАПУЩЕНА ===");
}

void ActionLogger::stop() {
    if (!m_running) return;
    log("=== ПРОГРАММА ЗАВЕРШЕНА ===");
    m_running = false;
    m_cv.notify_one();
    if (m_thread.joinable()) {
        m_thread.join();
    }
}

void ActionLogger::log(const std::string& action) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_queue.push(action);
    m_cv.notify_one();
}

void ActionLogger::workerLoop() {
    std::ofstream logFile("user_actions.log", std::ios::app);
    if (!logFile.is_open()) return;
    
    while (m_running) {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, [this] { return !m_queue.empty() || !m_running; });
        
        while (!m_queue.empty()) {
            auto now = std::chrono::system_clock::now();
            auto time_t = std::chrono::system_clock::to_time_t(now);
            logFile << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S") 
                    << " | " << m_queue.front() << "\n";
            logFile.flush();
            m_queue.pop();
        }
    }
}

void ActionLogger::logGrade(const std::string& studentName, const std::string& labTitle, int score) {
    log("ОЦЕНКА | " + studentName + " | " + labTitle + " | " + std::to_string(score));
}
