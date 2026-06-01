#pragma once
#include <vector>
#include <memory>
#include <string>

class LabWork;

class IRatingStrategy {
public:
    virtual ~IRatingStrategy() = default;
    virtual double calculate(const std::vector<std::shared_ptr<LabWork>>& labs) const = 0;
};
