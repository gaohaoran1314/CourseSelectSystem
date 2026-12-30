#pragma once

#include "common/Types.h"
#include <string>

namespace css {

// 排课冲突判定规则，供应用逻辑层调用
class ScheduleRule {
public:
    static bool isValidRoom(const std::string& room) {
        return !room.empty() && room.size() <= 64;
    }

    // 同一位教师在同一时段不能上两门课
    static bool teacherConflict(Id teacherA, const TimeSlot& slotA,
                                Id teacherB, const TimeSlot& slotB) {
        return teacherA == teacherB && slotA.overlaps(slotB);
    }

    // 同一间教室在同一时段不能安排两门课
    static bool roomConflict(const TimeSlot& slotA, const std::string& roomA,
                             const TimeSlot& slotB, const std::string& roomB) {
        return slotA.overlaps(slotB) && roomA == roomB;
    }

    // 同一个教学任务不能在重叠时段重复安排
    static bool taskConflict(Id taskA, const TimeSlot& slotA,
                             Id taskB, const TimeSlot& slotB) {
        return taskA == taskB && slotA.overlaps(slotB);
    }
};

// 排课实体：教学任务对应的上课时段与教室，含冲突判定业务规则
class Schedule {
public:
    Schedule(Id id, Id taskId, TimeSlot slot, std::string room)
        : id_(id), taskId_(taskId), slot_(slot), room_(std::move(room)) {}

    Id id() const { return id_; }
    Id taskId() const { return taskId_; }
    const TimeSlot& slot() const { return slot_; }
    const std::string& room() const { return room_; }

    // 业务规则：与另一排课记录是否教室冲突（时段重叠且教室相同）
    bool conflictsWith(const Schedule& other) const {
        return ScheduleRule::roomConflict(slot_, room_, other.slot_, other.room_);
    }

private:
    Id id_;
    Id taskId_;
    TimeSlot slot_;
    std::string room_;
};

} // namespace css
