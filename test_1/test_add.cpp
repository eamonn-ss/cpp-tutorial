#include <iostream>  // 使用 cout、endl
#include "head.h"    // 假设这里声明了 int add(int, int);

int main() {
    int a = 20;
    int b = 30;
    std::cout << "a + b = " << add(a, b) << std::endl;
    return 0;
}
