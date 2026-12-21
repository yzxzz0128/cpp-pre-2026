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

// 修改器材：按编号查找后修改名称、类别或价格；编号不可修改
void modifyItem(Equipment* head) {
    std::cout << "\n----- 修改器材 -----\n";
    std::string id = trim(readLine("请输入要修改的器材编号（输入 0 取消）: "));
    if (id == "0") {
        return;
    }
    Equipment* p = findById(head, id);
    if (p == nullptr) {
        std::cout << "未找到编号为 " << id << " 的器材。\n";
        return;
    }
    std::cout << "当前信息：\n";
    printTableHeader();
    printItemRow(p);

    while (true) {
        std::cout << "\n1. 修改名称\n2. 修改类别\n3. 修改价格\n0. 返回\n";
        int choice = readInt("请选择要修改的字段 (0-3): ", 0, 3);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            p->name = readRequired("新名称: ");
            std::cout << "修改成功。\n";
        } else if (choice == 2) {
            p->category = readRequired("新类别: ");
            std::cout << "修改成功。\n";
        } else {
            p->price = readDouble("新价格（元）: ", 0.0);
            std::cout << "修改成功。\n";
        }
        printItemRow(p);
    }
}

// 删除器材：按编号查找并确认后删除
void deleteItem(Equipment*& head) {
    std::cout << "\n----- 删除器材 -----\n";
    std::string id = trim(readLine("请输入要删除的器材编号（输入 0 取消）: "));
    if (id == "0") {
        return;
    }
    Equipment* p = findById(head, id);
    if (p == nullptr) {
        std::cout << "未找到编号为 " << id << " 的器材。\n";
        return;
    }
    std::cout << "待删除信息：\n";
    printTableHeader();
    printItemRow(p);
    std::string answer = readLine("确认删除? [y/N]: ");
    if (answer.empty() || (answer[0] != 'y' && answer[0] != 'Y')) {
        std::cout << "已取消删除。\n";
        return;
    }
    if (removeById(head, id)) {
        std::cout << "删除成功。\n";
    } else {
        std::cout << "删除失败：未找到该器材。\n";
    }
}
