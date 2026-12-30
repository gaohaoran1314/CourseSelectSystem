#include "DataManagerBase.h"
#include <cstdlib>
#include <utility>

namespace css {

DataManagerBase::DataManagerBase(DbConnectionPtr connection)
    : connection_(std::move(connection)) {}

Result<void> DataManagerBase::ensureConnected() {
    if (!connection_ || !connection_->connect()) {
        return Result<void>::fail(ErrorCode::DbError,
            connection_ ? connection_->lastError() : "数据库连接对象为空");
    }
    return Result<void>::ok();
}

std::vector<const char*> DataManagerBase::toParamPtrs(const std::vector<std::string>& params) {
    std::vector<const char*> ptrs;
    ptrs.reserve(params.size());
    for (const auto& p : params) ptrs.push_back(p.c_str());
    return ptrs;
}

Result<int> DataManagerBase::execute(const std::string& sql,
                                     const std::vector<std::string>& params) {
    auto connResult = ensureConnected();
    if (!connResult.isOk()) {
        return Result<int>::fail(connResult.code(), connResult.message());
    }
    auto ptrs = toParamPtrs(params);
    PgResultPtr res(PQexecParams(connection_->handle(), sql.c_str(),
                                 static_cast<int>(params.size()), nullptr,
                                 ptrs.empty() ? nullptr : ptrs.data(),
                                 nullptr, nullptr, 0));
    if (!res || PQresultStatus(res.get()) != PGRES_COMMAND_OK) {
        std::string msg = res ? PQresultErrorMessage(res.get()) : "PQexecParams 返回空";
        return Result<int>::fail(ErrorCode::DbError, msg);
    }
    return Result<int>::ok(std::atoi(PQcmdTuples(res.get())));
}

Result<PgResultPtr> DataManagerBase::query(const std::string& sql,
                                           const std::vector<std::string>& params) {
    auto connResult = ensureConnected();
    if (!connResult.isOk()) {
        return Result<PgResultPtr>::fail(connResult.code(), connResult.message());
    }
    auto ptrs = toParamPtrs(params);
    PgResultPtr res(PQexecParams(connection_->handle(), sql.c_str(),
                                 static_cast<int>(params.size()), nullptr,
                                 ptrs.empty() ? nullptr : ptrs.data(),
                                 nullptr, nullptr, 0));
    if (!res || PQresultStatus(res.get()) != PGRES_TUPLES_OK) {
        std::string msg = res ? PQresultErrorMessage(res.get()) : "PQexecParams 返回空";
        return Result<PgResultPtr>::fail(ErrorCode::DbError, msg);
    }
    return Result<PgResultPtr>::ok(std::move(res));
}

Result<void> DataManagerBase::beginTransaction() {
    auto connResult = ensureConnected();
    if (!connResult.isOk()) return connResult;
    PgResultPtr res(PQexec(connection_->handle(), "BEGIN"));
    if (!res || PQresultStatus(res.get()) != PGRES_COMMAND_OK) {
        return Result<void>::fail(ErrorCode::DbError,
            res ? PQresultErrorMessage(res.get()) : "BEGIN 失败");
    }
    return Result<void>::ok();
}

Result<void> DataManagerBase::commitTransaction() {
    PgResultPtr res(PQexec(connection_->handle(), "COMMIT"));
    if (!res || PQresultStatus(res.get()) != PGRES_COMMAND_OK) {
        return Result<void>::fail(ErrorCode::DbError,
            res ? PQresultErrorMessage(res.get()) : "COMMIT 失败");
    }
    return Result<void>::ok();
}

Result<void> DataManagerBase::rollbackTransaction() {
    PgResultPtr res(PQexec(connection_->handle(), "ROLLBACK"));
    if (!res || PQresultStatus(res.get()) != PGRES_COMMAND_OK) {
        return Result<void>::fail(ErrorCode::DbError,
            res ? PQresultErrorMessage(res.get()) : "ROLLBACK 失败");
    }
    return Result<void>::ok();
}

} // namespace css
