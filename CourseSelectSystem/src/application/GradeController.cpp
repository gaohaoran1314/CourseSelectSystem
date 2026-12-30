#include "GradeController.h"
#include "domain/Grade.h"

namespace css {

// TODO(唐吴汗): 通过 Grade::create 校验分数，再经 dm_ 持久化与发布
Result<void> GradeController::inputGrade(Id /*enrollmentId*/, double /*score*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "inputGrade 待实现");
}

Result<void> GradeController::publishGrades(Id /*taskId*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "publishGrades 待实现");
}

Result<std::string> GradeController::queryGrades(Id /*taskId*/) {
    return Result<std::string>::fail(ErrorCode::NotImplemented, "queryGrades 待实现");
}

} // namespace css
