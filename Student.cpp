#include "Student.h"

Student::Student(int id, const std::string& name,
                 const std::string& studentId,
                 const std::string& department,
                 double unpaidFine)
    : User(id, name, studentId, department, unpaidFine) {}
int Student::getMaxBorrowCount() const { return 5; }
double Student::getBorrowDayMultiplier() const { return 1.0; }
std::string Student::getType() const { return "Student"; }
