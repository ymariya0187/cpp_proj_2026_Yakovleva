#pragma once
#include "IRatingStrategy.h"
#include "../core/LabWork.h"

class SimpleAverageStrategy final : public IRatingStrategy {
public:
    double calculate(const std::vector<std::shared_ptr<LabWork>>& labs) const override {
        if (labs.empty()) return 0;
        double sum = 0;
        int count = 0;
        for (const auto& lab : labs) {
            if (lab->isPassed()) {
                sum += lab->getScore();
                count++;
            }
        }
        return count > 0 ? sum / count : 0;
    }
};
