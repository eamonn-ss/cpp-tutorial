#include <iostream>
int main() {
    int a = 10;
    int* p = &a;        // p 存的是 a 的地址
    int x = *p; // 右值，*p 的值被用来赋值给 x
    *p = 42;  // 左值，*p 这个位置被赋了新值
    std::cout << *p << std::endl;  // 解引用 p，打印出 a 的值（10）
    std::cout << p << std::endl;
    std::cout << &a << std::endl;

    return 0;
}
