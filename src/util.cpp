#include "equipment.h"

#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#endif

// 初始化控制台：Windows 下统一使用 UTF-8，避免中文乱码
void initConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
}

// 暂停，等待用户按回车
void pause() {
    std::cout << "\n按回车键继续...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

// 跳过空白字符，读取一行输入
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return "";
    }
    return line;
}

// 读取 [lo, hi] 范围内的整数，非法输入循环重试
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

// 读取不小于 lo 的浮点数，非法输入循环重试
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

// 去掉首尾空白字符（包括 Windows 文件行尾的 \r）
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

// 解析 YYYY-MM-DD；成功返回 true
static bool parseDate(const std::string& raw, int& year, int& month, int& day) {
    std::string s = trim(raw);
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    try {
        year = std::stoi(s.substr(0, 4));
        month = std::stoi(s.substr(5, 2));
        day = std::stoi(s.substr(8, 2));
    } catch (const std::exception&) {
        return false;
    }
    if (year < 1900 || year > 9999 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    static const int daysInMonth[12] = {31, 28, 31, 30, 31, 30,
                                        31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month - 1];
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (month == 2 && leap) {
        maxDay = 29;
    }
    return day <= maxDay;
}

// 校验日期是否合法
bool isValidDate(const std::string& s) {
    int y = 0, m = 0, d = 0;
    return parseDate(s, y, m, d);
}

// 返回今天的日期，格式 YYYY-MM-DD
std::string todayString() {
    std::time_t now = std::time(nullptr);
    std::tm* t = std::localtime(&now);
    if (t == nullptr) {
        return "";
    }
    char buffer[16] = {0};
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", t);
    return buffer;
}

// 返回从指定日期到今天经过的天数；日期非法返回 -1，未来日期返回负数
int daysSince(const std::string& date) {
    int y = 0, m = 0, d = 0;
    if (!parseDate(date, y, m, d)) {
        return -1;
    }
    std::tm target{};
    target.tm_year = y - 1900;
    target.tm_mon = m - 1;
    target.tm_mday = d;
    target.tm_hour = 12;
    target.tm_min = 0;
    target.tm_sec = 0;
    target.tm_isdst = -1;
    std::time_t targetTime = std::mktime(&target);
    if (targetTime == static_cast<std::time_t>(-1)) {
        return -1;
    }
    std::time_t now = std::time(nullptr);
    std::tm* nowTm = std::localtime(&now);
    if (nowTm == nullptr) {
        return -1;
    }
    std::tm today = *nowTm;
    today.tm_hour = 12;
    today.tm_min = 0;
    today.tm_sec = 0;
    today.tm_isdst = -1;
    std::time_t todayTime = std::mktime(&today);
    double diff = std::difftime(todayTime, targetTime) / 86400.0;
    return static_cast<int>(std::llround(diff));
}

// 计算字符串在等宽中文终端中的显示宽度（ASCII 为 1，CJK/emoji 为 2）
int displayWidth(const std::string& s) {
    int width = 0;
    std::size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        std::uint32_t cp = 0;
        std::size_t len = 1;
        if ((c & 0x80) == 0) {
            cp = c;
            len = 1;
        } else if ((c & 0xE0) == 0xC0) {
            cp = c & 0x1F;
            len = 2;
        } else if ((c & 0xF0) == 0xE0) {
            cp = c & 0x0F;
            len = 3;
        } else if ((c & 0xF8) == 0xF0) {
            cp = c & 0x07;
            len = 4;
        } else {
            cp = c;
            len = 1;
        }
        if (i + len > s.size()) {
            width += 1;
            break;
        }
        for (std::size_t k = 1; k < len; ++k) {
            unsigned char continuation = static_cast<unsigned char>(s[i + k]);
            if ((continuation & 0xC0) != 0x80) {
                len = 1;
                cp = c;
                break;
            }
            cp = (cp << 6) | (continuation & 0x3F);
        }
        if (cp == '\t') {
            width += 4;
        } else if (cp >= 0x2E80) {
            width += 2;
        } else {
            width += 1;
        }
        i += len;
    }
    return width;
}

// 按显示宽度在右侧补空格，解决 std::setw 对中文按字节计算导致的表格错位
std::string padRight(const std::string& s, int width) {
    int current = displayWidth(s);
    if (current >= width) {
        return s;
    }
    return s + std::string(static_cast<std::size_t>(width - current), ' ');
}

// 打印表头
void printTableHeader() {
    std::cout << padRight("编号", 8) << "  "
              << padRight("名称", 18) << "  "
              << padRight("类别", 12) << "  "
              << padRight("价格", 10) << "  "
              << padRight("状态", 8) << "  "
              << padRight("借用人", 10) << "  "
              << padRight("借出日期", 12) << "\n";
    std::cout << std::string(90, '-') << "\n";
}

// 打印一条器材信息
void printItemRow(const Equipment* e) {
    if (e == nullptr) {
        return;
    }
    std::ostringstream price;
    price << std::fixed << std::setprecision(2) << e->price;
    std::string statusText = (e->status == 1) ? "已借出" : "在库";
    std::string borrower = e->borrower.empty() ? "-" : e->borrower;
    std::string borrowDate = e->borrowDate.empty() ? "-" : e->borrowDate;
    std::cout << padRight(e->id, 8) << "  "
              << padRight(e->name, 18) << "  "
              << padRight(e->category, 12) << "  "
              << padRight(price.str(), 10) << "  "
              << padRight(statusText, 8) << "  "
              << padRight(borrower, 10) << "  "
              << padRight(borrowDate, 12) << "\n";
}

// 输出全部器材；空链表输出“未找到”
void printAll(Equipment* head) {
    if (head == nullptr) {
        std::cout << "未找到任何器材信息。\n";
        return;
    }
    printTableHeader();
    for (Equipment* p = head; p != nullptr; p = p->next) {
        printItemRow(p);
    }
}
