#include "equipment.h"

#include <new>

// 创建一个新结点，next 初始化为空
Equipment* makeNode(const Equipment& e) {
    Equipment* node = new (std::nothrow) Equipment;
    if (node == nullptr) {
        return nullptr;
    }
    node->id = e.id;
    node->name = e.name;
    node->category = e.category;
    node->price = e.price;
    node->status = e.status;
    node->borrower = e.borrower;
    node->borrowDate = e.borrowDate;
    node->next = nullptr;
    return node;
}

// 将结点追加到单链表尾部；链表为空时成为头结点
void appendNode(Equipment*& head, Equipment* node) {
    if (node == nullptr) {
        return;
    }
    node->next = nullptr;
    if (head == nullptr) {
        head = node;
        return;
    }
    Equipment* p = head;
    while (p->next != nullptr) {
        p = p->next;
    }
    p->next = node;
}

// 按编号精确查找，返回结点指针；未找到返回 nullptr
Equipment* findById(Equipment* head, const std::string& id) {
    Equipment* p = head;
    while (p != nullptr) {
        if (p->id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

// 按编号删除结点，需正确处理删除头结点、中间结点、尾结点三种情况
bool removeById(Equipment*& head, const std::string& id) {
    if (head == nullptr) {
        return false;
    }
    if (head->id == id) {
        Equipment* old = head;
        head = head->next;
        delete old;
        return true;
    }
    Equipment* prev = head;
    while (prev->next != nullptr) {
        if (prev->next->id == id) {
            Equipment* old = prev->next;
            prev->next = old->next;
            delete old;
            return true;
        }
        prev = prev->next;
    }
    return false;
}

// 释放整条链表，并把头指针置空，避免悬空指针
void freeList(Equipment*& head) {
    while (head != nullptr) {
        Equipment* next = head->next;
        delete head;
        head = next;
    }
    head = nullptr;
}
