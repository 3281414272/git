#include "mlp.h"
#include <cmath>
#include <algorithm>

namespace sac {

static double tanh_act(double x) { return std::tanh(x); }
static double tanh_deriv(double y) { return 1.0 - y * y; } // 以 y = tanh(x)

LinearLayer::LinearLayer(int in_, int out_) : in(in_), out(out_) {
    W.resize(out * in);
    b.resize(out);
    gradW.resize(out * in);
    gradb.resize(out);
    // Xavier 初始化
    double scale = std::sqrt(2.0 / (in + out));
    for (auto &v : W) v = rand_normal() * scale;
    for (auto &v : b) v = 0.0;
}

Vec LinearLayer::forward(const Vec &input) {
    Vec outv(out);
    for (int i = 0; i < out; ++i) {
        double s = b[i];
        for (int j = 0; j < in; ++j) s += W[i * in + j] * input[j];
        outv[i] = s;
    }
    return outv;
}

Vec LinearLayer::backward(const Vec &input, const Vec &grad_out) {
    // grad_out: dL/dy (size out), compute dL/dx and accumulate gradW, gradb
    Vec grad_in(in);
    for (int i = 0; i < out; ++i) {
        double go = grad_out[i];
        gradb[i] += go;
        for (int j = 0; j < in; ++j) {
            gradW[i * in + j] += go * input[j];
            grad_in[j] += W[i * in + j] * go;
        }
    }
    return grad_in;
}

void LinearLayer::sgd_update(double lr) {
    for (size_t i = 0; i < W.size(); ++i) {
        W[i] -= lr * gradW[i];
        gradW[i] = 0.0;
    }
    for (size_t i = 0; i < b.size(); ++i) {
        b[i] -= lr * gradb[i];
        gradb[i] = 0.0;
    }
}

MLP::MLP(const std::vector<int> &sizes, bool last_act) : last_activation(last_act) {
    // sizes: e.g. {obs, 64, 64, out}
    for (size_t i = 0; i + 1 < sizes.size(); ++i) {
        layers.emplace_back(sizes[i], sizes[i+1]);
    }
}

Vec MLP::forward(const Vec &x) {
    Vec cur = x;
    for (size_t i = 0; i < layers.size(); ++i) {
        cur = layers[i].forward(cur);
        bool is_last = (i + 1 == layers.size());
        if (!is_last || last_activation) {
            for (double &v : cur) v = tanh_act(v);
        }
    }
    return cur;
}

void MLP::backward(const Vec &x, const Vec &loss_grad) {
    // 为了实现反向传播，我们需要缓存每层的输入与激活值。
    // 为简化，我们重新进行一次前向并保存每层输入/输出。
    std::vector<Vec> inputs(layers.size()+1);
    inputs[0] = x;
    for (size_t i = 0; i < layers.size(); ++i) {
        inputs[i+1] = layers[i].forward(inputs[i]);
        bool is_last = (i + 1 == layers.size());
        if (!is_last || last_activation) {
            for (double &v : inputs[i+1]) v = std::tanh(v);
        }
    }
    // 从后向前传播
    Vec grad = loss_grad;
    for (int i = (int)layers.size() - 1; i >= 0; --i) {
        // 如果本层后有激活，乘以激活导数
        bool is_last = (i + 1 == (int)layers.size());
        if (!is_last || last_activation) {
            for (size_t k = 0; k < grad.size(); ++k) {
                double out_val = inputs[i+1][k]; // 这里存的是激活后的值
                grad[k] *= tanh_deriv(out_val);
            }
        }
        // 调用线性层反向，得到上游梯度
        grad = layers[i].backward(inputs[i], grad);
    }
}

void MLP::sgd_update(double lr) {
    for (auto &l : layers) l.sgd_update(lr);
}

} // namespace sac
