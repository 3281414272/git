#include "replay.h"
#include <algorithm>

namespace sac {

    ReplayBuffer::ReplayBuffer(size_t capacity) : cap(capacity) {}

    void ReplayBuffer::push(const Transition &t) {
        if (buf.size() >= cap) buf.pop_front();
        buf.push_back(t);
    }

    std::vector<Transition> ReplayBuffer::sample(size_t batch) {
        std::vector<Transition> out;
        size_t n = std::min(batch, buf.size());
        out.reserve(n);
        // 简单随机采样
        for (size_t i = 0; i < n; ++i) {
            size_t idx = (size_t)(rand_double() * buf.size());
            if (idx >= buf.size()) idx = buf.size() - 1;
            out.push_back(buf[idx]);
        }
        return out;
    }

    size_t ReplayBuffer::size() const { return buf.size(); }

} // namespace sac