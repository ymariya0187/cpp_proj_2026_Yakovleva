#pragma once
#include <coroutine>
#include <string>
#include <vector>
#include <memory>
#include <future>
#include <fstream>
#include "../core/Student.h"

template<typename T>
class Generator {
public:
    struct promise_type {
        T current_value;
        
        Generator get_return_object() {
            return Generator{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        
        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void unhandled_exception() { std::terminate(); }
        
        std::suspend_always yield_value(T value) {
            current_value = value;
            return {};
        }
        
        void return_void() {}
    };
    
    using handle_type = std::coroutine_handle<promise_type>;
    
    Generator(handle_type h) : handle(h) {}
    ~Generator() { if (handle) handle.destroy(); }
    
    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;
    
    Generator(Generator&& other) noexcept : handle(other.handle) {
        other.handle = nullptr;
    }
    
    bool next() {
        if (!handle || handle.done()) return false;
        handle.resume();
        return !handle.done();
    }
    
    T current() const { return handle.promise().current_value; }
    
private:
    handle_type handle;
};

Generator<std::string> generateReportLines(const std::vector<std::shared_ptr<Student>>& students);

std::future<bool> saveReportToFileAsync(const std::vector<std::shared_ptr<Student>>& students, const std::string& filename);
