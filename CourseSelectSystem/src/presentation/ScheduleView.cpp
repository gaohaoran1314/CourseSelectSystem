#include "ScheduleView.h"
#include "common/Utils.h"
#include <iostream>

namespace css {

std::vector<MenuItem> ScheduleView::menuItems() {
    return {
        {"1", "安排教学任务", [this] { onArrangeTask(); }},
        {"2", "调整排课", [this] { onAdjustSchedule(); }},
        {"3", "查看课表", [this] { onListSchedule(); }}
    };
}

void ScheduleView::onArrangeTask() {
    std::cout << "教学任务编号: ";
    int taskId = 0;
    if (!readInt(taskId)) { std::cout << "输入无效\n"; return; }
    std::cout << "星期(1-7): ";
    int day = 0;
    if (!readInt(day)) { std::cout << "输入无效\n"; return; }
    std::cout << "起始节次: ";
    int start = 0;
    if (!readInt(start)) { std::cout << "输入无效\n"; return; }
    std::cout << "结束节次: ";
    int end = 0;
    if (!readInt(end)) { std::cout << "输入无效\n"; return; }
    std::cout << "教室: ";
    std::string room = readLineTrimmed();
    auto r = controller_.arrangeTask(taskId, TimeSlot{day, start, end}, room);
    std::cout << (r.isOk() ? "排课成功\n" : "排课失败: " + r.message() + "\n");
}

void ScheduleView::onAdjustSchedule() {
    std::cout << "排课编号: ";
    int id = 0;
    if (!readInt(id)) { std::cout << "输入无效\n"; return; }
    std::cout << "星期(1-7): ";
    int day = 0;
    if (!readInt(day)) { std::cout << "输入无效\n"; return; }
    std::cout << "起始节次: ";
    int start = 0;
    if (!readInt(start)) { std::cout << "输入无效\n"; return; }
    std::cout << "结束节次: ";
    int end = 0;
    if (!readInt(end)) { std::cout << "输入无效\n"; return; }
    std::cout << "教室: ";
    std::string room = readLineTrimmed();
    auto r = controller_.adjustSchedule(id, TimeSlot{day, start, end}, room);
    std::cout << (r.isOk() ? "调整成功\n" : "调整失败: " + r.message() + "\n");
}

void ScheduleView::onListSchedule() {
    auto r = controller_.listSchedule();
    if (r.isOk()) std::cout << r.value() << "\n";
    else std::cout << "查询失败: " << r.message() << "\n";
}

} // namespace css
