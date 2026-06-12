#include "utils.h"
#include <chrono>

namespace sac {

    static std::mt19937 &rng() {
        static thread_local std::mt19937 _rng((unsigned)std::chrono::high_resolution_clock::now().time_since_epoch().count());
        return _rng();
    }

    double rand_double() {
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        return dist(rng());
    }

    double rand_normal() {
        static thread_local std::normal_distribution<double> nd(0.0, 1.0);
        return nd(rng());
    }

    Vec vec_add(const Vec &a, const Vec &b) {
        Vec r(a.size());
        for (size_t i = 0; i < a.size(); ++i) r[i] = a[i] + b[i];
        return r;
    }
    Vec vec_sub(const Vec &a, const Vec &b) {
        Vec r(a.size());
        for (size_t i = 0; i < a.size(); ++i) r[i] = a[i] - b[i];
        return r;
    }
    Vec vec_mul(const Vec &a, double s) {
        Vec r(a.size());
        for (size_t i = 0; i < a.size(); ++i) r[i] = a[i] * s;
        return r;
    }
    double vec_dot(const Vec &a, const Vec &b) {
        double s = 0.0;
        for (size_t i = 0; i < a.size(); ++i) s += a[i] * b[i];
        return s;
    }

} // namespace sac
