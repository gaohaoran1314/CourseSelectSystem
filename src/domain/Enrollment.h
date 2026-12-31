#pragma once

#include "common/Types.h"

namespace css {

// 选课记录实体：学生与教学任务的关联，含选课业务规则
class Enrollment {
public:
    Enrollment(Id id, Id studentId, Id taskId)
        : id_(id), studentId_(studentId), taskId_(taskId) {}

    Id id() const { return id_; }
    Id studentId() const { return studentId_; }
    Id taskId() const { return taskId_; }

private:
    Id id_;
    Id studentId_;
    Id taskId_;
};

} // namespace css
