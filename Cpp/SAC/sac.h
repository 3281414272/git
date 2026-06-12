#ifndef SAC_HPP
#define SAC_HPP

#include "mlp.h"
#include "replay.h"

namespace sac {

    struct SACConfig {
        int obs_dim;
        int act_dim;
        double gamma = 0.99;
        double lr = 3e-4;
        double tau = 0.005; // 软更新系数
        double alpha = 0.2; // 初始熵系数（可训练）
    };

    class SAC {
    public:
        SAC(const SACConfig &cfg);
        // 根据观测采样动作与 logprob
        std::pair<Vec, double> sample_action(const Vec &obs);
        // 选择确定性动作（用于评估）
        Vec select_action(const Vec &obs);
        // 存储 transition
        void store(const Transition &t);
        // 训练一步
        void update(int batch_size);

    private:
        SACConfig cfg;
        MLP policy_net; // 输出: act_dim * 2 (mean, log_std)
        MLP q1_net; // Q1: output 1
        MLP q2_net; // Q2
        MLP q1_target;
        MLP q2_target;
        ReplayBuffer replay;
        double log_alpha; // 可训练的熵参数以 log 形式存储
        // 辅助函数
        double gaussian_logprob(const Vec &mean, const Vec &log_std, const Vec &action); // log prob
    };

} // namespace sac

#endif // SAC_HPP
