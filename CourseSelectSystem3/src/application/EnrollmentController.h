#pragma once

#include "common/Result.h"
#include "common/Types.h"
#include "data/EnrollmentDataManager.h"
#include <string>

namespace css {

// 学生修课应用逻辑控制器：编排选课、退课、课表查询用例
// 负责人：高浩然
class EnrollmentController {
public:
    explicit EnrollmentController(EnrollmentDataManager& dm) : dm_(dm) {}

    Result<void> selectCourse(Id studentId, Id taskId);
    Result<void> dropCourse(Id studentId, Id taskId);
    Result<std::string> listMyCourses(Id studentId);

private:
    EnrollmentDataManager& dm_;
};

} // namespace css
