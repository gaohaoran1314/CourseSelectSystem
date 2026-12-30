#pragma once

#include "common/Types.h"
#include <string>
#include <utility>

namespace css {

// 课程实体：封装课程容量与学分相关业务规则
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

    // 业务规则：已选人数达到或超过容量时不可再选
    bool isFull(int enrolledCount) const {
        return enrolledCount >= capacity_;
    }

    // 业务规则：剩余可选名额（负数按 0 处理）
    int remainingCapacity(int enrolledCount) const {
        int left = capacity_ - enrolledCount;
        return left > 0 ? left : 0;
    }

private:
    Id id_;
    std::string code_;
    std::string title_;
    int credits_;
    int capacity_;
};

} // namespace css
