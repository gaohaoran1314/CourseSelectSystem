#pragma once

#include "DataManagerBase.h"
#include "domain/Grade.h"
#include <vector>

namespace css {

// 成绩数据代管者：负责 grades 表的持久化
// 负责人：唐吴汗
class GradeDataManager : public DataManagerBase {
public:
    explicit GradeDataManager(DbConnectionPtr connection)
        : DataManagerBase(std::move(connection)) {}

    Result<void> upsert(const Grade& grade);
    Result<std::vector<Grade>> findByTask(Id taskId);
    Result<void> publishByTask(Id taskId);
};

} // namespace css
