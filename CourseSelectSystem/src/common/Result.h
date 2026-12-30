#pragma once

#include "Types.h"
#include <optional>
#include <string>
#include <utility>

namespace css {

// 统一返回类型：承载成功值或错误码 + 消息，供各层向上传递，不在底层直接打印
// 使用 std::optional 延迟构造，领域实体无需提供默认构造函数
template <typename T>
class Result {
public:
    static Result ok(T value) {
        Result r;
        r.code_ = ErrorCode::Ok;
        r.value_ = std::move(value);
        return r;
    }

    static Result fail(ErrorCode code, std::string message = "") {
        Result r;
        r.code_ = code;
        r.message_ = message.empty() ? errorCodeToString(code) : std::move(message);
        return r;
    }

    bool isOk() const { return code_ == ErrorCode::Ok; }
    ErrorCode code() const { return code_; }
    const std::string& message() const { return message_; }

    const T& value() const { return *value_; }
    T& value() { return *value_; }

private:
    ErrorCode code_ = ErrorCode::Ok;
    std::string message_;
    std::optional<T> value_;
};

// 无返回值特化
template <>
class Result<void> {
public:
    static Result ok() {
        Result r;
        r.code_ = ErrorCode::Ok;
        return r;
    }
    static Result fail(ErrorCode code, std::string message = "") {
        Result r;
        r.code_ = code;
        r.message_ = message.empty() ? errorCodeToString(code) : std::move(message);
        return r;
    }
    bool isOk() const { return code_ == ErrorCode::Ok; }
    ErrorCode code() const { return code_; }
    const std::string& message() const { return message_; }

private:
    ErrorCode code_ = ErrorCode::Ok;
    std::string message_;
};

} // namespace css
