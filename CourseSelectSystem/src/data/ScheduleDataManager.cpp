#include "ScheduleDataManager.h"
#include <cstdlib>
#include <string>

namespace css {

namespace {

// 从查询结果集中取字段，避免每个方法重复处理 PQgetvalue
std::string fieldStr(PGresult* res, int row, int col) {
    const char* v = PQgetvalue(res, row, col);
    return v ? std::string(v) : std::string();
}

int fieldInt(PGresult* res, int row, int col) {
    return std::atoi(fieldStr(res, row, col).c_str());
}

TimeSlot fieldSlot(PGresult* res, int row, int dayCol, int startCol, int endCol) {
    return TimeSlot{fieldInt(res, row, dayCol),
                    fieldInt(res, row, startCol),
                    fieldInt(res, row, endCol)};
}

Schedule rowToSchedule(PGresult* res, int row) {
    return Schedule(fieldInt(res, row, 0), fieldInt(res, row, 1),
                    fieldSlot(res, row, 2, 3, 4), fieldStr(res, row, 5));
}

template <typename T>
Result<T> queryError(const Result<PgResultPtr>& r) {
    return Result<T>::fail(r.code(), r.message());
}

} // namespace

Result<std::vector<TeachingTask>> ScheduleDataManager::listTasks() {
    auto q = query("SELECT id, course_id, teacher_id, semester "
                   "FROM teaching_tasks ORDER BY id");
    if (!q.isOk()) return queryError<std::vector<TeachingTask>>(q);

    std::vector<TeachingTask> tasks;
    PGresult* res = q.value().get();
    for (int i = 0; i < PQntuples(res); ++i) {
        tasks.emplace_back(fieldInt(res, i, 0), fieldInt(res, i, 1),
                           fieldInt(res, i, 2), fieldStr(res, i, 3));
    }
    return Result<std::vector<TeachingTask>>::ok(std::move(tasks));
}

Result<std::vector<TaskInfo>> ScheduleDataManager::listTaskInfos() {
    auto q = query("SELECT t.id, c.id, c.code, c.title, t.teacher_id, te.name, t.semester "
                   "FROM teaching_tasks t "
                   "JOIN courses c ON c.id = t.course_id "
                   "JOIN teachers te ON te.id = t.teacher_id "
                   "ORDER BY t.id");
    if (!q.isOk()) return queryError<std::vector<TaskInfo>>(q);

    std::vector<TaskInfo> list;
    PGresult* res = q.value().get();
    for (int i = 0; i < PQntuples(res); ++i) {
        TaskInfo info;
        info.taskId = fieldInt(res, i, 0);
        info.courseId = fieldInt(res, i, 1);
        info.courseCode = fieldStr(res, i, 2);
        info.courseTitle = fieldStr(res, i, 3);
        info.teacherId = fieldInt(res, i, 4);
        info.teacherName = fieldStr(res, i, 5);
        info.semester = fieldStr(res, i, 6);
        list.push_back(std::move(info));
    }
    return Result<std::vector<TaskInfo>>::ok(std::move(list));
}

Result<std::vector<ScheduleRow>> ScheduleDataManager::listScheduleRows() {
    auto q = query("SELECT s.id, s.task_id, c.code, c.title, te.name, "
                   "s.day_of_week, s.start_section, s.end_section, s.room "
                   "FROM schedules s "
                   "JOIN teaching_tasks t ON t.id = s.task_id "
                   "JOIN courses c ON c.id = t.course_id "
                   "JOIN teachers te ON te.id = t.teacher_id "
                   "ORDER BY s.day_of_week, s.start_section, s.id");
    if (!q.isOk()) return queryError<std::vector<ScheduleRow>>(q);

    std::vector<ScheduleRow> rows;
    PGresult* res = q.value().get();
    for (int i = 0; i < PQntuples(res); ++i) {
        ScheduleRow row;
        row.scheduleId = fieldInt(res, i, 0);
        row.taskId = fieldInt(res, i, 1);
        row.courseCode = fieldStr(res, i, 2);
        row.courseTitle = fieldStr(res, i, 3);
        row.teacherName = fieldStr(res, i, 4);
        row.slot = fieldSlot(res, i, 5, 6, 7);
        row.room = fieldStr(res, i, 8);
        rows.push_back(std::move(row));
    }
    return Result<std::vector<ScheduleRow>>::ok(std::move(rows));
}

Result<std::vector<Schedule>> ScheduleDataManager::listSchedules() {
    auto q = query("SELECT id, task_id, day_of_week, start_section, end_section, room "
                   "FROM schedules ORDER BY day_of_week, start_section, id");
    if (!q.isOk()) return queryError<std::vector<Schedule>>(q);

    std::vector<Schedule> list;
    PGresult* res = q.value().get();
    for (int i = 0; i < PQntuples(res); ++i) {
        list.push_back(rowToSchedule(res, i));
    }
    return Result<std::vector<Schedule>>::ok(std::move(list));
}

Result<std::vector<Schedule>> ScheduleDataManager::listSchedulesByTask(Id taskId) {
    auto q = query("SELECT id, task_id, day_of_week, start_section, end_section, room "
                   "FROM schedules WHERE task_id = $1 ORDER BY day_of_week, start_section, id",
                   {std::to_string(taskId)});
    if (!q.isOk()) return queryError<std::vector<Schedule>>(q);

    std::vector<Schedule> list;
    PGresult* res = q.value().get();
    for (int i = 0; i < PQntuples(res); ++i) {
        list.push_back(rowToSchedule(res, i));
    }
    return Result<std::vector<Schedule>>::ok(std::move(list));
}

Result<Schedule> ScheduleDataManager::findScheduleById(Id id) {
    auto q = query("SELECT id, task_id, day_of_week, start_section, end_section, room "
                   "FROM schedules WHERE id = $1",
                   {std::to_string(id)});
    if (!q.isOk()) return queryError<Schedule>(q);

    PGresult* res = q.value().get();
    if (PQntuples(res) == 0) {
        return Result<Schedule>::fail(ErrorCode::NotFound, "排课记录不存在");
    }
    return Result<Schedule>::ok(rowToSchedule(res, 0));
}

Result<Id> ScheduleDataManager::findTeacherIdByTask(Id taskId) {
    auto q = query("SELECT teacher_id FROM teaching_tasks WHERE id = $1",
                   {std::to_string(taskId)});
    if (!q.isOk()) return queryError<Id>(q);

    PGresult* res = q.value().get();
    if (PQntuples(res) == 0) {
        return Result<Id>::fail(ErrorCode::NotFound, "教学任务不存在");
    }
    return Result<Id>::ok(fieldInt(res, 0, 0));
}

Result<void> ScheduleDataManager::insertSchedule(const Schedule& schedule) {
    const auto& slot = schedule.slot();
    auto r = execute("INSERT INTO schedules "
                     "(task_id, day_of_week, start_section, end_section, room) "
                     "VALUES ($1, $2, $3, $4, $5)",
                     {std::to_string(schedule.taskId()),
                      std::to_string(slot.dayOfWeek),
                      std::to_string(slot.startSection),
                      std::to_string(slot.endSection),
                      schedule.room()});
    if (!r.isOk()) return Result<void>::fail(r.code(), r.message());
    return Result<void>::ok();
}

Result<void> ScheduleDataManager::updateSchedule(const Schedule& schedule) {
    const auto& slot = schedule.slot();
    auto r = execute("UPDATE schedules SET task_id = $1, day_of_week = $2, "
                     "start_section = $3, end_section = $4, room = $5 WHERE id = $6",
                     {std::to_string(schedule.taskId()),
                      std::to_string(slot.dayOfWeek),
                      std::to_string(slot.startSection),
                      std::to_string(slot.endSection),
                      schedule.room(),
                      std::to_string(schedule.id())});
    if (!r.isOk()) return Result<void>::fail(r.code(), r.message());
    if (r.value() == 0) {
        return Result<void>::fail(ErrorCode::NotFound, "排课记录不存在");
    }
    return Result<void>::ok();
}

Result<void> ScheduleDataManager::deleteSchedule(Id id) {
    auto r = execute("DELETE FROM schedules WHERE id = $1", {std::to_string(id)});
    if (!r.isOk()) return Result<void>::fail(r.code(), r.message());
    if (r.value() == 0) {
        return Result<void>::fail(ErrorCode::NotFound, "排课记录不存在");
    }
    return Result<void>::ok();
}

} // namespace css
