#include "EnrollmentController.h"
#include <sstream>

namespace css {

// 选课用例：依次校验学生/任务/课程存在、重复选课、容量、学分上限、时间冲突，全部通过后插入
Result<void> EnrollmentController::selectCourse(Id studentId, Id taskId) {
    auto student = dm_.findStudentById(studentId);
    if (!student.isOk()) return Result<void>::fail(student.code(), student.message());

    auto task = dm_.findTaskById(taskId);
    if (!task.isOk()) return Result<void>::fail(task.code(), task.message());

    auto course = dm_.findCourseById(task.value().courseId());
    if (!course.isOk()) return Result<void>::fail(course.code(), course.message());

    // 1) 重复选课：按学生已选记录判断是否已选该教学任务
    auto existing = dm_.findByStudent(studentId);
    if (!existing.isOk()) return Result<void>::fail(existing.code(), existing.message());
    for (const auto& e : existing.value()) {
        if (e.isForTask(taskId)) {
            return Result<void>::fail(ErrorCode::Conflict, "已选修该教学任务，请勿重复选课");
        }
    }

    // 2) 容量校验（领域规则 Course::isFull）
    auto enrolledCount = dm_.countByTask(taskId);
    if (!enrolledCount.isOk()) {
        return Result<void>::fail(enrolledCount.code(), enrolledCount.message());
    }
    if (course.value().isFull(enrolledCount.value())) {
        return Result<void>::fail(ErrorCode::Conflict, "课程容量已满");
    }

    // 3) 学分上限校验（领域规则 Student::canAddCredits）
    auto enrolledCourses = dm_.findEnrolledCourses(studentId);
    if (!enrolledCourses.isOk()) {
        return Result<void>::fail(enrolledCourses.code(), enrolledCourses.message());
    }
    int currentCredits = 0;
    for (const auto& info : enrolledCourses.value()) {
        currentCredits += info.credits;
    }
    if (!student.value().canAddCredits(currentCredits, course.value().credits())) {
        return Result<void>::fail(ErrorCode::Conflict, "超过每学期学分上限");
    }

    // 4) 时间冲突校验（领域规则 Student::hasTimeConflict + TimeSlot::overlaps）
    auto existingSlots = dm_.findScheduleSlotsByStudent(studentId);
    if (!existingSlots.isOk()) {
        return Result<void>::fail(existingSlots.code(), existingSlots.message());
    }
    auto candidateSlots = dm_.findScheduleSlotsByTask(taskId);
    if (!candidateSlots.isOk()) {
        return Result<void>::fail(candidateSlots.code(), candidateSlots.message());
    }
    for (const auto& slot : candidateSlots.value()) {
        if (Student::hasTimeConflict(slot, existingSlots.value())) {
            return Result<void>::fail(ErrorCode::Conflict, "上课时间与已选课程冲突");
        }
    }

    // 全部通过后插入（EnrollmentDataManager::insert 内部已加事务）
    return dm_.insert(Enrollment(0, studentId, taskId));
}

// 退课用例：校验选课记录存在、无已发布成绩后删除
Result<void> EnrollmentController::dropCourse(Id studentId, Id taskId) {
    // 1) 存在性校验：该学生确实选修了该教学任务
    auto existing = dm_.findByStudent(studentId);
    if (!existing.isOk()) return Result<void>::fail(existing.code(), existing.message());
    bool found = false;
    for (const auto& e : existing.value()) {
        if (e.belongsTo(studentId) && e.isForTask(taskId)) {
            found = true;
            break;
        }
    }
    if (!found) {
        return Result<void>::fail(ErrorCode::NotFound, "未找到该选课记录，无法退课");
    }

    // 2) 已发布成绩禁止退课（避免成绩悬空）
    auto published = dm_.hasPublishedGrade(studentId, taskId);
    if (!published.isOk()) {
        return Result<void>::fail(published.code(), published.message());
    }
    if (published.value()) {
        return Result<void>::fail(ErrorCode::Conflict, "该课程成绩已发布，不允许退课");
    }

    // 3) 删除选课记录（EnrollmentDataManager::remove 内部已加事务）
    return dm_.remove(studentId, taskId);
}

// 编排已修课程查询：读取关联课程详情，汇总学分并输出（携带 enrollmentId 供成绩模块联调）
Result<std::string> EnrollmentController::listMyCourses(Id studentId) {
    auto student = dm_.findStudentById(studentId);
    if (!student.isOk()) {
        return Result<std::string>::fail(student.code(), student.message());
    }

    auto courses = dm_.findEnrolledCourses(studentId);
    if (!courses.isOk()) {
        return Result<std::string>::fail(courses.code(), courses.message());
    }

    std::ostringstream oss;
    oss << "学生 " << student.value().name() << "（编号 " << studentId << "）的已修课程：\n";
    const auto& list = courses.value();
    if (list.empty()) {
        oss << "  （暂无选课记录）";
        return Result<std::string>::ok(oss.str());
    }

    int totalCredits = 0;
    for (const auto& info : list) {
        oss << "  [选课记录 " << info.enrollmentId << "] "
            << info.code << " " << info.title << "（" << info.credits << " 学分）"
            << " | " << info.semester << " | 教师：" << info.teacherName;
        if (!info.slots.empty()) {
            oss << " | 时段：";
            for (std::size_t i = 0; i < info.slots.size(); ++i) {
                if (i > 0) oss << "、";
                oss << info.slots[i].toString();
            }
        }
        oss << "\n";
        totalCredits += info.credits;
    }
    oss << "合计：" << list.size() << " 门课程，" << totalCredits << " 学分";

    return Result<std::string>::ok(oss.str());
}

} // namespace css
