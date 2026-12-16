#ifndef TEACHER_H
#define TEACHER_H

#include "User.h"

class Teacher : public User {
public:
    Teacher(int id, const std::string& name,
            const std::string& studentId = "",
            const std::string& department = "",
            double unpaidFine = 0.0);
    ~Teacher() override = default;

    int getMaxBorrowCount() const override;
    double getBorrowDayMultiplier() const override;
    std::string getType() const override;
};

#endif
