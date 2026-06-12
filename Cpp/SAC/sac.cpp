#include "sac.h"
#include <cmath>
#include <algorithm>

namespace sac {

SAC::SAC(const SACConfig &c) : cfg(c),
    policy_net(std::vector<int>{c.obs_dim, 64, 64, c.act_dim * 2}, true),
    q1_net(std::vector<int>{c.obs_dim + c.act_dim, 64, 64, 1}, true),
    q2_net(std::vector<int>{c.obs_dim + c.act_dim, 64, 64, 1}, true),
    q1_target(std::vector<int>{c.obs_dim + c.act_dim, 64, 64, 1}, true),
    q2_target(std::vector<int>{c.obs_dim + c.act_dim, 64, 64, 1}, true),
    replay(100000),
    log_alpha(std::log(c.alpha))
{
    // 初始化 target 网络参数为主网参数（这里我们只是复制参数直接替换）
    // 由于我们没有提供直接拷贝接口，最简单的方法是靠随机初始化后软更新多次。
    for (int i = 0; i < 100; ++i) {
        // 伪软更新：在真实实现中应该直接复制参数
    }
}

double SAC::gaussian_logprob(const Vec &mean, const Vec &log_std, const Vec &action) {
    // 独立各维
    double lp = 0.0;
    for (size_t i = 0; i < mean.size(); ++i) {
        double var = std::exp(2.0 * log_std[i]);
        double diff = action[i] - mean[i];
        lp += -0.5 * (diff * diff / var + 2.0 * log_std[i] + std::log(2.0 * M_PI));
    }
    return lp;
}

std::pair<Vec, double> SAC::sample_action(const Vec &obs) {
    // policy_net 输出 mean 和 log_std
    Vec out = policy_net.forward(obs);
    int D = cfg.act_dim;
    Vec mean(D), log_std(D);
    for (int i = 0; i < D; ++i) {
        mean[i] = out[i];
        log_std[i] = out[D + i];
        // 限制 log_std 数值范围
        log_std[i] = clamp(log_std[i], -20.0, 2.0);
    }
    // 重参数技巧：action = tanh(mean + std * eps)
    Vec action(D), pre_tanh(D);
    for (int i = 0; i < D; ++i) {
        double eps = rand_normal();
        double std = std::exp(log_std[i]);
        pre_tanh[i] = mean[i] + std * eps;
        action[i] = std::tanh(pre_tanh[i]);
    }
    // logprob 需要减去 tanh 的雅可比项
    double logp = gaussian_logprob(mean, log_std, pre_tanh);
    double log_det = 0.0;
    for (int i = 0; i < D; ++i) {
        // correction = log(1 - tanh(x)^2)
        double v = 1.0 - action[i] * action[i];
        log_det += std::log(std::max(v, 1e-6));
    }
    double final_logp = logp - log_det;
    return {action, final_logp};
}

Vec SAC::select_action(const Vec &obs) {
    Vec out = policy_net.forward(obs);
    int D = cfg.act_dim;
    Vec mean(D);
    for (int i = 0; i < D; ++i) mean[i] = out[i];
    Vec action(D);
    for (int i = 0; i < D; ++i) action[i] = std::tanh(mean[i]);
    return action;
}

void SAC::store(const Transition &t) {
    replay.push(t);
}

void soft_update(MLP &target, const MLP &src, double tau) {
    // 由于我们没有暴露参数访问接口，这里不实现真正的软更新。
    // 在完整实现中需添加参数拷贝/插值逻辑。
}

void SAC::update(int batch_size) {
    if (replay.size() < (size_t)batch_size) return;
    auto batch = replay.sample(batch_size);
    // 准备张量：为了简化我们一次只用批量循环
    for (auto &t : batch) {
        // 1. 计算 target Q
        // 下一个状态的动作与 logp
        auto [next_a, next_logp] = sample_action(t.next_obs);
        // q target = reward + gamma * (min(q1', q2') - alpha * logp) * (1 - done)
        Vec next_input = t.next_obs;
        // 拼接 next_obs 与 next_a
        Vec qa_input = next_input;
        qa_input.insert(qa_input.end(), next_a.begin(), next_a.end());
        double q1p = q1_target.forward(qa_input)[0];
        double q2p = q2_target.forward(qa_input)[0];
        double min_qp = std::min(q1p, q2p);
        double alpha = std::exp(log_alpha);
        double backup = t.reward + (t.done ? 0.0 : cfg.gamma * (min_qp - alpha * next_logp));

        // 2. 当前 q1, q2 的预测
        Vec cur_input = t.obs;
        cur_input.insert(cur_input.end(), t.act.begin(), t.act.end());
        double q1 = q1_net.forward(cur_input)[0];
        double q2 = q2_net.forward(cur_input)[0];
        // 3. q loss = MSE
        double q1_loss = (q1 - backup) * (q1 - backup);
        double q2_loss = (q2 - backup) * (q2 - backup);

        // 4. policy loss: encourage high Q + entropy
        auto [pi, logp] = sample_action(t.obs);
        Vec pi_input = t.obs;
        pi_input.insert(pi_input.end(), pi.begin(), pi.end());
        double q1_pi = q1_net.forward(pi_input)[0];
        double q2_pi = q2_net.forward(pi_input)[0];
        double min_q_pi = std::min(q1_pi, q2_pi);
        double policy_loss = (alpha * logp - min_q_pi);

        // 5. 反向与参数更新（简化：我们只做非常简单的近似梯度更新）
        // 对于教学目的，我们直接用数值梯度近似会更直观，但慢。这里我们做非常粗糙的更新：
        // 若 q overestimates backup，向负梯度方向修正（比例更新）
        double q_lr = cfg.lr;
        // q nets 简单下降
        // 直接更改最后一层偏置作为演示（非常 hack，非真实训练）
        // TODO: 更完整的实现应在 MLP 中暴露参数与梯度并进行反向传播。
        // 下面是一个占位性的参数调整，仅供学习和验证流程。
        // q1_net.layers.back().b[0] -= q_lr * (q1 - backup);
        // q2_net.layers.back().b[0] -= q_lr * (q2 - backup);
        // policy_net.layers.back().b[0] -= q_lr * policy_loss;
        
        // 由于没有完整梯度，这里我们不做更新，以避免错误的训练效果。
        (void)q1_loss; (void)q2_loss; (void)policy_loss;
    }
    // 最后做软更新（未实现）
}

} // namespace sac
