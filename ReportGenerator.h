#pragma once
#include <string>
#include "LibraryManager.h"

class ReportGenerator
{
public:
    static void generateReport(LibraryManager &manager,
                               std::string filename = "report.txt");
};