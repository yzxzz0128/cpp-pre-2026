#include "equipment.h"

// M1 骨架阶段：仅提供可编译的空实现，M2 再补全单链表操作
Equipment* makeNode(const Equipment& e) {
    (void)e;
    return nullptr;
}

void appendNode(Equipment*& head, Equipment* node) {
    (void)head;
    (void)node;
}

Equipment* findById(Equipment* head, const std::string& id) {
    (void)head;
    (void)id;
    return nullptr;
}

bool removeById(Equipment*& head, const std::string& id) {
    (void)head;
    (void)id;
    return false;
}

void freeList(Equipment*& head) {
    head = nullptr;
}
