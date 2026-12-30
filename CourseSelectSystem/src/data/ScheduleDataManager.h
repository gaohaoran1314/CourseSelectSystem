#pragma once

#include "DataManagerBase.h"
#include "domain/Schedule.h"
#include "domain/TeachingTask.h"
#include <string>
#include <vector>

namespace css {

// 教学任务展示信息，关联课程名和教师名，供终端选择任务时使用
struct TaskInfo {
    Id taskId = 0;
    Id courseId = 0;
    std::string courseCode;
    std::string courseTitle;
    Id teacherId = 0;
    std::string teacherName;
    std::string semester;
};

// 课表展示行：关联课程、教师信息，供课表输出使用
struct ScheduleRow {
    Id scheduleId = 0;
    Id taskId = 0;
    std::string courseCode;
    std::string courseTitle;
    std::string teacherName;
    TimeSlot slot;
    std::string room;
};

// 排课数据代管者：负责 teaching_tasks / schedules 表的持久化与实体映射
// 负责人：李增海
class ScheduleDataManager : public DataManagerBase {
public:
    explicit ScheduleDataManager(DbConnectionPtr connection)
        : DataManagerBase(std::move(connection)) {}

    Result<std::vector<TeachingTask>> listTasks();
    Result<std::vector<TaskInfo>> listTaskInfos();
    Result<std::vector<ScheduleRow>> listScheduleRows();
    Result<std::vector<Schedule>> listSchedules();
    Result<std::vector<Schedule>> listSchedulesByTask(Id taskId);
    Result<Schedule> findScheduleById(Id id);
    Result<Id> findTeacherIdByTask(Id taskId);
    Result<void> insertSchedule(const Schedule& schedule);
    Result<void> updateSchedule(const Schedule& schedule);
    Result<void> deleteSchedule(Id id);
};

} // namespace css
