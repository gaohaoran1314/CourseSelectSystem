#include "DbConnection.h"
#include <cstdlib>

namespace css {

namespace {
std::string envOr(const char* key, const char* fallback) {
    const char* v = std::getenv(key);
    return (v && *v) ? std::string(v) : std::string(fallback);
}
} // namespace

DbConnection::DbConnection()
    : connInfo_("host=" + envOr("PGHOST", "127.0.0.1") +
                " port=" + envOr("PGPORT", "5432") +
                " user=" + envOr("PGUSER", "postgres") +
                " password=" + envOr("PGPASSWORD", "postgres") +
                " dbname=" + envOr("PGDATABASE", "course_select")) {}

DbConnection::DbConnection(const std::string& connInfo) : connInfo_(connInfo) {}

DbConnection::~DbConnection() {
    if (conn_) {
        PQfinish(conn_);
        conn_ = nullptr;
    }
}

bool DbConnection::connect() {
    if (conn_ && PQstatus(conn_) == CONNECTION_OK) return true;
    if (conn_) {
        PQfinish(conn_);
        conn_ = nullptr;
    }
    conn_ = PQconnectdb(connInfo_.c_str());
    if (!conn_ || PQstatus(conn_) != CONNECTION_OK) {
        lastError_ = conn_ ? PQerrorMessage(conn_) : "PQconnectdb returned null";
        if (conn_) {
            PQfinish(conn_);
            conn_ = nullptr;
        }
        return false;
    }
    lastError_.clear();
    return true;
}

bool DbConnection::isConnected() const {
    return conn_ && PQstatus(conn_) == CONNECTION_OK;
}

PGconn* DbConnection::handle() const { return conn_; }

const std::string& DbConnection::lastError() const { return lastError_; }

} // namespace css
