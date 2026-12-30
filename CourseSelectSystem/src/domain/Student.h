#pragma once

#include "User.h"

namespace css {

// 学生实体：高浩然（学生修课）负责扩充业务规则
class Student : public User {
public:
    Student(Id id, std::string username, std::string name, int grade = 1)
        : User(id, std::move(username), std::move(name), Role::Student), grade_(grade) {}

    int grade() const { return grade_; }

private:
    int grade_; // 年级
};

} // namespace css
