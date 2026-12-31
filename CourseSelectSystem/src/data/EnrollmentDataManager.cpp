#include "EnrollmentDataManager.h"
#include <cstdlib>
#include <utility>

namespace css {
namespace {

// 从查询结果集读取整型列（列号从 0 开始）
int getInt(PGresult* res, int row, int col) {
    return std::atoi(PQgetvalue(res, row, col));
}

// 从查询结果集读取字符串列
std::string getStr(PGresult* res, int row, int col) {
    return PQgetvalue(res, row, col);
}

// 行 → Enrollment 实体映射
Enrollment toEnrollment(PGresult* res, int row) {
    return Enrollment(getInt(res, row, 0), getInt(res, row, 1), getInt(res, row, 2));
}

// 行 → TimeSlot 值映射（三列依次为 day_of_week, start_section, end_section）
TimeSlot toTimeSlot(PGresult* res, int row, int dayCol, int startCol, int endCol) {
    return TimeSlot{getInt(res, row, dayCol),
                    getInt(res, row, startCol),
                    getInt(res, row, endCol)};
}

// 统一透传 query 的失败结果
template <typename T>
Result<T> propagateError(const Result<PgResultPtr>& qr) {
    return Result<T>::fail(qr.code(), qr.message());
}

// 在事务中执行写操作，任何一步失败自动 ROLLBACK 并透传错误
template <typename Fn>
Result<void> runInTransaction(DataManagerBase& dm, Fn&& op) {
    auto begin = dm.beginTransaction();
    if (!begin.isOk()) return begin;
    auto r = op();
    if (!r.isOk()) {
        dm.rollbackTransaction();
        return r;
    }
    auto commit = dm.commitTransaction();
    if (!commit.isOk()) return commit;
    return Result<void>::ok();
}

} // namespace

// 按学生查询其全部选课记录
Result<std::vector<Enrollment>> EnrollmentDataManager::findByStudent(Id studentId) {
    auto qr = query(
        "SELECT id, student_id, task_id FROM enrollments "
        "WHERE student_id = $1 ORDER BY id",
        {std::to_string(studentId)});
    if (!qr.isOk()) return propagateError<std::vector<Enrollment>>(qr);

    std::vector<Enrollment> list;
    PGresult* res = qr.value().get();
    int rows = PQntuples(res);
    list.reserve(rows);
    for (int r = 0; r < rows; ++r) {
        list.push_back(toEnrollment(res, r));
    }
    return Result<std::vector<Enrollment>>::ok(std::move(list));
}

// 按教学任务查询选课列表（容量统计、成绩模块联调用）
Result<std::vector<Enrollment>> EnrollmentDataManager::findByTask(Id taskId) {
    auto qr = query(
        "SELECT id, student_id, task_id FROM enrollments "
        "WHERE task_id = $1 ORDER BY id",
        {std::to_string(taskId)});
    if (!qr.isOk()) return propagateError<std::vector<Enrollment>>(qr);

    std::vector<Enrollment> list;
    PGresult* res = qr.value().get();
    int rows = PQntuples(res);
    list.reserve(rows);
    for (int r = 0; r < rows; ++r) {
        list.push_back(toEnrollment(res, r));
    }
    return Result<std::vector<Enrollment>>::ok(std::move(list));
}

// 查询某学生已选课程对应的全部排课时段（供时间冲突校验）
Result<std::vector<TimeSlot>> EnrollmentDataManager::findScheduleSlotsByStudent(Id studentId) {
    auto qr = query(
        "SELECT s.day_of_week, s.start_section, s.end_section "
        "FROM enrollments e JOIN schedules s ON s.task_id = e.task_id "
        "WHERE e.student_id = $1 "
        "ORDER BY s.day_of_week, s.start_section",
        {std::to_string(studentId)});
    if (!qr.isOk()) return propagateError<std::vector<TimeSlot>>(qr);

    std::vector<TimeSlot> slots;
    PGresult* res = qr.value().get();
    int rows = PQntuples(res);
    slots.reserve(rows);
    for (int r = 0; r < rows; ++r) {
        slots.push_back(toTimeSlot(res, r, 0, 1, 2));
    }
    return Result<std::vector<TimeSlot>>::ok(std::move(slots));
}

// 查询某教学任务的排课时段（供选课时间冲突校验）
Result<std::vector<TimeSlot>> EnrollmentDataManager::findScheduleSlotsByTask(Id taskId) {
    auto qr = query(
        "SELECT s.day_of_week, s.start_section, s.end_section "
        "FROM schedules s WHERE s.task_id = $1 "
        "ORDER BY day_of_week, start_section",
        {std::to_string(taskId)});
    if (!qr.isOk()) return propagateError<std::vector<TimeSlot>>(qr);

    std::vector<TimeSlot> slots;
    PGresult* res = qr.value().get();
    int rows = PQntuples(res);
    slots.reserve(rows);
    for (int r = 0; r < rows; ++r) {
        slots.push_back(toTimeSlot(res, r, 0, 1, 2));
    }
    return Result<std::vector<TimeSlot>>::ok(std::move(slots));
}

// 关联查询学生已选课程详情（含 enrollmentId 供成绩模块联调，含排课时段）
Result<std::vector<EnrolledCourseInfo>> EnrollmentDataManager::findEnrolledCourses(Id studentId) {
    auto qr = query(
        "SELECT e.id, e.task_id, c.id, c.code, c.title, c.credits, "
        "       t.semester, te.name, "
        "       s.day_of_week, s.start_section, s.end_section "
        "FROM enrollments e "
        "JOIN teaching_tasks t ON t.id = e.task_id "
        "JOIN courses c ON c.id = t.course_id "
        "JOIN teachers te ON te.id = t.teacher_id "
        "LEFT JOIN schedules s ON s.task_id = e.task_id "
        "WHERE e.student_id = $1 "
        "ORDER BY e.id, s.day_of_week, s.start_section",
        {std::to_string(studentId)});
    if (!qr.isOk()) return propagateError<std::vector<EnrolledCourseInfo>>(qr);

    std::vector<EnrolledCourseInfo> list;
    PGresult* res = qr.value().get();
    int rows = PQntuples(res);
    for (int r = 0; r < rows; ++r) {
        Id enrollmentId = getInt(res, r, 0);
        // 同一条选课可能因多个排课时段出现多行，按 enrollmentId 聚合
        if (list.empty() || list.back().enrollmentId != enrollmentId) {
            EnrolledCourseInfo info;
            info.enrollmentId = enrollmentId;
            info.taskId       = getInt(res, r, 1);
            info.courseId     = getInt(res, r, 2);
            info.code         = getStr(res, r, 3);
            info.title        = getStr(res, r, 4);
            info.credits      = getInt(res, r, 5);
            info.semester     = getStr(res, r, 6);
            info.teacherName  = getStr(res, r, 7);
            list.push_back(std::move(info));
        }
        // LEFT JOIN 无排课时 day_of_week 为 NULL
        if (!PQgetisnull(res, r, 8)) {
            list.back().slots.push_back(toTimeSlot(res, r, 8, 9, 10));
        }
    }
    return Result<std::vector<EnrolledCourseInfo>>::ok(std::move(list));
}

// 按 id 查询学生实体
Result<Student> EnrollmentDataManager::findStudentById(Id studentId) {
    auto qr = query(
        "SELECT id, username, name, grade FROM students WHERE id = $1",
        {std::to_string(studentId)});
    if (!qr.isOk()) return propagateError<Student>(qr);

    PGresult* res = qr.value().get();
    if (PQntuples(res) == 0) {
        return Result<Student>::fail(ErrorCode::NotFound, "学生不存在");
    }
    return Result<Student>::ok(Student(
        getInt(res, 0, 0), getStr(res, 0, 1), getStr(res, 0, 2), getInt(res, 0, 3)));
}

// 按 id 查询课程实体
Result<Course> EnrollmentDataManager::findCourseById(Id courseId) {
    auto qr = query(
        "SELECT id, code, title, credits, capacity FROM courses WHERE id = $1",
        {std::to_string(courseId)});
    if (!qr.isOk()) return propagateError<Course>(qr);

    PGresult* res = qr.value().get();
    if (PQntuples(res) == 0) {
        return Result<Course>::fail(ErrorCode::NotFound, "课程不存在");
    }
    return Result<Course>::ok(Course(
        getInt(res, 0, 0), getStr(res, 0, 1), getStr(res, 0, 2),
        getInt(res, 0, 3), getInt(res, 0, 4)));
}

// 按 id 查询教学任务实体
Result<TeachingTask> EnrollmentDataManager::findTaskById(Id taskId) {
    auto qr = query(
        "SELECT id, course_id, teacher_id, semester FROM teaching_tasks WHERE id = $1",
        {std::to_string(taskId)});
    if (!qr.isOk()) return propagateError<TeachingTask>(qr);

    PGresult* res = qr.value().get();
    if (PQntuples(res) == 0) {
        return Result<TeachingTask>::fail(ErrorCode::NotFound, "教学任务不存在");
    }
    return Result<TeachingTask>::ok(TeachingTask(
        getInt(res, 0, 0), getInt(res, 0, 1), getInt(res, 0, 2), getStr(res, 0, 3)));
}

// 判断该学生在该教学任务上是否已有「已发布」成绩（供退课校验）
Result<bool> EnrollmentDataManager::hasPublishedGrade(Id studentId, Id taskId) {
    auto qr = query(
        "SELECT EXISTS ("
        "  SELECT 1 FROM grades g JOIN enrollments e ON e.id = g.enrollment_id "
        "  WHERE e.student_id = $1 AND e.task_id = $2 AND g.published = TRUE"
        ")",
        {std::to_string(studentId), std::to_string(taskId)});
    if (!qr.isOk()) return propagateError<bool>(qr);

    PGresult* res = qr.value().get();
    return Result<bool>::ok(getStr(res, 0, 0) == "t");
}

// 插入选课记录（事务内执行；重复选课等业务校验由控制器负责）
Result<void> EnrollmentDataManager::insert(const Enrollment& enrollment) {
    return runInTransaction(*this, [&]() -> Result<void> {
        auto er = execute(
            "INSERT INTO enrollments (student_id, task_id) VALUES ($1, $2)",
            {std::to_string(enrollment.studentId()),
             std::to_string(enrollment.taskId())});
        if (!er.isOk()) return Result<void>::fail(er.code(), er.message());
        return Result<void>::ok();
    });
}

// 删除指定学生的指定选课记录（事务内执行，删除 0 行视为记录不存在）
// 同一事务先清理该选课记录下「未发布」的成绩：控制器已预检“已发布成绩禁止退课”，
// 这里用 published = FALSE 限定范围，删选课记录时仍由外键作为最后防线，已发布成绩不会被连带删除
Result<void> EnrollmentDataManager::remove(Id studentId, Id taskId) {
    return runInTransaction(*this, [&]() -> Result<void> {
        auto dg = execute(
            "DELETE FROM grades WHERE published = FALSE AND enrollment_id IN ("
            "  SELECT id FROM enrollments WHERE student_id = $1 AND task_id = $2)",
            {std::to_string(studentId), std::to_string(taskId)});
        if (!dg.isOk()) return Result<void>::fail(dg.code(), dg.message());

        auto er = execute(
            "DELETE FROM enrollments WHERE student_id = $1 AND task_id = $2",
            {std::to_string(studentId), std::to_string(taskId)});
        if (!er.isOk()) return Result<void>::fail(er.code(), er.message());
        if (er.value() == 0) {
            return Result<void>::fail(ErrorCode::NotFound, "选课记录不存在");
        }
        return Result<void>::ok();
    });
}

// 统计某教学任务的已选人数（供容量校验）
Result<int> EnrollmentDataManager::countByTask(Id taskId) {
    auto qr = query(
        "SELECT COUNT(*) FROM enrollments WHERE task_id = $1",
        {std::to_string(taskId)});
    if (!qr.isOk()) return propagateError<int>(qr);
    return Result<int>::ok(getInt(qr.value().get(), 0, 0));
}

} // namespace css
