#include "equipment.h"

#include <iomanip>
#include <iostream>

// 统计：总数、在库、借出、逾期、总价值以及按类别计数
void statsMenu(Equipment* head) {
    struct CategoryStat {
        std::string name;
        int count;
    };
    CategoryStat categories[128];
    int categoryCount = 0;

    int total = 0;
    int inStock = 0;
    int borrowed = 0;
    int overdue = 0;
    double totalValue = 0.0;

    for (Equipment* p = head; p != nullptr; p = p->next) {
        ++total;
        totalValue += p->price;
        if (p->status == 1) {
            ++borrowed;
            int days = daysSince(p->borrowDate);
            if (days > 30) {
                ++overdue;
            }
        } else {
            ++inStock;
        }

        bool exists = false;
        for (int i = 0; i < categoryCount; ++i) {
            if (categories[i].name == p->category) {
                ++categories[i].count;
                exists = true;
                break;
            }
        }
        if (!exists && categoryCount < 128) {
            categories[categoryCount].name = p->category;
            categories[categoryCount].count = 1;
            ++categoryCount;
        }
    }

    std::cout << "\n========== 统计信息 ==========\n";
    std::cout << "器材总数：" << total << "\n";
    std::cout << "在库数量：" << inStock << "\n";
    std::cout << "借出数量：" << borrowed << "\n";
    std::cout << "逾期数量（借出超过 30 天）：" << overdue << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "器材总价值：" << totalValue << " 元\n";

    std::cout << "\n--- 按类别统计 ---\n";
    if (categoryCount == 0) {
        std::cout << "未找到任何器材信息。\n";
    } else {
        for (int i = 0; i < categoryCount; ++i) {
            std::cout << categories[i].name << "：" << categories[i].count << " 件\n";
        }
    }
    std::cout << "==============================\n";
}

// 逾期提醒：输出借出超过 30 天的器材与超期天数
void overdueMenu(Equipment* head) {
    std::cout << "\n----- 逾期未还提醒（借出超过 30 天）-----\n";
    bool found = false;
    for (Equipment* p = head; p != nullptr; p = p->next) {
        if (p->status != 1) {
            continue;
        }
        int days = daysSince(p->borrowDate);
        if (days > 30) {
            if (!found) {
                printTableHeader();
                found = true;
            }
            printItemRow(p);
            std::cout << "       已逾期 " << (days - 30) << " 天\n";
        }
    }
    if (!found) {
        std::cout << "未找到逾期未还的器材。\n";
    }
}
