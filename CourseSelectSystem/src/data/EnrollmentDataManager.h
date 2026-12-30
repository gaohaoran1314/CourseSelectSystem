#pragma once

#include "DataManagerBase.h"
#include "domain/Enrollment.h"
#include <vector>

namespace css {

// 学生修课数据代管者：负责 enrollments 表的持久化
// 负责人：高浩然
class EnrollmentDataManager : public DataManagerBase {
public:
    explicit EnrollmentDataManager(DbConnectionPtr connection)
        : DataManagerBase(std::move(connection)) {}

    Result<std::vector<Enrollment>> findByStudent(Id studentId);
    Result<void> insert(const Enrollment& enrollment);
    Result<void> remove(Id studentId, Id taskId);
    Result<int> countByTask(Id taskId);
};

} // namespace css
