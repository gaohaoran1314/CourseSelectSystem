#include "GradeDataManager.h"
#include <iomanip>
#include <sstream>

namespace css {

namespace {

// 将分数格式化为两位小数再作为 SQL 参数传入，与 NUMERIC(5,2) 对齐
std::string formatScore(double score) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << score;
    return oss.str();
}

// 映射成绩实体，列顺序固定为：id, enrollment_id, score, published
Grade mapGrade(const PGresult* res, int row) {
    Id id = std::stoi(PQgetvalue(res, row, 0));
    Id enrollmentId = std::stoi(PQgetvalue(res, row, 1));
    double score = std::stod(PQgetvalue(res, row, 2));
    bool published = std::string(PQgetvalue(res, row, 3)) == "t";
    return Grade(id, enrollmentId, score, published);
}

} // namespace

Result<bool> GradeDataManager::enrollmentExists(Id enrollmentId) {
    auto res = query("SELECT 1 FROM enrollments WHERE id = $1",
                     {std::to_string(enrollmentId)});
    if (!res.isOk()) {
        return Result<bool>::fail(res.code(), res.message());
    }
    return Result<bool>::ok(PQntuples(res.value().get()) > 0);
}

Result<std::optional<Grade>> GradeDataManager::findByEnrollment(Id enrollmentId) {
    auto res = query(
        "SELECT id, enrollment_id, score, published "
        "FROM grades WHERE enrollment_id = $1",
        {std::to_string(enrollmentId)});
    if (!res.isOk()) {
        return Result<std::optional<Grade>>::fail(res.code(), res.message());
    }
    const PGresult* rows = res.value().get();
    if (PQntuples(rows) == 0) {
        return Result<std::optional<Grade>>::ok(std::nullopt);
    }
    return Result<std::optional<Grade>>::ok(std::optional<Grade>(mapGrade(rows, 0)));
}

Result<void> GradeDataManager::upsert(const Grade& grade) {
    // ON CONFLICT 保证一条选课记录只有一条成绩：首次录入走 INSERT，
    // 重新评定走 UPDATE。WHERE grades.published = FALSE 在数据库层兜底
    // “已发布成绩不可覆盖”，即使绕过控制器直接调用也不会改坏已发布成绩。
    auto res = execute(
        "INSERT INTO grades (enrollment_id, score, published) "
        "VALUES ($1, $2, $3) "
        "ON CONFLICT (enrollment_id) DO UPDATE "
        "SET score = EXCLUDED.score "
        "WHERE grades.published = FALSE",
        {std::to_string(grade.enrollmentId()),
         formatScore(grade.score()),
         grade.published() ? "true" : "false"});
    if (!res.isOk()) {
        return Result<void>::fail(res.code(), res.message());
    }
    if (res.value() == 0) {
        // 冲突行已发布，DO UPDATE 的 WHERE 条件不成立，未被更新
        return Result<void>::fail(ErrorCode::Conflict, "成绩已发布，不可修改");
    }
    return Result<void>::ok();
}

Result<std::vector<Grade>> GradeDataManager::findByTask(Id taskId) {
    auto res = query(
        "SELECT g.id, g.enrollment_id, g.score, g.published "
        "FROM grades g "
        "JOIN enrollments e ON e.id = g.enrollment_id "
        "WHERE e.task_id = $1 "
        "ORDER BY e.student_id, g.id",
        {std::to_string(taskId)});
    if (!res.isOk()) {
        return Result<std::vector<Grade>>::fail(res.code(), res.message());
    }
    std::vector<Grade> grades;
    const PGresult* rows = res.value().get();
    const int count = PQntuples(rows);
    grades.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        grades.push_back(mapGrade(rows, i));
    }
    return Result<std::vector<Grade>>::ok(std::move(grades));
}

Result<std::vector<GradeDetail>> GradeDataManager::findDetailsByTask(Id taskId) {
    // 以选课记录为主表左连接成绩：尚未录入成绩的学生也会出现在成绩单中
    auto res = query(
        "SELECT e.id, s.username, s.name, g.id, g.score, g.published "
        "FROM enrollments e "
        "JOIN students s ON s.id = e.student_id "
        "LEFT JOIN grades g ON g.enrollment_id = e.id "
        "WHERE e.task_id = $1 "
        "ORDER BY s.username, e.id",
        {std::to_string(taskId)});
    if (!res.isOk()) {
        return Result<std::vector<GradeDetail>>::fail(res.code(), res.message());
    }
    std::vector<GradeDetail> details;
    const PGresult* rows = res.value().get();
    const int count = PQntuples(rows);
    details.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        GradeDetail detail;
        detail.enrollmentId = std::stoi(PQgetvalue(rows, i, 0));
        detail.studentUsername = PQgetvalue(rows, i, 1);
        detail.studentName = PQgetvalue(rows, i, 2);
        if (!PQgetisnull(rows, i, 3)) {
            Id gradeId = std::stoi(PQgetvalue(rows, i, 3));
            double score = std::stod(PQgetvalue(rows, i, 4));
            bool published = std::string(PQgetvalue(rows, i, 5)) == "t";
            detail.grade = Grade(gradeId, detail.enrollmentId, score, published);
        }
        details.push_back(std::move(detail));
    }
    return Result<std::vector<GradeDetail>>::ok(std::move(details));
}

Result<void> GradeDataManager::publishByTask(Id taskId) {
    auto res = execute(
        "UPDATE grades g SET published = TRUE "
        "FROM enrollments e "
        "WHERE g.enrollment_id = e.id "
        "AND e.task_id = $1 "
        "AND g.published = FALSE",
        {std::to_string(taskId)});
    if (!res.isOk()) {
        return Result<void>::fail(res.code(), res.message());
    }
    return Result<void>::ok();
}

} // namespace css
