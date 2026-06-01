#include "ReportLogger.h"
#include <iostream>
#include <chrono>
#include <iomanip>

ReportLogger& ReportLogger::getInstance() {
    static ReportLogger instance;
    return instance;
}

ReportLogger::~ReportLogger() {
    stop();
}

void ReportLogger::start() {
    if (m_running) return;
    m_running = true;
    m_thread = std::thread(&ReportLogger::workerLoop, this);
    
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    log("=== НАЧАЛО СЕАНСА ===");
}

void ReportLogger::stop() {
    if (!m_running) return;
    log("=== КОНЕЦ СЕАНСА ===");
    m_running = false;
    m_cv.notify_one();
    if (m_thread.joinable()) {
        m_thread.join();
    }
}

void ReportLogger::log(const std::string& event) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_queue.push(event);
    m_cv.notify_one();
}

void ReportLogger::workerLoop() {
    std::ofstream file(m_filename, std::ios::app);
    if (!file.is_open()) return;
    
    while (m_running) {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cv.wait(lock, [this] { return !m_queue.empty() || !m_running; });
        
        while (!m_queue.empty()) {
            auto now = std::chrono::system_clock::now();
            auto time_t = std::chrono::system_clock::to_time_t(now);
            file << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S") 
                 << " | " << m_queue.front() << "\n";
            file.flush();
            m_queue.pop();
        }
    }
}
