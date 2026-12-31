#pragma once

#include "DataManagerBase.h"
#include "domain/Grade.h"
#include <optional>
#include <string>
#include <vector>

namespace css {

// 成绩明细（查询读模型）：教学任务下每条选课记录对应的成绩
//   grade 为空表示该选课记录尚未录入成绩
struct GradeDetail {
    Id enrollmentId = 0;
    std::string studentUsername;
    std::string studentName;
    std::optional<Grade> grade;
};

// 成绩数据代管者：负责 grades 表的持久化
// 负责人：唐吴汗
class GradeDataManager : public DataManagerBase {
public:
    explicit GradeDataManager(DbConnectionPtr connection)
        : DataManagerBase(std::move(connection)) {}

    // 选课记录是否存在（录入成绩前的前置校验）
    Result<bool> enrollmentExists(Id enrollmentId);

    // 按选课记录查询成绩；未录入时返回 nullopt
    Result<std::optional<Grade>> findByEnrollment(Id enrollmentId);

    // 录入或重新评定成绩；已发布的成绩不会被覆盖（影响 0 行时返回 Conflict）
    Result<void> upsert(const Grade& grade);

    // 查询教学任务下已录入的成绩
    Result<std::vector<Grade>> findByTask(Id taskId);

    // 查询教学任务下全部选课记录的成绩明细（含未录入），按学号排序
    Result<std::vector<GradeDetail>> findDetailsByTask(Id taskId);

    // 发布教学任务下所有未发布的成绩
    Result<void> publishByTask(Id taskId);
};

} // namespace css
