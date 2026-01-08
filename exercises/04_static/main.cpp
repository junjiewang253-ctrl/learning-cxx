#include "../exercise.h"

// READ: `static` 关键字 <https://zh.cppreference.com/w/cpp/language/storage_duration>
// THINK: 这个函数的两个 `static` 各自的作用是什么？
// 限制函数的可见性，表示这个func函数只在当前.cpp文件内部可见，其他文件无法调用它
static int func(int param) {
    // 局部静态变量一个重要特性是：初始化语句只会执行一次，只有程序第一次运行到这里时，才会把param赋值给static_，之后的调用，这行代码会被直接跳过
    static int static_ = param;
    // std::cout << "static_ = " << static_ << std::endl;
    // 先返回当前值，然后自增
    return static_++;
}

int main(int argc, char **argv) {
    // TODO: 将下列 `?` 替换为正确的数字
    ASSERT(func(5) == 5, "static variable value incorrect");
    ASSERT(func(4) == 6, "static variable value incorrect");
    ASSERT(func(3) == 7, "static variable value incorrect");
    ASSERT(func(2) == 8, "static variable value incorrect");
    ASSERT(func(1) == 9, "static variable value incorrect");
    return 0;
}
