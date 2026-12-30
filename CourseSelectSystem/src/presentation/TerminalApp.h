#pragma once

#include "common/Result.h"
#include <functional>
#include <string>
#include <vector>

namespace css {

// 菜单项：key 为输入编号，label 为显示文本，handler 为触发动作
struct MenuItem {
    std::string key;
    std::string label;
    std::function<void()> handler;
};

// 表现层公共框架：终端主菜单调度器
//   各业务 View（EnrollmentView / ScheduleView / GradeView）实现自己的菜单，
//   由 main.cpp 装配注册进来，业务模块不直接依赖数据库
class TerminalApp {
public:
    void registerModule(const std::string& moduleName, std::vector<MenuItem> items);
    int run();

private:
    void showMainMenu() const;
    void showModuleMenu(std::size_t index) const;

    struct Module {
        std::string name;
        std::vector<MenuItem> items;
    };
    std::vector<Module> modules_;
};

} // namespace css
