#pragma once

#include "common/Result.h"
#include "common/Types.h"
#include "data/GradeDataManager.h"
#include <string>

namespace css {

// 成绩应用逻辑控制器：编排成绩录入/评定、发布、查询用例
// 负责人：唐吴汗
class GradeController {
public:
    explicit GradeController(GradeDataManager& dm) : dm_(dm) {}

    // 教师录入或重新评定某条选课记录的成绩（未发布可改，已发布锁定）
    Result<void> inputGrade(Id enrollmentId, double score);

    // 教师发布某教学任务下全部未发布的成绩
    Result<void> publishGrades(Id taskId);

    // 教师查询某教学任务下全部选课记录的成绩单（含未录入/未发布/已发布状态）
    Result<std::string> queryGrades(Id taskId);

private:
    GradeDataManager& dm_;
};

} // namespace css
