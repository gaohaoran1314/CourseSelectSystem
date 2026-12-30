#include "ScheduleDataManager.h"

namespace css {

// TODO(李增海): 实现 tasks / schedules 表 SQL 与实体映射
Result<std::vector<TeachingTask>> ScheduleDataManager::listTasks() {
    return Result<std::vector<TeachingTask>>::fail(ErrorCode::NotImplemented, "listTasks 待实现");
}

Result<std::vector<Schedule>> ScheduleDataManager::listSchedules() {
    return Result<std::vector<Schedule>>::fail(ErrorCode::NotImplemented, "listSchedules 待实现");
}

Result<void> ScheduleDataManager::insertSchedule(const Schedule& /*schedule*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "insertSchedule 待实现");
}

Result<void> ScheduleDataManager::updateSchedule(const Schedule& /*schedule*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "updateSchedule 待实现");
}

} // namespace css
