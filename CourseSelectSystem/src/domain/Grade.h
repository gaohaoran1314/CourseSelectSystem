#pragma once

#include "common/Result.h"
#include "common/Types.h"
#include <string>

namespace css {

// 成绩实体：封装分数合法性、绩点/等级换算与发布状态等业务规则
// 负责人：唐吴汗
class Grade {
public:
    Grade(Id id, Id enrollmentId, double score, bool published = false)
        : id_(id), enrollmentId_(enrollmentId), score_(score), published_(published) {}

    // 业务规则：成绩必须在 0~100 之间（取反写法可同时拦截 NaN）
    static Result<void> validateScore(double score) {
        if (!(score >= 0.0 && score <= 100.0)) {
            return Result<void>::fail(ErrorCode::InvalidInput, "成绩必须在 0~100 之间");
        }
        return Result<void>::ok();
    }

    // 工厂方法：校验分数合法性后创建一条未发布的成绩
    static Result<Grade> create(Id id, Id enrollmentId, double score) {
        auto valid = validateScore(score);
        if (!valid.isOk()) {
            return Result<Grade>::fail(valid.code(), valid.message());
        }
        return Result<Grade>::ok(Grade(id, enrollmentId, score));
    }

    Id id() const { return id_; }
    Id enrollmentId() const { return enrollmentId_; }
    double score() const { return score_; }
    bool published() const { return published_; }

    // 业务规则：已发布的成绩锁定，不允许再修改；未发布时可按合法分数重新评定
    Result<void> updateScore(double newScore) {
        if (published_) {
            return Result<void>::fail(ErrorCode::Conflict, "成绩已发布，不可修改");
        }
        auto valid = validateScore(newScore);
        if (!valid.isOk()) {
            return valid;
        }
        score_ = newScore;
        return Result<void>::ok();
    }

    // 业务规则：发布状态只能由“未发布”变为“已发布”，重复发布视为状态冲突
    Result<void> publish() {
        if (published_) {
            return Result<void>::fail(ErrorCode::Conflict, "成绩已发布，请勿重复发布");
        }
        published_ = true;
        return Result<void>::ok();
    }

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

    // 业务规则：等级换算（五级制：优秀/良好/中等/及格/不及格）
    std::string gradeLevel() const {
        if (score_ >= 90) return "优秀";
        if (score_ >= 80) return "良好";
        if (score_ >= 70) return "中等";
        if (score_ >= 60) return "及格";
        return "不及格";
    }

    // 业务规则：60 分及以上为及格
    bool isPassed() const { return score_ >= 60.0; }

private:
    Id id_;
    Id enrollmentId_;
    double score_;
    bool published_;
};

} // namespace css
