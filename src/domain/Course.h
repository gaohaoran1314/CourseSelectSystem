#pragma once

#include "common/Types.h"
#include <string>

namespace css {

// 课程实体
class Course {
public:
    Course(Id id, std::string code, std::string title, int credits, int capacity)
        : id_(id), code_(std::move(code)), title_(std::move(title)),
          credits_(credits), capacity_(capacity) {}

    Id id() const { return id_; }
    const std::string& code() const { return code_; }
    const std::string& title() const { return title_; }
    int credits() const { return credits_; }
    int capacity() const { return capacity_; }

private:
    Id id_;
    std::string code_;
    std::string title_;
    int credits_;
    int capacity_;
};

} // namespace css
