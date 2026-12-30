#pragma once

#include "DbConnection.h"
#include "common/Result.h"
#include <libpq-fe.h>
#include <memory>
#include <string>
#include <vector>

namespace css {

// PGresult RAII 封装，自动释放查询结果集
struct PgResultDeleter {
    void operator()(PGresult* r) const {
        if (r) PQclear(r);
    }
};
using PgResultPtr = std::unique_ptr<PGresult, PgResultDeleter>;

// 代管者（Data Manager）公共基类：所有业务代管者继承此类
//   封装连接、参数化查询、执行与事务，隔离领域层与 libpq
//   业务代管者如 EnrollmentDataManager 只负责构造 SQL 并映射实体
class DataManagerBase {
public:
    explicit DataManagerBase(DbConnectionPtr connection);
    virtual ~DataManagerBase() = default;

    DataManagerBase(const DataManagerBase&) = delete;
    DataManagerBase& operator=(const DataManagerBase&) = delete;

    // 执行写操作（INSERT/UPDATE/DELETE），返回受影响行数
    Result<int> execute(const std::string& sql, const std::vector<std::string>& params = {});

    // 执行读操作（SELECT），返回结果集
    Result<PgResultPtr> query(const std::string& sql, const std::vector<std::string>& params = {});

    // 事务支持
    Result<void> beginTransaction();
    Result<void> commitTransaction();
    Result<void> rollbackTransaction();

protected:
    DbConnectionPtr connection_;
    Result<void> ensureConnected();
    static std::vector<const char*> toParamPtrs(const std::vector<std::string>& params);
};

} // namespace css
