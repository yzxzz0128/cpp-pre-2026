#include "equipment.h"

#include <iostream>
#include <utility>

// 交换两个结点的数据域，保留 next 指针不动
static void swapData(Equipment* a, Equipment* b) {
    std::swap(a->id, b->id);
    std::swap(a->name, b->name);
    std::swap(a->category, b->category);
    std::swap(a->price, b->price);
    std::swap(a->status, b->status);
    std::swap(a->borrower, b->borrower);
    std::swap(a->borrowDate, b->borrowDate);
}

// 在单链表上直接冒泡排序；mode=1 按编号，mode=2 按价格
static void sortList(Equipment* head, int mode) {
    if (head == nullptr || head->next == nullptr) {
        return;
    }
    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (Equipment* p = head; p->next != nullptr; p = p->next) {
            bool needSwap = false;
            if (mode == 1) {
                needSwap = p->id > p->next->id;
            } else {
                needSwap = p->price > p->next->price;
            }
            if (needSwap) {
                swapData(p, p->next);
                swapped = true;
            }
        }
    }
}

// 排序子菜单：排序后输出全部结果
void sortMenu(Equipment*& head) {
    while (true) {
        std::cout << "\n----- 排序显示 -----\n";
        std::cout << "1. 按编号升序\n";
        std::cout << "2. 按价格升序\n";
        std::cout << "0. 返回主菜单\n";
        int choice = readInt("请选择排序方式 (0-2): ", 0, 2);
        if (choice == 0) {
            return;
        }
        sortList(head, choice);
        std::cout << "排序完成，结果如下：\n";
        printAll(head);
        pause();
    }
}
