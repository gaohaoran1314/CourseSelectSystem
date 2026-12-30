#pragma once

#include <libpq-fe.h>
#include <memory>
#include <string>

namespace css {

// RAII 封装 PostgreSQL 连接；优先读取环境变量，未提供时使用默认值
//   PGHOST / PGPORT / PGUSER / PGPASSWORD / PGDATABASE
class DbConnection {
public:
    DbConnection();
    explicit DbConnection(const std::string& connInfo);
    ~DbConnection();

    DbConnection(const DbConnection&) = delete;
    DbConnection& operator=(const DbConnection&) = delete;

    bool connect();
    bool isConnected() const;
    PGconn* handle() const;
    const std::string& lastError() const;

private:
    std::string connInfo_;
    PGconn* conn_ = nullptr;
    std::string lastError_;
};

using DbConnectionPtr = std::shared_ptr<DbConnection>;

} // namespace css
