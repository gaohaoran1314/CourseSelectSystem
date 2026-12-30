#pragma once

#include "common/Types.h"
#include <string>

namespace css {

// 用户基类：封装身份信息，派生出学生/教师/教学秘书
class User {
public:
    User(Id id, std::string username, std::string name, Role role)
        : id_(id), username_(std::move(username)), name_(std::move(name)), role_(role) {}
    virtual ~User() = default;

    Id id() const { return id_; }
    const std::string& username() const { return username_; }
    const std::string& name() const { return name_; }
    Role role() const { return role_; }

private:
    Id id_;
    std::string username_;
    std::string name_;
    Role role_;
};

} // namespace css
