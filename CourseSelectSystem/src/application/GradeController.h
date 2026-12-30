#pragma once

#include "common/Result.h"
#include "common/Types.h"
#include "data/GradeDataManager.h"
#include <string>

namespace css {

// 评课应用逻辑控制器：编排成绩录入、发布、查询用例
// 负责人：唐吴汗
class GradeController {
public:
    explicit GradeController(GradeDataManager& dm) : dm_(dm) {}

    Result<void> inputGrade(Id enrollmentId, double score);
    Result<void> publishGrades(Id taskId);
    Result<std::string> queryGrades(Id taskId);

private:
    GradeDataManager& dm_;
};

} // namespace css
