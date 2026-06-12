#include <iostream>
#include "sac.h"

using namespace sac;

// 一个非常简单的 1D 连续环境：目标位置为 0，状态为当前位置 x，动作为加速度 a（在 [-1,1]），目标是把 x 变为 0
struct PointEnv {
    double x;
    double dt = 0.1;
    PointEnv() { reset(); }
    Vec reset() { x = (rand_double() - 0.5) * 2.0; return {x}; }
    // step 返回 (next_obs, reward, done)
    std::tuple<Vec,double,bool> step(const Vec &action) {
        double a = clamp(action[0], -1.0, 1.0);
        // 简单动力学：x <- x + a * dt
        x += a * dt;
        double reward = - (x * x) - 0.1 * (a * a); // 惩罚偏离与动作
        bool done = false;
        return {{x}, reward, done};
    }
};

int main() {
    std::cout << "SAC demo (简化版)\n";
    SACConfig cfg;
    cfg.obs_dim = 1;
    cfg.act_dim = 1;
    SAC agent(cfg);
    PointEnv env;
    int epochs = 2000;
    int steps_per_epoch = 50;
    for (int ep = 0; ep < epochs; ++ep) {
        Vec obs = env.reset();
        double ep_ret = 0.0;
        for (int t = 0; t < steps_per_epoch; ++t) {
            auto [act, logp] = agent.sample_action(obs);
            auto [next_obs, reward, done] = env.step(act);
            Transition tr{obs, act, reward, next_obs, done};
            agent.store(tr);
            agent.update(32);
            obs = next_obs;
            ep_ret += reward;
            if (done) break;
        }
        if (ep % 100 == 0) std::cout << "ep=" << ep << " ret=" << ep_ret << " replay_size=" << agent.replay.size() << "\n";
    }
    std::cout << "训练结束（注意：此实现为教学示例，参数未真正更新）。\n";
    return 0;
}
