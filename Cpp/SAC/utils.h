#ifndef UTILS_HPP
#define UTILS_HPP

#include <vector>
#include <random>
#include <cmath>

namespace sac {

    // 随机数工具
    double rand_double();

    // 正态分布采样
    double rand_normal();

    // clamp
    inline double clamp(double x, double a, double b) { return x < a ? a : (x > b ? b : x); }

    // 简单向量操作
    using Vec = std::vector<double>;
    Vec vec_add(const Vec &a, const Vec &b);
    Vec vec_sub(const Vec &a, const Vec &b);
    Vec vec_mul(const Vec &a, double s);
    double vec_dot(const Vec &a, const Vec &b);

} // namespace sac

#endif // UTILS_HPP
