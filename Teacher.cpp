#include "Teacher.h"

Teacher::Teacher(int id, const std::string& name,
                 const std::string& studentId,
                 const std::string& department,
                 double unpaidFine)
    : User(id, name, studentId, department, unpaidFine) {}
int Teacher::getMaxBorrowCount() const { return 10; }
double Teacher::getBorrowDayMultiplier() const { return 2.0; }
std::string Teacher::getType() const { return "Teacher"; }
