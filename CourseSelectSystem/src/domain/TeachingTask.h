#pragma once

#include "common/Types.h"
#include <string>

namespace css {

// 教学任务实体：某教师在某学期承担某课程的教学任务
class TeachingTask {
public:
    TeachingTask(Id id, Id courseId, Id teacherId, std::string semester)
        : id_(id), courseId_(courseId), teacherId_(teacherId), semester_(std::move(semester)) {}

    Id id() const { return id_; }
    Id courseId() const { return courseId_; }
    Id teacherId() const { return teacherId_; }
    const std::string& semester() const { return semester_; }

private:
    Id id_;
    Id courseId_;
    Id teacherId_;
    std::string semester_;
};

} // namespace css
