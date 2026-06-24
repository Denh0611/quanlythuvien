#ifndef FINECALCULATOR_H
#define FINECALCULATOR_H

class FineCalculator {
public:
    static constexpr double FINE_PER_DAY = 5000.0;

    static double calculate(int daysOverdue);
};

#endif 