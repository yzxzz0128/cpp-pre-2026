#include "equipment.h"

#include <cassert>
#include <iostream>

int main() {
    initConsole();
    assert(trim("  器材 \r") == "器材");
    assert(isValidDate("2026-02-28"));
    assert(!isValidDate("2026-02-29"));
    assert(isValidDate("2024-02-29"));
    assert(!isValidDate("2026-13-01"));
    assert(!isValidDate("2026-00-10"));
    assert(displayWidth("abc") == 3);
    assert(displayWidth("示波器") == 6);
    assert(padRight("示波器", 8) == "示波器  ");
    assert(daysSince(todayString()) == 0);
    assert(daysSince("2000-01-01") > 30);
    assert(daysSince("2999-01-01") < 0);
    std::cout << "util unit tests passed\n";
    return 0;
}
