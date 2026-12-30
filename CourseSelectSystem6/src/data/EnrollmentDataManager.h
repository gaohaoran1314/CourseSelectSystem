#pragma once

#include "DataManagerBase.h"
#include "common/Types.h"
#include "domain/Course.h"
#include "domain/Enrollment.h"
#include "domain/Student.h"
#include "domain/TeachingTask.h"
#include <string>
#include <vector>

namespace css {

// 已选课程关联信息（enrollments → teaching_tasks → courses → teachers → schedules）
// 供 listMyCourses 展示，并携带 enrollmentId 供成绩模块联调
struct EnrolledCourseInfo {
    Id enrollmentId = 0;
    Id taskId = 0;
    Id courseId = 0;
    std::string code;
    std::string title;
    int credits = 0;
    std::string semester;
    std::string teacherName;
    std::vector<TimeSlot> slots;
};

// 学生修课数据代管者：负责 enrollments 表的持久化与关联只读查询
// 负责人：高浩然
// 说明：本类只负责参数化 SQL 与实体映射，不承载业务规则（容量/学分/冲突等归领域层与控制器）
class EnrollmentDataManager : public DataManagerBase {
public:
    explicit EnrollmentDataManager(DbConnectionPtr connection)
        : DataManagerBase(std::move(connection)) {}

    // ---- 只读查询（第 2 次提交）----
    Result<std::vector<Enrollment>> findByStudent(Id studentId);
    Result<std::vector<Enrollment>> findByTask(Id taskId);
    Result<std::vector<TimeSlot>> findScheduleSlotsByStudent(Id studentId);
    Result<std::vector<TimeSlot>> findScheduleSlotsByTask(Id taskId);
    Result<std::vector<EnrolledCourseInfo>> findEnrolledCourses(Id studentId);
    Result<Student> findStudentById(Id studentId);
    Result<Course> findCourseById(Id courseId);
    Result<TeachingTask> findTaskById(Id taskId);
    Result<bool> hasPublishedGrade(Id studentId, Id taskId);

    // ---- 写操作 ----
    Result<void> insert(const Enrollment& enrollment);
    Result<void> remove(Id studentId, Id taskId);
    Result<int> countByTask(Id taskId);
};

} // namespace css
