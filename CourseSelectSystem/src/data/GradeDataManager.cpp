#include "GradeDataManager.h"

namespace css {

// TODO(唐吴汗): 实现 grades 表 SQL 与实体映射
Result<void> GradeDataManager::upsert(const Grade& /*grade*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "upsert 待实现");
}

Result<std::vector<Grade>> GradeDataManager::findByTask(Id /*taskId*/) {
    return Result<std::vector<Grade>>::fail(ErrorCode::NotImplemented, "findByTask 待实现");
}

Result<void> GradeDataManager::publishByTask(Id /*taskId*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "publishByTask 待实现");
}

} // namespace css
