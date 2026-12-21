#include "equipment.h"

#include <iostream>

// 借出登记：检查状态，写入借用人、借出日期与状态
void borrowItem(Equipment* head) {
    std::cout << "\n----- 借出登记 -----\n";
    std::string id = trim(readLine("请输入要借出的器材编号（输入 0 取消）: "));
    if (id == "0") {
        return;
    }
    Equipment* p = findById(head, id);
    if (p == nullptr) {
        std::cout << "未找到编号为 " << id << " 的器材。\n";
        return;
    }
    if (p->status == 1) {
        std::cout << "该器材已借出，不能重复借出。\n";
        printTableHeader();
        printItemRow(p);
        return;
    }

    std::string borrower;
    while (true) {
        borrower = trim(readLine("借用人姓名: "));
        if (!borrower.empty()) {
            break;
        }
        std::cout << "借用人不能为空。\n";
    }

    std::string date;
    while (true) {
        date = trim(readLine("借出日期（YYYY-MM-DD，直接回车使用今天 " + todayString() + "）: "));
        if (date.empty()) {
            date = todayString();
        }
        if (isValidDate(date)) {
            break;
        }
        std::cout << "日期格式无效，应为 YYYY-MM-DD，例如 2026-11-20。\n";
    }

    p->borrower = borrower;
    p->borrowDate = date;
    p->status = 1;
    std::cout << "借出成功。\n";
    printTableHeader();
    printItemRow(p);
}

// 归还登记：检查状态，清空借用人、借出日期并恢复为在库
void returnItem(Equipment* head) {
    std::cout << "\n----- 归还登记 -----\n";
    std::string id = trim(readLine("请输入要归还的器材编号（输入 0 取消）: "));
    if (id == "0") {
        return;
    }
    Equipment* p = findById(head, id);
    if (p == nullptr) {
        std::cout << "未找到编号为 " << id << " 的器材。\n";
        return;
    }
    if (p->status == 0) {
        std::cout << "该器材未借出，无需归还。\n";
        printTableHeader();
        printItemRow(p);
        return;
    }

    int days = daysSince(p->borrowDate);
    std::cout << "借用人：" << p->borrower << "，借出日期：" << p->borrowDate;
    if (days > 30) {
        std::cout << "，已逾期 " << (days - 30) << " 天。\n";
    } else if (days >= 0) {
        std::cout << "，借出 " << days << " 天。\n";
    } else {
        std::cout << "。\n";
    }

    p->status = 0;
    p->borrower.clear();
    p->borrowDate.clear();
    std::cout << "归还成功。\n";
    printTableHeader();
    printItemRow(p);
}
