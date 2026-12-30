#pragma once

#include "TerminalApp.h"
#include "application/GradeController.h"
#include <vector>

namespace css {

// 评课终端视图：只调用控制器
// 负责人：唐吴汗
class GradeView {
public:
    explicit GradeView(GradeController& controller) : controller_(controller) {}

    std::vector<MenuItem> menuItems();

private:
    void onInputGrade();
    void onPublishGrades();
    void onQueryGrades();

    GradeController& controller_;
};

} // namespace css
