#pragma once

#include "TerminalApp.h"
#include "application/ScheduleController.h"
#include <vector>

namespace css {

// 排课终端视图：只调用控制器
// 负责人：李增海
class ScheduleView {
public:
    explicit ScheduleView(ScheduleController& controller) : controller_(controller) {}

    std::vector<MenuItem> menuItems();

private:
    void onArrangeTask();
    void onAdjustSchedule();
    void onListSchedule();

    ScheduleController& controller_;
};

} // namespace css
