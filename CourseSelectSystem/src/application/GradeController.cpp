#include "GradeController.h"
#include "domain/Grade.h"
#include <iomanip>
#include <sstream>
#include <vector>

namespace css {

namespace {

// 终端显示宽度：ASCII 占 1 列，中文等宽字符占 2 列，UTF-8 续字节不计
std::size_t displayWidth(const std::string& text) {
    std::size_t width = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) == 0x80) continue;
        width += (c < 0x80) ? 1 : 2;
    }
    return width;
}

// 按显示宽度左对齐补空格，并追加 2 列间隔，保证中文列对齐
std::string padRight(const std::string& text, std::size_t width) {
    std::size_t w = displayWidth(text);
    if (w >= width) return text + "  ";
    return text + std::string(width - w + 2, ' ');
}

std::string formatFixed(double value, int precision) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
}

} // namespace

Result<void> GradeController::inputGrade(Id enrollmentId, double score) {
    // 1. 领域规则：校验分数合法性（0~100，同时拦截 NaN）
    auto created = Grade::create(0, enrollmentId, score);
    if (!created.isOk()) {
        return Result<void>::fail(created.code(), created.message());
    }

    // 2. 前置校验：选课记录必须存在
    auto exists = dm_.enrollmentExists(enrollmentId);
    if (!exists.isOk()) {
        return Result<void>::fail(exists.code(), exists.message());
    }
    if (!exists.value()) {
        return Result<void>::fail(ErrorCode::NotFound,
            "选课记录不存在: " + std::to_string(enrollmentId));
    }

    // 3. 已有成绩：按“重新评定”处理，由领域实体判定是否允许修改
    auto existing = dm_.findByEnrollment(enrollmentId);
    if (!existing.isOk()) {
        return Result<void>::fail(existing.code(), existing.message());
    }
    if (existing.value()) {
        Grade grade = *existing.value();
        auto updated = grade.updateScore(score);   // 已发布成绩会被拒绝
        if (!updated.isOk()) {
            return updated;
        }
        return dm_.upsert(grade);
    }

    // 4. 首次录入：持久化为未发布成绩
    return dm_.upsert(created.value());
}

Result<void> GradeController::publishGrades(Id taskId) {
    auto grades = dm_.findByTask(taskId);
    if (!grades.isOk()) {
        return Result<void>::fail(grades.code(), grades.message());
    }
    if (grades.value().empty()) {
        return Result<void>::fail(ErrorCode::NotFound,
            "教学任务 " + std::to_string(taskId) + " 下暂无成绩记录，无法发布");
    }

    bool hasUnpublished = false;
    for (const auto& grade : grades.value()) {
        if (!grade.published()) {
            hasUnpublished = true;
            break;
        }
    }
    if (!hasUnpublished) {
        return Result<void>::fail(ErrorCode::Conflict,
            "教学任务 " + std::to_string(taskId) + " 的成绩已全部发布，无需重复发布");
    }

    return dm_.publishByTask(taskId);
}

Result<std::string> GradeController::queryGrades(Id taskId) {
    auto detailsResult = dm_.findDetailsByTask(taskId);
    if (!detailsResult.isOk()) {
        return Result<std::string>::fail(detailsResult.code(), detailsResult.message());
    }
    const auto& details = detailsResult.value();
    if (details.empty()) {
        return Result<std::string>::fail(ErrorCode::NotFound,
            "教学任务 " + std::to_string(taskId) + " 下暂无选课记录");
    }

    const std::size_t widths[] = {8, 12, 8, 8, 6, 8, 8};
    auto row = [&widths](const std::vector<std::string>& cells) {
        std::string line;
        for (std::size_t i = 0; i < cells.size() && i < 7; ++i) {
            line += padRight(cells[i], widths[i]);
        }
        return line;
    };

    int graded = 0;
    int published = 0;
    int passed = 0;
    double scoreSum = 0.0;
    double pointSum = 0.0;

    std::ostringstream oss;
    oss << "教学任务 " << taskId << " 成绩单（选课 " << details.size() << " 人）\n";
    oss << row({"选课编号", "学号", "姓名", "成绩", "绩点", "等级", "状态"}) << "\n";
    oss << std::string(72, '-') << "\n";

    for (const auto& detail : details) {
        if (!detail.grade) {
            oss << row({std::to_string(detail.enrollmentId), detail.studentUsername,
                        detail.studentName, "--", "--", "--", "未录入"}) << "\n";
            continue;
        }
        const Grade& grade = *detail.grade;
        ++graded;
        if (grade.published()) ++published;
        if (grade.isPassed()) ++passed;
        scoreSum += grade.score();
        pointSum += grade.gradePoint();
        oss << row({std::to_string(detail.enrollmentId), detail.studentUsername,
                    detail.studentName,
                    formatFixed(grade.score(), 2),
                    formatFixed(grade.gradePoint(), 1),
                    grade.gradeLevel(),
                    grade.published() ? "已发布" : "未发布"}) << "\n";
    }

    oss << std::string(72, '-') << "\n";
    oss << "统计：已录入 " << graded << "/" << details.size()
        << "，已发布 " << published;
    if (graded > 0) {
        oss << "，平均分 " << formatFixed(scoreSum / graded, 2)
            << "，平均绩点 " << formatFixed(pointSum / graded, 1)
            << "，及格 " << passed << " 人";
    } else {
        oss << "，暂无成绩可统计";
    }
    oss << "\n";

    return Result<std::string>::ok(oss.str());
}

} // namespace css
