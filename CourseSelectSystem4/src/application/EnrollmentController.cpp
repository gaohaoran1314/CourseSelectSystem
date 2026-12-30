#include "EnrollmentController.h"
#include <sstream>

namespace css {

// TODO(高浩然): 第 5 次实现，校验重复选课/容量/学分上限/时间冲突后事务内插入
Result<void> EnrollmentController::selectCourse(Id /*studentId*/, Id /*taskId*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "selectCourse 待实现");
}

// TODO(高浩然): 第 6 次实现，存在性校验与已发布成绩禁止退课后删除
Result<void> EnrollmentController::dropCourse(Id /*studentId*/, Id /*taskId*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "dropCourse 待实现");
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
