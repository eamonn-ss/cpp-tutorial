#include <iostream>
using namespace std;

void by_value(int x) {
    x = 100;
}

void by_reference(int& x) {
    x = 100;
}

void by_pointer(int* x) {
    *x = 100;
}

int main() {
    int a = 1, b = 2, c = 3;

    by_value(a);
    by_reference(b);
    by_pointer(&c);  // 传地址

    cout << "a = " << a << endl;  // ❌ 还是 1
    cout << "b = " << b << endl;  // ✅ 改成了 100
    cout << "c = " << c << endl;  // ✅ 改成了 100

    return 0;
}

/*
值传递 void by_value(int x)
main:   a = 1        （原始变量）
by_value: x = a 的副本 （修改 x ≠ 修改 a）

 引用传递 void by_reference(int& x)
 main:   b = 2
by_reference: x 是 b 的别名  → 直接改 b

 指针传递 void by_pointer(int* x)
 main:   c = 3
by_pointer: x 是指向 c 的指针 → *x = 修改 c 的内容

*/
