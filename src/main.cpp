#include "equipment.h"

#include <cctype>
#include <iostream>
#include <string>

int main() {
    initConsole();
    showHeader();

    Equipment* head = nullptr;
    std::string path;
    std::string err;

    // 启动时由用户选择数据文件：直接回车使用默认路径
    while (true) {
        path = trim(readLine("请输入数据文件路径（直接回车使用 data/equipment.txt）: "));
        if (std::cin.eof()) {
            freeList(head);
            std::cout << "\n输入结束，退出系统。\n";
            return 0;
        }
        if (path.empty()) {
            path = "data/equipment.txt";
        }
        if (loadFromFile(head, path, err)) {
            std::cout << "数据加载成功：" << path << "\n";
            if (!err.empty()) {
                std::cout << "加载提示：\n" << err;
            }
            break;
        }
        std::cout << "加载失败：" << err << "\n";
        freeList(head);
        std::string choice = trim(readLine("重新输入 [R] / 以空表启动 [E] / 退出 [Q]: "));
        if (std::cin.eof()) {
            freeList(head);
            std::cout << "\n输入结束，退出系统。\n";
            return 0;
        }
        char c = choice.empty() ? 'R'
                                : static_cast<char>(std::toupper(
                                      static_cast<unsigned char>(choice[0])));
        if (c == 'E') {
            std::cout << "已使用空表启动。\n";
            break;
        }
        if (c == 'Q') {
            freeList(head);
            std::cout << "已退出系统。\n";
            return 0;
        }
    }

    while (true) {
        showMenu(path);
        int choice = readInt("请选择功能 (0-10): ", 0, 10);
        std::string saveErr;
        switch (choice) {
            case 1:
                queryMenu(head);
                break;
            case 2:
                addItem(head);
                break;
            case 3:
                deleteItem(head);
                break;
            case 4:
                modifyItem(head);
                break;
            case 5:
                sortMenu(head);
                break;
            case 6:
                borrowItem(head);
                break;
            case 7:
                returnItem(head);
                break;
            case 8:
                statsMenu(head);
                break;
            case 9:
                overdueMenu(head);
                break;
            case 10:
                if (saveToFile(head, path, saveErr)) {
                    std::cout << "保存成功：" << path << "\n";
                } else {
                    std::cout << "保存失败：" << saveErr << "\n";
                }
                break;
            case 0: {
                std::string answer = trim(readLine("退出前是否保存修改? [Y/n]: "));
                if (answer.empty() || answer[0] == 'y' || answer[0] == 'Y') {
                    if (saveToFile(head, path, saveErr)) {
                        std::cout << "保存成功：" << path << "\n";
                    } else {
                        std::cout << "保存失败：" << saveErr << "\n";
                    }
                }
                freeList(head);
                std::cout << "已退出系统。\n";
                return 0;
            }
            default:
                break;
        }
        pause();
    }
}
