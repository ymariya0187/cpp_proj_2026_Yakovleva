#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include <optional>

template<typename T>
class Repository {
public:
    void add(std::shared_ptr<T> item) {
        m_items.push_back(std::move(item));
    }
    
    void remove(int id) {
        auto it = std::find_if(m_items.begin(), m_items.end(),
            [id](const auto& item) { return item->getId() == id; });
        if (it != m_items.end()) {
            m_items.erase(it);
        }
    }
    
    std::optional<std::shared_ptr<T>> findById(int id) {
        auto it = std::find_if(m_items.begin(), m_items.end(),
            [id](const auto& item) { return item->getId() == id; });
        if (it != m_items.end()) {
            return *it;
        }
        return std::nullopt;
    }
    
    std::vector<std::shared_ptr<T>> findAll() const {
        return m_items;
    }
    
    size_t size() const { return m_items.size(); }
    
    template<typename Predicate>
    std::shared_ptr<T> findFirst(Predicate pred) const {
        auto it = std::find_if(m_items.begin(), m_items.end(), pred);
        if (it != m_items.end()) {
            return *it;
        }
        return nullptr;
    }
    
    template<typename Predicate>
    size_t countIf(Predicate pred) const {
        return std::count_if(m_items.begin(), m_items.end(), pred);
    }

    template<typename... Args>
    void addAll(Args... args) {
        (m_items.push_back(std::move(args)), ...);
    }
private:
    std::vector<std::shared_ptr<T>> m_items;
};
