#ifndef REPLAY_HPP
#define REPLAY_HPP

#include "utils.h"
#include <deque>

namespace sac {

    struct Transition {
        Vec obs;
        Vec act;
        double reward;
        Vec next_obs;
        bool done;
    };

    class ReplayBuffer {
    public:
        ReplayBuffer(size_t capacity);
        void push(const Transition &t);
        std::vector<Transition> sample(size_t batch);
        size_t size() const;
    private:
        std::deque<Transition> buf;
        size_t cap;
    };

} // namespace sac

#endif // REPLAY_HPP
