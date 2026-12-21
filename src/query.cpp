#include "equipment.h"

#include <iostream>

// 查询功能子菜单：支持按编号、名称、类别、借用人查询及显示全部
void queryMenu(Equipment* head) {
    while (true) {
        std::cout << "\n----- 查询器材 -----\n";
        std::cout << "1. 按编号查询（精确）\n";
        std::cout << "2. 按名称查询（部分匹配）\n";
        std::cout << "3. 按类别查询（部分匹配）\n";
        std::cout << "4. 按借用人查询（部分匹配）\n";
        std::cout << "5. 显示全部器材\n";
        std::cout << "0. 返回主菜单\n";
        int choice = readInt("请选择查询方式 (0-5): ", 0, 5);
        if (choice == 0) {
            return;
        }
        if (choice == 5) {
            printAll(head);
            pause();
            continue;
        }

        std::string key = trim(readLine("请输入查询关键字: "));
        if (key.empty()) {
            std::cout << "输入不能为空。\n";
            pause();
            continue;
        }

        bool found = false;
        if (choice == 1) {
            Equipment* p = findById(head, key);
            if (p != nullptr) {
                printTableHeader();
                printItemRow(p);
                found = true;
            }
        } else {
            // 名称、类别、借用人支持部分匹配
            bool headerPrinted = false;
            for (Equipment* p = head; p != nullptr; p = p->next) {
                const std::string* target = nullptr;
                if (choice == 2) {
                    target = &p->name;
                } else if (choice == 3) {
                    target = &p->category;
                } else {
                    target = &p->borrower;
                }
                if (target->find(key) != std::string::npos) {
                    if (!headerPrinted) {
                        printTableHeader();
                        headerPrinted = true;
                    }
                    printItemRow(p);
                    found = true;
                }
            }
        }

        if (!found) {
            std::cout << "未找到符合条件的器材。\n";
        }
        pause();
    }
}
