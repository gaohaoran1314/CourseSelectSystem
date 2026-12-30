#include "TerminalApp.h"
#include "common/Utils.h"
#include <algorithm>
#include <iostream>

namespace css {

void TerminalApp::registerModule(const std::string& moduleName, std::vector<MenuItem> items) {
    modules_.push_back(Module{moduleName, std::move(items)});
}

void TerminalApp::showMainMenu() const {
    std::cout << "\n========== 选课系统 ==========\n";
    for (std::size_t i = 0; i < modules_.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << modules_[i].name << "\n";
    }
    std::cout << "  0. 退出\n";
    std::cout << "请选择: ";
}

void TerminalApp::showModuleMenu(std::size_t index) const {
    const auto& module = modules_[index];
    std::cout << "\n---- " << module.name << " ----\n";
    for (const auto& item : module.items) {
        std::cout << "  " << item.key << ". " << item.label << "\n";
    }
    std::cout << "  0. 返回上级\n";
    std::cout << "请选择: ";
}

int TerminalApp::run() {
    if (modules_.empty()) {
        std::cerr << "未注册任何业务模块，请在 main.cpp 中装配。\n";
        return 1;
    }
    while (true) {
        showMainMenu();
        int choice = 0;
        if (!readInt(choice)) {
            std::cout << "输入无效，请输入数字。\n";
            continue;
        }
        if (choice == 0) {
            std::cout << "已退出，再见。\n";
            return 0;
        }
        if (choice < 1 || static_cast<std::size_t>(choice) > modules_.size()) {
            std::cout << "选项不存在，请重新选择。\n";
            continue;
        }
        std::size_t idx = static_cast<std::size_t>(choice - 1);
        while (true) {
            showModuleMenu(idx);
            int sub = 0;
            if (!readInt(sub)) {
                std::cout << "输入无效，请输入数字。\n";
                continue;
            }
            if (sub == 0) break;
            const auto& items = modules_[idx].items;
            auto it = std::find_if(items.begin(), items.end(), [&](const MenuItem& m) {
                return m.key == std::to_string(sub);
            });
            if (it == items.end() || !it->handler) {
                std::cout << "选项不存在，请重新选择。\n";
                continue;
            }
            it->handler();
        }
    }
}

} // namespace css
