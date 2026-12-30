#pragma once

#include "common/Result.h"
#include "common/Types.h"

namespace css {

// 成绩实体：封装分数合法性与绩点换算业务规则
class Grade {
public:
    Grade(Id id, Id enrollmentId, double score, bool published = false)
        : id_(id), enrollmentId_(enrollmentId), score_(score), published_(published) {}

    // 业务规则：成绩必须在 0~100 之间
    static Result<Grade> create(Id id, Id enrollmentId, double score) {
        if (score < 0.0 || score > 100.0) {
            return Result<Grade>::fail(ErrorCode::InvalidInput, "成绩必须在 0~100 之间");
        }
        return Result<Grade>::ok(Grade(id, enrollmentId, score));
    }

    Id id() const { return id_; }
    Id enrollmentId() const { return enrollmentId_; }
    double score() const { return score_; }
    bool published() const { return published_; }
    void publish() { published_ = true; }

    // 业务规则：绩点换算（4.0 制）
    double gradePoint() const {
        if (score_ >= 90) return 4.0;
        if (score_ >= 85) return 3.7;
        if (score_ >= 80) return 3.3;
        if (score_ >= 75) return 3.0;
        if (score_ >= 70) return 2.7;
        if (score_ >= 65) return 2.3;
        if (score_ >= 60) return 2.0;
        return 0.0;
    }

private:
    Id id_;
    Id enrollmentId_;
    double score_;
    bool published_;
};

} // namespace css
