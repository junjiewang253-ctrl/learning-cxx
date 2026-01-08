#include "../exercise.h"
#include <cstring>
// READ: 类模板 <https://zh.cppreference.com/w/cpp/language/class_template>

template<class T>
struct Tensor4D {
    unsigned int shape[4];
    T *data;

    Tensor4D(unsigned int const shape_[4], T const *data_) {
        unsigned int size = 1;
        // TODO: 填入正确的 shape 并计算 size
        for (int i = 0; i < 4; ++i) {
            shape[i] = shape_[i];
            size *= shape[i];
        }
        data = new T[size];
        std::memcpy(data, data_, size * sizeof(T));
    }
    ~Tensor4D() {
        delete[] data;
    }

    // 为了保持简单，禁止复制和移动
    Tensor4D(Tensor4D const &) = delete;
    Tensor4D(Tensor4D &&) noexcept = delete;

    // 这个加法需要支持“单向广播”。
    // 具体来说，`others` 可以具有与 `this` 不同的形状，形状不同的维度长度必须为 1。
    // `others` 长度为 1 但 `this` 长度不为 1 的维度将发生广播计算。
    // 例如，`this` 形状为 `[1, 2, 3, 4]`，`others` 形状为 `[1, 2, 1, 4]`，
    // 则 `this` 与 `others` 相加时，3 个形状为 `[1, 2, 1, 4]` 的子张量各自与 `others` 对应项相加。
    Tensor4D &operator+=(Tensor4D const &others) {
        // 1. 检查形状是否兼容
        for (int i = 0; i < 4; ++i) {
            if (others.shape[i] != shape[i] && others.shape[i] != 1) {
                // 维度不匹配且不是广播情况，直接返回
                return *this;
            }
        }

        // 2. 计算 this 的步长 (stride_this)
        // 这里的步长是指：在平坦的一维 data 数组中，某个维度增加 1，索引需要跳过多少个元素
        unsigned int stride_this[4];
        stride_this[3] = 1;
        stride_this[2] = shape[3];
        stride_this[1] = shape[2] * shape[3];
        stride_this[0] = shape[1] * shape[2] * shape[3];

        // 3. 计算 others 的步长 (stride_others) - 关键点：处理广播
        unsigned int stride_others[4];
        // 基础步长计算
        unsigned int s3 = 1;
        unsigned int s2 = others.shape[3];
        unsigned int s1 = others.shape[2] * others.shape[3];
        unsigned int s0 = others.shape[1] * others.shape[2] * others.shape[3];

        // 如果维度为 1，说明该维度数据只有一个，无论循环变量怎么变，索引都不变（步长为 0）
        stride_others[3] = (others.shape[3] == 1) ? 0 : s3;
        stride_others[2] = (others.shape[2] == 1) ? 0 : s2;
        stride_others[1] = (others.shape[1] == 1) ? 0 : s1;
        stride_others[0] = (others.shape[0] == 1) ? 0 : s0;

        // 4. 使用四重循环遍历 this 的所有元素，并找到 others 对应的元素相加
        // 这里的循环上限必须是 this->shape，因为我们是把 others 加到 this 上
        for (unsigned int n = 0; n < shape[0]; ++n) {
            for (unsigned int c = 0; c < shape[1]; ++c) {
                for (unsigned int h = 0; h < shape[2]; ++h) {
                    for (unsigned int w = 0; w < shape[3]; ++w) {

                        // 计算 this 的线性索引
                        unsigned int idx_this = n * stride_this[0] +
                                                c * stride_this[1] +
                                                h * stride_this[2] +
                                                w * stride_this[3];

                        // 计算 others 的线性索引 (利用步长为 0 实现广播)
                        unsigned int idx_others = n * stride_others[0] +
                                                  c * stride_others[1] +
                                                  h * stride_others[2] +
                                                  w * stride_others[3];

                        data[idx_this] += others.data[idx_others];
                    }
                }
            }
        }

        return *this;
    }
};

// ---- 不要修改以下代码 ----
int main(int argc, char **argv) {
    {
        unsigned int shape[]{1, 2, 3, 4};
        // clang-format off
        int data[]{
             1,  2,  3,  4,
             5,  6,  7,  8,
             9, 10, 11, 12,

            13, 14, 15, 16,
            17, 18, 19, 20,
            21, 22, 23, 24};
        // clang-format on
        auto t0 = Tensor4D(shape, data);
        auto t1 = Tensor4D(shape, data);
        t0 += t1;
        for (auto i = 0u; i < sizeof(data) / sizeof(*data); ++i) {
            ASSERT(t0.data[i] == data[i] * 2, "Tensor doubled by plus its self.");
        }
    }
    {
        unsigned int s0[]{1, 2, 3, 4};
        // clang-format off
        float d0[]{
            1, 1, 1, 1,
            2, 2, 2, 2,
            3, 3, 3, 3,

            4, 4, 4, 4,
            5, 5, 5, 5,
            6, 6, 6, 6};
        // clang-format on
        unsigned int s1[]{1, 2, 3, 1};
        // clang-format off
        float d1[]{
            6,
            5,
            4,

            3,
            2,
            1};
        // clang-format on

        auto t0 = Tensor4D(s0, d0);
        auto t1 = Tensor4D(s1, d1);
        t0 += t1;
        for (auto i = 0u; i < sizeof(d0) / sizeof(*d0); ++i) {
            ASSERT(t0.data[i] == 7.f, "Every element of t0 should be 7 after adding t1 to it.");
        }
    }
    {
        unsigned int s0[]{1, 2, 3, 4};
        // clang-format off
        double d0[]{
             1,  2,  3,  4,
             5,  6,  7,  8,
             9, 10, 11, 12,

            13, 14, 15, 16,
            17, 18, 19, 20,
            21, 22, 23, 24};
        // clang-format on
        unsigned int s1[]{1, 1, 1, 1};
        double d1[]{1};

        auto t0 = Tensor4D(s0, d0);
        auto t1 = Tensor4D(s1, d1);
        t0 += t1;
        for (auto i = 0u; i < sizeof(d0) / sizeof(*d0); ++i) {
            ASSERT(t0.data[i] == d0[i] + 1, "Every element of t0 should be incremented by 1 after adding t1 to it.");
        }
    }
}
