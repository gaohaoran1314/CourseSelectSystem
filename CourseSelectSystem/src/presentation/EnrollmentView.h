#pragma once

#include "TerminalApp.h"
#include "application/EnrollmentController.h"
#include <vector>

namespace css {

// 学生修课终端视图：只调用控制器，不直接接触数据库
// 负责人：高浩然
class EnrollmentView {
public:
    explicit EnrollmentView(EnrollmentController& controller) : controller_(controller) {}

    std::vector<MenuItem> menuItems();

private:
    void onSelectCourse();
    void onDropCourse();
    void onListMyCourses();

    EnrollmentController& controller_;
};

} // namespace css
