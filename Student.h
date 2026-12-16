#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
public:
    Student(int id, const std::string& name,
            const std::string& studentId = "",
            const std::string& department = "",
            double unpaidFine = 0.0);
    ~Student() override = default;

    int getMaxBorrowCount() const override;
    double getBorrowDayMultiplier() const override;
    std::string getType() const override;
};

#endif
