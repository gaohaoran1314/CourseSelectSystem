#pragma once

#include <string>

namespace css {

// 从标准输入读取一行并去除首尾空白
std::string readLineTrimmed();

// 读取正整数，失败返回 false
bool readInt(int& out);

// 去除字符串首尾空白
std::string trim(const std::string& s);

// 校验用户名：仅字母/数字/下划线，长度 1~32
bool isValidUsername(const std::string& name);

} // namespace css
