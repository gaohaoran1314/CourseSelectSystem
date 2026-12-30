#pragma once

#include "DataManagerBase.h"
#include "domain/Schedule.h"
#include "domain/TeachingTask.h"
#include <vector>

namespace css {

// 排课数据代管者：负责 teaching_tasks / schedules 表的持久化与实体映射
// 负责人：李增海
class ScheduleDataManager : public DataManagerBase {
public:
    explicit ScheduleDataManager(DbConnectionPtr connection)
        : DataManagerBase(std::move(connection)) {}

    Result<std::vector<TeachingTask>> listTasks();
    Result<std::vector<Schedule>> listSchedules();
    Result<std::vector<Schedule>> listSchedulesByTask(Id taskId);
    Result<Schedule> findScheduleById(Id id);
    Result<Id> findTeacherIdByTask(Id taskId);
    Result<void> insertSchedule(const Schedule& schedule);
    Result<void> updateSchedule(const Schedule& schedule);
    Result<void> deleteSchedule(Id id);
};

} // namespace css
