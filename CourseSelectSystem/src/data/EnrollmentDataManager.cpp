#include "EnrollmentDataManager.h"

namespace css {

// TODO(高浩然): 实现下列 SQL 与实体映射，业务规则（容量/学分/重复/时间冲突）放在领域层或控制器
Result<std::vector<Enrollment>> EnrollmentDataManager::findByStudent(Id /*studentId*/) {
    return Result<std::vector<Enrollment>>::fail(ErrorCode::NotImplemented, "findByStudent 待实现");
}

Result<void> EnrollmentDataManager::insert(const Enrollment& /*enrollment*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "insert 待实现");
}

Result<void> EnrollmentDataManager::remove(Id /*studentId*/, Id /*taskId*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "remove 待实现");
}

Result<int> EnrollmentDataManager::countByTask(Id /*taskId*/) {
    return Result<int>::fail(ErrorCode::NotImplemented, "countByTask 待实现");
}

} // namespace css
