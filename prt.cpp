// #include <iostream>
// using namespace std;

// struct Person {
//     string name;
//     int age;
// };

// int main() {
//     Person p = {"Alice", 20};
//     Person* ptr = &p;

//     // 方式一：用箭头访问
//     cout << ptr->name << endl;  // 输出 Alice

//     // 方式二：用解引用 + 点号
//     cout << (*ptr).age << endl; // 输出 20

//     return 0;
// }


#include <iostream>   // 包含输入输出库
#include <string>     // 包含 string 类型

using namespace std;  // 使用标准命名空间，简化写法

// 定义结构体 Student
struct Student {
    string name;

    // 成员函数 hello()
    void hello() {
        cout << "Hi, I'm " << name << endl;
    }
};

int main() {
    // 创建 Student 对象
    Student stu = {"Tom"};

    // 创建指向该对象的指针
    Student* ptr = &stu;

    // 使用箭头运算符通过指针调用成员函数
    ptr->hello();  // 输出：Hi, I'm Tom

    return 0;
}
