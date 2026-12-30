#include "application/EnrollmentController.h"
#include "application/GradeController.h"
#include "application/ScheduleController.h"
#include "data/DbConnection.h"
#include "data/EnrollmentDataManager.h"
#include "data/GradeDataManager.h"
#include "data/ScheduleDataManager.h"
#include "presentation/EnrollmentView.h"
#include "presentation/GradeView.h"
#include "presentation/ScheduleView.h"
#include "presentation/TerminalApp.h"
#include <iostream>

// 装配层（composition root）：三人共同维护
//   依赖注入：DbConnection -> 各 DataManager -> 各 Controller -> 各 View -> TerminalApp
int main() {
    using namespace css;

    auto connection = std::make_shared<DbConnection>();
    if (!connection->connect()) {
        std::cerr << "警告：无法连接 PostgreSQL (" << connection->lastError() << ")\n"
                  << "菜单可正常浏览，但涉及数据库的功能将返回连接错误。\n"
                  << "请设置 PGHOST/PGPORT/PGUSER/PGPASSWORD/PGDATABASE 后重试。\n";
    }

    EnrollmentDataManager enrollmentDm(connection);
    ScheduleDataManager scheduleDm(connection);
    GradeDataManager gradeDm(connection);

    EnrollmentController enrollmentCtrl(enrollmentDm);
    ScheduleController scheduleCtrl(scheduleDm);
    GradeController gradeCtrl(gradeDm);

    EnrollmentView enrollmentView(enrollmentCtrl);
    ScheduleView scheduleView(scheduleCtrl);
    GradeView gradeView(gradeCtrl);

    TerminalApp app;
    app.registerModule("学生修课（高浩然）", enrollmentView.menuItems());
    app.registerModule("排课管理（李增海）", scheduleView.menuItems());
    app.registerModule("成绩评定（唐吴汗）", gradeView.menuItems());

    return app.run();
}
