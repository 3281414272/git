#ifndef MLP_HPP
#define MLP_HPP

#include "utils.h"
#include <vector>

namespace sac {

    // 非常简单的全连接层和 MLP 实现（支持前向与反向，适用于小规模网络）
    struct LinearLayer {
        int in, out;
        std::vector<double> W; // 行主序： out x in
        std::vector<double> b; // out
        std::vector<double> gradW;
        std::vector<double> gradb;
        LinearLayer(int in_, int out_);
        // 前向: input dim = in，返回 output dim = out
        Vec forward(const Vec &input);
        // 反向: upstream grad 输出维度 = out，输入 grad 返回时为输入维度
        Vec backward(const Vec &input, const Vec &grad_out);
        // 参数更新
        void sgd_update(double lr);
    };

    struct MLP {
        // 简单 MLP：Linear -> tanh -> Linear -> tanh -> Linear ... final no activation optional
        std::vector<LinearLayer> layers;
        bool last_activation; // 是否在最后一层使用 tanh
        MLP() = default;
        MLP(const std::vector<int> &sizes, bool last_act=true);
        Vec forward(const Vec &x);
        // 反向: loss_grad 对输出的梯度
        void backward(const Vec &x, const Vec &loss_grad);
        void sgd_update(double lr);
    };

} // namespace sac

#endif // MLP_HPP
