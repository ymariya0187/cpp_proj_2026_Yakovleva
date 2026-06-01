#pragma once
#include <string>
#include <atomic>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <fstream>

class ReportLogger {
public:
    static ReportLogger& getInstance();
    
    void start();
    void stop();
    void log(const std::string& event);
    
private:
    ReportLogger() = default;
    ~ReportLogger();
    
    void workerLoop();
    
    std::atomic<bool> m_running{false};
    std::thread m_thread;
    std::queue<std::string> m_queue;
    std::mutex m_mutex;
    std::condition_variable m_cv;
    std::string m_filename = "report.log";
};
