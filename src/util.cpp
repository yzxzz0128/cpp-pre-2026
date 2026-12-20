#include "equipment.h"

#include <cctype>
#include <cmath>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

// M1 骨架阶段：控制台与输入输出基础工具
void initConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
}

void pause() {
    std::cout << "\n按回车键继续...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return "";
    }
    return line;
}

int readInt(const std::string& prompt, int lo, int hi) {
    while (true) {
        std::string line = readLine(prompt);
        if (std::cin.eof()) {
            return lo;
        }
        if (line.empty()) {
            std::cout << "输入不能为空，请重新输入。\n";
            continue;
        }
        try {
            std::size_t pos = 0;
            long long value = std::stoll(line, &pos);
            if (pos == line.size() && value >= lo && value <= hi) {
                return static_cast<int>(value);
            }
        } catch (const std::exception&) {
            // 非数字输入，继续重试
        }
        std::cout << "输入无效，请输入 " << lo << " 到 " << hi << " 之间的整数。\n";
    }
}

double readDouble(const std::string& prompt, double lo) {
    while (true) {
        std::string line = trim(readLine(prompt));
        if (std::cin.eof()) {
            return lo;
        }
        if (line.empty()) {
            std::cout << "输入不能为空，请重新输入。\n";
            continue;
        }
        try {
            std::size_t pos = 0;
            double value = std::stod(line, &pos);
            if (pos == line.size() && std::isfinite(value) && value >= lo) {
                return value;
            }
        } catch (const std::exception&) {
            // 非数字输入，继续重试
        }
        std::cout << "输入无效，请输入不小于 " << lo << " 的数字。\n";
    }
}

std::string trim(const std::string& s) {
    std::size_t begin = 0;
    while (begin < s.size() && std::isspace(static_cast<unsigned char>(s[begin]))) {
        ++begin;
    }
    std::size_t end = s.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(begin, end - begin);
}

// M1 阶段以下工具仅占位，M2 补全日期、中文宽度与表格显示
std::string todayString() {
    return "";
}

bool isValidDate(const std::string& s) {
    (void)s;
    return false;
}

int daysSince(const std::string& date) {
    (void)date;
    return -1;
}

int displayWidth(const std::string& s) {
    return static_cast<int>(s.size());
}

std::string padRight(const std::string& s, int width) {
    (void)width;
    return s;
}

void printTableHeader() {
    std::cout << "（表格显示将在后续提交中实现）\n";
}

void printItemRow(const Equipment* e) {
    (void)e;
}

void printAll(Equipment* head) {
    (void)head;
    std::cout << "全部显示功能将在后续提交中实现。\n";
}
