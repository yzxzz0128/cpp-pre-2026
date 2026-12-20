#include "equipment.h"

// M1 骨架阶段：文件操作待 M2 实现
bool loadFromFile(Equipment*& head, const std::string& path, std::string& err) {
    (void)head;
    (void)path;
    err = "文件加载功能将在后续提交中实现。";
    return false;
}

bool saveToFile(Equipment* head, const std::string& path, std::string& err) {
    (void)head;
    (void)path;
    err = "文件保存功能将在后续提交中实现。";
    return false;
}
