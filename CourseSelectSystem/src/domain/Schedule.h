#pragma once

#include "common/Types.h"

namespace css {

// 排课实体：教学任务对应的上课时段与教室，含冲突判定业务规则
class Schedule {
public:
    Schedule(Id id, Id taskId, TimeSlot slot, std::string room)
        : id_(id), taskId_(taskId), slot_(slot), room_(std::move(room)) {}

    Id id() const { return id_; }
    Id taskId() const { return taskId_; }
    const TimeSlot& slot() const { return slot_; }
    const std::string& room() const { return room_; }

    // 业务规则：与另一排课记录是否冲突（时段重叠且教室相同）
    bool conflictsWith(const Schedule& other) const {
        return slot_.overlaps(other.slot_) && room_ == other.room_;
    }

private:
    Id id_;
    Id taskId_;
    TimeSlot slot_;
    std::string room_;
};

} // namespace css
