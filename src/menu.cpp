#include "equipment.h"

#include <iostream>

// 显示系统标题
void showHeader() {
    std::cout << "\n==============================================\n";
    std::cout << "        校园实验室器材借还管理系统\n";
    std::cout << "     C++ 课程设计 · 单链表 · 文件操作\n";
    std::cout << "==============================================\n";
}

// 显示主菜单；菜单完整列出本系统的全部功能
void showMenu(const std::string& currentPath) {
    std::cout << "\n当前数据文件：" << currentPath << "\n";
    std::cout << "----------------------------------------------\n";
    std::cout << "  1. 查询器材          2. 增加器材\n";
    std::cout << "  3. 删除器材          4. 修改器材\n";
    std::cout << "  5. 排序显示          6. 借出登记\n";
    std::cout << "  7. 归还登记          8. 统计信息\n";
    std::cout << "  9. 逾期提醒         10. 保存数据\n";
    std::cout << "  0. 退出系统\n";
    std::cout << "----------------------------------------------\n";
}
