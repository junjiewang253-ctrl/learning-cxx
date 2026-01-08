#include "../exercise.h"
#include <algorithm>
#include <string>
#include <vector>

// READ: `std::transform` <https://zh.cppreference.com/w/cpp/algorithm/transform>
// READ: `std::vector::begin` <https://zh.cppreference.com/w/cpp/container/vector/begin>

int main(int argc, char **argv) {
    std::vector<int> val{8, 13, 21, 34, 55};
    // TODO: 调用 `std::transform`，将 `v` 中的每个元素乘以 2，并转换为字符串，存入 `ans`
    std::vector<std::string> ans;
    // 因为transform不会自动扩容，我们需要先给ans分配和val一样大的空间
    ans.resize(val.size());
    // std::vector<std::string> ans
    // 参数1-2：输入数据的范围(val的开始到结束)
    // 参数3：输出数据的起始位置(ans的开始)
    // 参数4：Lambda表达式，定义具体转换逻辑（乘2并转字符串）
    std::transform(val.begin(), val.end(), ans.begin(), [](int n) {
        return std::to_string(n * 2);
    });
    ASSERT(ans.size() == val.size(), "ans size should be equal to val size");
    ASSERT(ans[0] == "16", "ans[0] should be 16");
    ASSERT(ans[1] == "26", "ans[1] should be 26");
    ASSERT(ans[2] == "42", "ans[2] should be 42");
    ASSERT(ans[3] == "68", "ans[3] should be 68");
    ASSERT(ans[4] == "110", "ans[4] should be 110");
    return 0;
}
