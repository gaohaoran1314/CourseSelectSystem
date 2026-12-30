#include "EnrollmentView.h"
#include "common/Utils.h"
#include <iostream>

namespace css {

std::vector<MenuItem> EnrollmentView::menuItems() {
    return {
        {"1", "选课", [this] { onSelectCourse(); }},
        {"2", "退课", [this] { onDropCourse(); }},
        {"3", "查询已修课程", [this] { onListMyCourses(); }}
    };
}

void EnrollmentView::onSelectCourse() {
    std::cout << "学生编号: ";
    int studentId = 0;
    if (!readInt(studentId)) { std::cout << "输入无效\n"; return; }
    std::cout << "教学任务编号: ";
    int taskId = 0;
    if (!readInt(taskId)) { std::cout << "输入无效\n"; return; }
    auto r = controller_.selectCourse(studentId, taskId);
    std::cout << (r.isOk() ? "选课成功\n" : "选课失败: " + r.message() + "\n");
}

void EnrollmentView::onDropCourse() {
    std::cout << "学生编号: ";
    int studentId = 0;
    if (!readInt(studentId)) { std::cout << "输入无效\n"; return; }
    std::cout << "教学任务编号: ";
    int taskId = 0;
    if (!readInt(taskId)) { std::cout << "输入无效\n"; return; }
    auto r = controller_.dropCourse(studentId, taskId);
    std::cout << (r.isOk() ? "退课成功\n" : "退课失败: " + r.message() + "\n");
}

void EnrollmentView::onListMyCourses() {
    std::cout << "学生编号: ";
    int studentId = 0;
    if (!readInt(studentId)) { std::cout << "输入无效\n"; return; }
    auto r = controller_.listMyCourses(studentId);
    if (r.isOk()) std::cout << r.value() << "\n";
    else std::cout << "查询失败: " << r.message() << "\n";
}

} // namespace css
