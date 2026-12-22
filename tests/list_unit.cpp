#include "equipment.h"
#include <cassert>
#include <iostream>

static Equipment make(const char* id) {
    Equipment e;
    e.id = id;
    e.name = "n";
    e.category = "c";
    e.price = 1.0;
    e.status = 0;
    e.next = nullptr;
    return e;
}

int main() {
    Equipment* head = nullptr;
    appendNode(head, makeNode(make("A")));
    appendNode(head, makeNode(make("B")));
    appendNode(head, makeNode(make("C")));
    appendNode(head, makeNode(make("D")));
    assert(findById(head, "A") != nullptr);
    assert(removeById(head, "B")); // 中间
    assert(findById(head, "B") == nullptr);
    assert(removeById(head, "A")); // 头
    assert(head && head->id == "C");
    assert(removeById(head, "D")); // 尾
    assert(head && head->id == "C" && head->next == nullptr);
    assert(!removeById(head, "X"));
    freeList(head);
    assert(head == nullptr);
    std::cout << "list unit tests passed\n";
    return 0;
}
