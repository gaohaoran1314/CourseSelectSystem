#include "ScheduleController.h"
#include <map>
#include <sstream>

namespace css {

Result<std::string> ScheduleController::listTasks() {
    auto tasks = dm_.listTaskInfos();
    if (!tasks.isOk()) return Result<std::string>::fail(tasks.code(), tasks.message());

    std::ostringstream oss;
    for (const auto& t : tasks.value()) {
        oss << t.taskId << ". " << t.courseCode << " " << t.courseTitle
            << " | " << t.teacherName << " | " << t.semester << "\n";
    }
    if (tasks.value().empty()) oss << "暂无教学任务\n";
    return Result<std::string>::ok(oss.str());
}

// 系统边界：表现层只传 taskId/slot/room，本方法负责取任务教师、检查三类冲突并落库
Result<void> ScheduleController::arrangeTask(Id taskId, TimeSlot slot,
                                             const std::string& room) {
    if (!slot.isValid()) {
        return Result<void>::fail(ErrorCode::InvalidInput, "星期或节次超出范围");
    }
    if (!ScheduleRule::isValidRoom(room)) {
        return Result<void>::fail(ErrorCode::InvalidInput, "教室不能为空");
    }

    // 先确认任务存在，避免为无效编号开启事务
    auto teacher = dm_.findTeacherIdByTask(taskId);
    if (!teacher.isOk()) return Result<void>::fail(teacher.code(), teacher.message());

    auto tx = dm_.beginTransaction();
    if (!tx.isOk()) return tx;

    auto result = checkAndSave(taskId, slot, room, 0);
    if (!result.isOk()) {
        dm_.rollbackTransaction();
        return result;
    }
    auto commit = dm_.commitTransaction();
    if (!commit.isOk()) {
        dm_.rollbackTransaction();
        return commit;
    }
    return Result<void>::ok();
}

Result<void> ScheduleController::checkAndSave(Id taskId, TimeSlot slot,
                                              const std::string& room, Id excludeId) {
    auto infos = dm_.listTaskInfos();
    if (!infos.isOk()) return Result<void>::fail(infos.code(), infos.message());

    std::map<Id, Id> teacherOfTask;
    std::map<Id, std::string> teacherNames;
    for (const auto& info : infos.value()) {
        teacherOfTask[info.taskId] = info.teacherId;
        teacherNames[info.teacherId] = info.teacherName;
    }

    auto target = teacherOfTask.find(taskId);
    if (target == teacherOfTask.end()) {
        return Result<void>::fail(ErrorCode::NotFound, "教学任务不存在");
    }
    Id teacherId = target->second;

    auto existing = dm_.listSchedules();
    if (!existing.isOk()) return Result<void>::fail(existing.code(), existing.message());

    for (const auto& s : existing.value()) {
        if (s.id() == excludeId) continue;
        auto other = teacherOfTask.find(s.taskId());
        Id otherTeacher = (other == teacherOfTask.end()) ? -1 : other->second;

        if (ScheduleRule::taskConflict(taskId, slot, s.taskId(), s.slot())) {
            return Result<void>::fail(ErrorCode::Conflict,
                "该教学任务在 " + slot.toString() + " 已有排课");
        }
        if (ScheduleRule::teacherConflict(teacherId, slot, otherTeacher, s.slot())) {
            std::string name = teacherNames.count(teacherId) ? teacherNames[teacherId] : "该教师";
            return Result<void>::fail(ErrorCode::Conflict,
                name + "在 " + slot.toString() + " 已有课");
        }
        if (ScheduleRule::roomConflict(slot, room, s.slot(), s.room())) {
            return Result<void>::fail(ErrorCode::Conflict,
                "教室 " + room + " 在 " + slot.toString() + " 已被占用");
        }
    }

    Schedule schedule(excludeId, taskId, slot, room);
    if (excludeId == 0) return dm_.insertSchedule(schedule);
    return dm_.updateSchedule(schedule);
}

// 调课时先取出原记录的任务编号，再按新时段重新检查冲突，排除自身这条记录
Result<void> ScheduleController::adjustSchedule(Id scheduleId, TimeSlot slot,
                                                const std::string& room) {
    if (!slot.isValid()) {
        return Result<void>::fail(ErrorCode::InvalidInput, "星期或节次超出范围");
    }
    if (!ScheduleRule::isValidRoom(room)) {
        return Result<void>::fail(ErrorCode::InvalidInput, "教室不能为空");
    }

    auto old = dm_.findScheduleById(scheduleId);
    if (!old.isOk()) return Result<void>::fail(old.code(), old.message());

    auto tx = dm_.beginTransaction();
    if (!tx.isOk()) return tx;

    auto result = checkAndSave(old.value().taskId(), slot, room, scheduleId);
    if (!result.isOk()) {
        dm_.rollbackTransaction();
        return result;
    }
    auto commit = dm_.commitTransaction();
    if (!commit.isOk()) {
        dm_.rollbackTransaction();
        return commit;
    }
    return Result<void>::ok();
}

Result<void> ScheduleController::cancelSchedule(Id scheduleId) {
    return dm_.deleteSchedule(scheduleId);
}

Result<std::string> ScheduleController::listSchedule() {
    auto rows = dm_.listScheduleRows();
    if (!rows.isOk()) return Result<std::string>::fail(rows.code(), rows.message());

    std::ostringstream oss;
    oss << "编号 | 课程 | 教师 | 时间 | 教室\n";
    for (const auto& r : rows.value()) {
        oss << r.scheduleId << " | " << r.courseCode << " " << r.courseTitle
            << " | " << r.teacherName << " | " << r.slot.toString()
            << " | " << r.room << "\n";
    }
    oss << "共 " << rows.value().size() << " 条排课记录\n";
    return Result<std::string>::ok(oss.str());
}

} // namespace css
