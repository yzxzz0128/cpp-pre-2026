#include "equipment.h"

#include <iostream>

// 读取一个非空字符串
static std::string readRequired(const std::string& prompt) {
    while (true) {
        std::string value = trim(readLine(prompt));
        if (!value.empty()) {
            return value;
        }
        std::cout << "输入不能为空，请重新输入。\n";
    }
}

// 增加器材：编号查重，新结点追加到单链表尾部
void addItem(Equipment*& head) {
    std::cout << "\n----- 增加器材 -----\n";
    std::string id;
    while (true) {
        id = trim(readLine("请输入新器材编号（输入 0 取消）: "));
        if (id == "0") {
            return;
        }
        if (id.empty()) {
            std::cout << "编号不能为空。\n";
            continue;
        }
        if (findById(head, id) != nullptr) {
            std::cout << "编号已存在，请重新输入。\n";
            continue;
        }
        break;
    }

    std::string name = readRequired("器材名称: ");
    std::string category = readRequired("器材类别: ");
    double price = readDouble("器材价格（元）: ", 0.0);

    Equipment e;
    e.id = id;
    e.name = name;
    e.category = category;
    e.price = price;
    e.status = 0;
    e.borrower = "";
    e.borrowDate = "";
    e.next = nullptr;

    Equipment* node = makeNode(e);
    if (node == nullptr) {
        std::cout << "增加失败：内存分配失败。\n";
        return;
    }
    appendNode(head, node);
    std::cout << "增加成功。\n";
    printTableHeader();
    printItemRow(node);
}

// 修改功能（后续提交实现）
void modifyItem(Equipment* head) {
    (void)head;
    std::cout << "修改功能将在后续提交中实现。\n";
}

// 删除功能（后续提交实现）
void deleteItem(Equipment*& head) {
    (void)head;
    std::cout << "删除功能将在后续提交中实现。\n";
}
