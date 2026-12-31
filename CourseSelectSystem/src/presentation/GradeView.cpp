#include "GradeView.h"
#include "common/Utils.h"
#include <iostream>

namespace css {

std::vector<MenuItem> GradeView::menuItems() {
    return {
        {"1", "录入成绩", [this] { onInputGrade(); }},
        {"2", "发布成绩", [this] { onPublishGrades(); }},
        {"3", "查询成绩", [this] { onQueryGrades(); }}
    };
}

void GradeView::onInputGrade() {
    std::cout << "选课记录编号: ";
    int enrollmentId = 0;
    if (!readInt(enrollmentId)) { std::cout << "输入无效\n"; return; }
    std::cout << "分数(0~100，已发布成绩不可修改): ";
    double score = 0.0;
    std::string line = readLineTrimmed();
    try {
        std::size_t pos = 0;
        score = std::stod(line, &pos);
        if (pos != line.size()) { std::cout << "输入无效\n"; return; }
    } catch (...) {
        std::cout << "输入无效\n";
        return;
    }
    auto r = controller_.inputGrade(enrollmentId, score);
    std::cout << (r.isOk() ? "录入成功\n" : "录入失败: " + r.message() + "\n");
}

void GradeView::onPublishGrades() {
    std::cout << "教学任务编号: ";
    int taskId = 0;
    if (!readInt(taskId)) { std::cout << "输入无效\n"; return; }
    auto r = controller_.publishGrades(taskId);
    std::cout << (r.isOk() ? "发布成功\n" : "发布失败: " + r.message() + "\n");
}

void GradeView::onQueryGrades() {
    std::cout << "教学任务编号: ";
    int taskId = 0;
    if (!readInt(taskId)) { std::cout << "输入无效\n"; return; }
    auto r = controller_.queryGrades(taskId);
    if (r.isOk()) std::cout << r.value() << "\n";
    else std::cout << "查询失败: " << r.message() << "\n";
}

} // namespace css
