#include "equipment.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

// 从数据文件加载器材信息。
// 文件格式：每行 7 个字段，用 | 分隔；空行跳过，坏行打印警告后跳过。
bool loadFromFile(Equipment*& head, const std::string& path, std::string& err) {
    err.clear();
    std::ifstream in(path);
    if (!in) {
        err = "无法打开数据文件：" + path;
        return false;
    }

    freeList(head);
    head = nullptr;

    std::string line;
    int lineNo = 0;
    int loadedCount = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        if (lineNo == 1 && line.size() >= 3 &&
            static_cast<unsigned char>(line[0]) == 0xEF &&
            static_cast<unsigned char>(line[1]) == 0xBB &&
            static_cast<unsigned char>(line[2]) == 0xBF) {
            line.erase(0, 3); // 兼容记事本保存的 UTF-8 BOM
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (trim(line).empty()) {
            continue;
        }

        std::string fields[7];
        int count = 0;
        std::size_t start = 0;
        for (std::size_t i = 0; i <= line.size(); ++i) {
            if (i == line.size() || line[i] == '|') {
                if (count < 7) {
                    fields[count] = line.substr(start, i - start);
                }
                ++count;
                start = i + 1;
            }
        }
        if (count != 7) {
            err += "第 " + std::to_string(lineNo) + " 行：字段数不是 7，已跳过。\n";
            continue;
        }
        for (int i = 0; i < 7; ++i) {
            fields[i] = trim(fields[i]);
        }
        if (fields[0].empty() || fields[1].empty() || fields[2].empty()) {
            err += "第 " + std::to_string(lineNo) + " 行：编号/名称/类别不能为空，已跳过。\n";
            continue;
        }

        double price = 0.0;
        try {
            std::size_t pos = 0;
            price = std::stod(fields[3], &pos);
            if (pos != fields[3].size() || !std::isfinite(price) || price < 0.0) {
                throw std::invalid_argument("bad price");
            }
        } catch (const std::exception&) {
            err += "第 " + std::to_string(lineNo) + " 行：价格无效，已跳过。\n";
            continue;
        }

        if (fields[4] != "0" && fields[4] != "1") {
            err += "第 " + std::to_string(lineNo) + " 行：状态只能是 0 或 1，已跳过。\n";
            continue;
        }
        int status = (fields[4] == "1") ? 1 : 0;
        std::string borrower = fields[5];
        std::string borrowDate = fields[6];
        if (status == 0) {
            if (!borrower.empty() || !borrowDate.empty()) {
                err += "第 " + std::to_string(lineNo) + " 行：在库记录的借用人/日期应为空，已清空。\n";
            }
            borrower.clear();
            borrowDate.clear();
        } else {
            if (borrower.empty() || !isValidDate(borrowDate)) {
                err += "第 " + std::to_string(lineNo) + " 行：借出记录缺少借用人或日期无效，已跳过。\n";
                continue;
            }
        }

        if (findById(head, fields[0]) != nullptr) {
            err += "第 " + std::to_string(lineNo) + " 行：编号 " + fields[0] + " 重复，已跳过。\n";
            continue;
        }

        Equipment e;
        e.id = fields[0];
        e.name = fields[1];
        e.category = fields[2];
        e.price = price;
        e.status = status;
        e.borrower = borrower;
        e.borrowDate = borrowDate;
        e.next = nullptr;

        Equipment* node = makeNode(e);
        if (node == nullptr) {
            err += "内存不足，已停止加载。\n";
            break;
        }
        appendNode(head, node);
        ++loadedCount;
    }

    if (loadedCount == 0) {
        err += "文件中没有有效记录。\n";
    }
    return true;
}

// 将链表中的全部器材保存到文件，格式与加载格式一致
bool saveToFile(Equipment* head, const std::string& path, std::string& err) {
    err.clear();
    std::ofstream out(path, std::ios::trunc);
    if (!out) {
        err = "无法写入数据文件：" + path;
        return false;
    }
    out << std::fixed << std::setprecision(2);
    for (Equipment* p = head; p != nullptr; p = p->next) {
        out << p->id << '|'
            << p->name << '|'
            << p->category << '|'
            << p->price << '|'
            << p->status << '|'
            << p->borrower << '|'
            << p->borrowDate << '\n';
    }
    if (!out) {
        err = "写入数据文件时发生错误：" + path;
        return false;
    }
    return true;
}
