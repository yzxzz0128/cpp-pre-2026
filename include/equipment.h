#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include <string>

// 器材信息结点：核心数据组织使用手写单链表
struct Equipment {
    std::string id;          // 器材编号
    std::string name;        // 器材名称
    std::string category;    // 类别
    double price;            // 价格（元）
    int status;              // 0 = 在库，1 = 已借出
    std::string borrower;    // 借用人，在库时为空
    std::string borrowDate;  // 借出日期 YYYY-MM-DD，在库时为空
    Equipment* next;         // 单链表后继指针
};

// ---------- list.cpp：单链表核心操作 ----------
Equipment* makeNode(const Equipment& e);
void appendNode(Equipment*& head, Equipment* node);
Equipment* findById(Equipment* head, const std::string& id);
bool removeById(Equipment*& head, const std::string& id);
void freeList(Equipment*& head);

// ---------- file.cpp：文件加载与保存 ----------
bool loadFromFile(Equipment*& head, const std::string& path, std::string& err);
bool saveToFile(Equipment* head, const std::string& path, std::string& err);

// ---------- query.cpp：查询 ----------
void queryMenu(Equipment* head);

// ---------- crud.cpp：增加、修改、删除 ----------
void addItem(Equipment*& head);
void modifyItem(Equipment* head);
void deleteItem(Equipment*& head);

// ---------- sort.cpp：排序 ----------
void sortMenu(Equipment*& head);

// ---------- borrow.cpp：借出与归还 ----------
void borrowItem(Equipment* head);
void returnItem(Equipment* head);

// ---------- stats.cpp：统计与逾期提醒 ----------
void statsMenu(Equipment* head);
void overdueMenu(Equipment* head);

// ---------- util.cpp：输入、日期、中文宽度与表格 ----------
void initConsole();
void pause();
int readInt(const std::string& prompt, int lo, int hi);
double readDouble(const std::string& prompt, double lo);
std::string readLine(const std::string& prompt);
std::string trim(const std::string& s);
std::string todayString();
bool isValidDate(const std::string& s);
int daysSince(const std::string& s);
int displayWidth(const std::string& s);
std::string padRight(const std::string& s, int width);
void printTableHeader();
void printItemRow(const Equipment* e);
void printAll(Equipment* head);

// ---------- menu.cpp / main.cpp ----------
void showHeader();
void showMenu(const std::string& currentPath);

#endif // EQUIPMENT_H
