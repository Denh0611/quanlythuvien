#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include <string>
#include "library/LibraryManager.h"

class ReportGenerator {
public:
    static void generateReport(LibraryManager &manager,
                               std::string filename = "report.txt");
};

#endif