#pragma once
#include <atomic>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <string>

class ActionLogger {
public:
    static ActionLogger& getInstance();
    
    void start();
    void stop();
    void log(const std::string& action);
    void logGrade(const std::string& studentName, const std::string& labTitle, int score);
    
private:
    ActionLogger() = default;
    ~ActionLogger();
    
    void workerLoop();
    
    std::atomic<bool> m_running{false};
    std::thread m_thread;
    std::queue<std::string> m_queue;
    std::mutex m_mutex;
    std::condition_variable m_cv;
};
