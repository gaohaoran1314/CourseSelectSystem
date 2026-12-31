#include "ScheduleView.h"
#include "common/Utils.h"
#include <iostream>

namespace css {

namespace {

// 读取并校验上课时段，减少排课和调课两处重复输入代码
bool readTimeSlot(TimeSlot& out) {
    std::cout << "星期(1-7): ";
    int day = 0;
    if (!readInt(day)) { std::cout << "输入无效\n"; return false; }
    std::cout << "起始节次(1-12): ";
    int start = 0;
    if (!readInt(start)) { std::cout << "输入无效\n"; return false; }
    std::cout << "结束节次(1-12): ";
    int end = 0;
    if (!readInt(end)) { std::cout << "输入无效\n"; return false; }

    TimeSlot slot{day, start, end};
    if (!slot.isValid()) {
        std::cout << "星期或节次超出范围，或结束节次早于起始节次\n";
        return false;
    }
    out = slot;
    return true;
}

} // namespace

std::vector<MenuItem> ScheduleView::menuItems() {
    return {
        {"1", "安排教学任务", [this] { onArrangeTask(); }},
        {"2", "调整排课", [this] { onAdjustSchedule(); }},
        {"3", "查看课表", [this] { onListSchedule(); }},
        {"4", "取消排课", [this] { onCancelSchedule(); }}
    };
}

void ScheduleView::onArrangeTask() {
    auto tasks = controller_.listTasks();
    if (tasks.isOk()) std::cout << "可选教学任务:\n" << tasks.value();
    else std::cout << "任务列表获取失败: " << tasks.message() << "\n";

    std::cout << "教学任务编号: ";
    int taskId = 0;
    if (!readInt(taskId)) { std::cout << "输入无效\n"; return; }

    TimeSlot slot;
    if (!readTimeSlot(slot)) return;

    std::cout << "教室: ";
    std::string room = readLineTrimmed();

    auto r = controller_.arrangeTask(taskId, slot, room);
    std::cout << (r.isOk() ? "排课成功\n" : "排课失败: " + r.message() + "\n");
}

void ScheduleView::onAdjustSchedule() {
    auto table = controller_.listSchedule();
    if (table.isOk()) std::cout << table.value();
    else std::cout << "课表获取失败: " << table.message() << "\n";

    std::cout << "要调整的排课编号: ";
    int id = 0;
    if (!readInt(id)) { std::cout << "输入无效\n"; return; }

    TimeSlot slot;
    if (!readTimeSlot(slot)) return;

    std::cout << "教室: ";
    std::string room = readLineTrimmed();

    auto r = controller_.adjustSchedule(id, slot, room);
    std::cout << (r.isOk() ? "调整成功\n" : "调整失败: " + r.message() + "\n");
}

void ScheduleView::onCancelSchedule() {
    auto table = controller_.listSchedule();
    if (table.isOk()) std::cout << table.value();
    else std::cout << "课表获取失败: " << table.message() << "\n";

    std::cout << "要取消的排课编号: ";
    int id = 0;
    if (!readInt(id)) { std::cout << "输入无效\n"; return; }

    auto r = controller_.cancelSchedule(id);
    std::cout << (r.isOk() ? "取消成功\n" : "取消失败: " + r.message() + "\n");
}

void ScheduleView::onListSchedule() {
    auto r = controller_.listSchedule();
    if (r.isOk()) std::cout << r.value() << "\n";
    else std::cout << "查询失败: " << r.message() << "\n";
}

} // namespace css
