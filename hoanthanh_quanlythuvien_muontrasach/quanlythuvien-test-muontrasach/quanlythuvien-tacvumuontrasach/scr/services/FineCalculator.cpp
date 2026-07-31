#include "services/FineCalculator.h"

double FineCalculator::calculate(int daysOverdue) {
    if (daysOverdue <= 0) {
        return 0.0;
    }
    return daysOverdue * FINE_PER_DAY;
}