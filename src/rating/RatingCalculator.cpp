#include "RatingCalculator.h"

void RatingCalculator::setStrategy(std::shared_ptr<IRatingStrategy> strategy) {
    m_strategy = std::move(strategy);
}

double RatingCalculator::calculate(const std::vector<std::shared_ptr<LabWork>>& labs) const {
    if (!m_strategy) return 0;
    return m_strategy->calculate(labs);
}
