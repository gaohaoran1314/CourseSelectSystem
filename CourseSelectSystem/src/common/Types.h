#pragma once

#include <string>
#include <vector>

namespace css {

// 用户角色：学生、教师、教学秘书
enum class Role {
    Student,
    Teacher,
    Secretary
};

inline std::string roleToString(Role role) {
    switch (role) {
        case Role::Student:   return "学生";
        case Role::Teacher:   return "教师";
        case Role::Secretary: return "教学秘书";
    }
    return "未知";
}

// 统一错误码：各层返回 Result<T> 时使用
enum class ErrorCode {
    Ok = 0,
    InvalidInput,      // 输入校验失败
    NotFound,          // 目标不存在
    Conflict,          // 业务冲突（重复选课、时段冲突等）
    Unauthorized,      // 权限不足
    DbError,           // 数据库访问失败
    NotImplemented     // 业务模块尚未实现（占位）
};

inline std::string errorCodeToString(ErrorCode code) {
    switch (code) {
        case ErrorCode::Ok:            return "成功";
        case ErrorCode::InvalidInput:  return "输入无效";
        case ErrorCode::NotFound:      return "记录不存在";
        case ErrorCode::Conflict:      return "业务冲突";
        case ErrorCode::Unauthorized:  return "权限不足";
        case ErrorCode::DbError:       return "数据库错误";
        case ErrorCode::NotImplemented:return "功能待实现";
    }
    return "未知错误";
}

// 领域对象标识类型
using Id = int;

struct TimeSlot {
    int dayOfWeek = 1;   // 1=周一 ... 7=周日
    int startSection = 1;// 起始节次
    int endSection = 2;  // 结束节次

    // 判断两个时段是否重叠
    bool overlaps(const TimeSlot& other) const;
    // 校验星期、节次范围是否合法
    bool isValid() const;
    std::string toString() const;
};

} // namespace css
