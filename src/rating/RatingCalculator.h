#pragma once
#include <memory>
#include <vector>
#include "IRatingStrategy.h"

class RatingCalculator {
public:
    void setStrategy(std::shared_ptr<IRatingStrategy> strategy);
    double calculate(const std::vector<std::shared_ptr<LabWork>>& labs) const;
    
private:
    std::shared_ptr<IRatingStrategy> m_strategy;
};
