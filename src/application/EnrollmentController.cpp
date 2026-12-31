#include "EnrollmentController.h"

namespace css {

// TODO(高浩然): 通过 dm_ 与领域实体编排业务，校验容量/学分/重复选课/时间冲突
Result<void> EnrollmentController::selectCourse(Id /*studentId*/, Id /*taskId*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "selectCourse 待实现");
}

Result<void> EnrollmentController::dropCourse(Id /*studentId*/, Id /*taskId*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "dropCourse 待实现");
}

Result<std::string> EnrollmentController::listMyCourses(Id /*studentId*/) {
    return Result<std::string>::fail(ErrorCode::NotImplemented, "listMyCourses 待实现");
}

} // namespace css
