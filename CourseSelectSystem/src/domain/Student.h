#pragma once

#include "User.h"
#include <utility>
#include <vector>

namespace css {

// 学生实体：封装学期学分上限与选课时间冲突等修课业务规则
class Student : public User {
public:
    static constexpr int kMaxSemesterCredits = 20; // 每学期学分上限

    Student(Id id, std::string username, std::string name, int grade = 1)
        : User(id, std::move(username), std::move(name), Role::Student), grade_(grade) {}

    int grade() const { return grade_; }

    // 业务规则：加入新课程学分后是否超出学期学分上限
    bool canAddCredits(int currentCredits, int addingCredits) const {
        return addingCredits > 0 &&
               currentCredits + addingCredits <= kMaxSemesterCredits;
    }

    // 业务规则：候选上课时段是否与已选课程的时段存在冲突
    static bool hasTimeConflict(const TimeSlot& candidate,
                                const std::vector<TimeSlot>& existingSlots) {
        for (const auto& slot : existingSlots) {
            if (candidate.overlaps(slot)) return true;
        }
        return false;
    }

private:
    int grade_; // 年级
};

} // namespace css
