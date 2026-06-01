#pragma once
#include <coroutine>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include "../core/Student.h"

template<typename T>
class PaginatedGenerator {
public:
    struct promise_type {
        T current_value;
        int current_page = 0;
        int page_size = 10;
        
        PaginatedGenerator get_return_object() {
            return PaginatedGenerator{std::coroutine_handle<promise_type>::from_promise(*this)};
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
    
    PaginatedGenerator(handle_type h) : handle(h) {}
    ~PaginatedGenerator() { if (handle) handle.destroy(); }
    
    PaginatedGenerator(const PaginatedGenerator&) = delete;
    PaginatedGenerator& operator=(const PaginatedGenerator&) = delete;
    
    PaginatedGenerator(PaginatedGenerator&& other) noexcept : handle(other.handle) {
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

struct PageRequest {
    bool continue_reading;
};

PaginatedGenerator<std::vector<std::shared_ptr<Student>>> getStudentsPaginated(const std::vector<std::shared_ptr<Student>>& students, int pageSize = 10);
