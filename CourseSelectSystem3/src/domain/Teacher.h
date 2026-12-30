#pragma once

#include "User.h"

namespace css {

// 教师实体
class Teacher : public User {
public:
    Teacher(Id id, std::string username, std::string name, std::string department = "")
        : User(id, std::move(username), std::move(name), Role::Teacher),
          department_(std::move(department)) {}

    const std::string& department() const { return department_; }

private:
    std::string department_;
};

} // namespace css
