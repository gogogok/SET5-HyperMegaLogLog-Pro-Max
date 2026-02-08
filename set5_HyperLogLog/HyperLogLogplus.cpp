#include <cstdint>
#include <vector>
#include <cmath>
#include <algorithm>

class HyperLogLogplus {
public:
    explicit HyperLogLogplus(int B)
        : B_(B), m_(1u << B), registers_(m_, 0)
    {
        //разумные рамки
        if (B_ < 4 || B_ > 20) {
            throw std::invalid_argument("Не");
        }
    }

    void clear() {
        std::ranges::fill(registers_, 0);
    }

    void addHash(const std::uint64_t x) {
        const std::uint32_t idx = indexFromHash(x);
        const std::uint8_t r = rhoFromHash(x);
        if (r > registers_[idx]) {
            registers_[idx] = r;
        }
    }

    double estimate() const {
        const double alpha = alpha_m(m_);

        double sum = 0.0;

        for (std::uint32_t i = 0; i < m_; ++i) {
            sum += std::ldexp(1.0, -static_cast<int>(registers_[i]));
        }

        double raw = alpha * static_cast<double>(m_) * static_cast<double>(m_) / sum;
        return raw;
    }

    int B() const {
        return B_;
    }
    std::uint32_t m() const {
        return m_;
    }

    //E(Nt)
    static double mean(const std::vector<double>& v) {
        double s = 0;
        for (double x : v) s += x;
        return s / static_cast<double>(v.size());
    }

    //среднее отклонение
    static double stdev_sample(const std::vector<double>& v) {
        double mu = mean(v);
        double ss = 0;
        for (double x : v) {
            double d = x - mu;
            ss += d * d;
        }
        return sqrt(ss / static_cast<double>(v.size() - 1));
    }

private:
    std::uint32_t indexFromHash(std::uint64_t x) const {
        return static_cast<std::uint32_t>(x >> (64 - B_));
    }

    std::uint8_t rhoFromHash(std::uint64_t x) const {
        std::uint64_t w = x << B_;
        const int remaining = 64 - B_;

        if (w == 0) {
            return static_cast<std::uint8_t>(remaining + 1);
        }

        int leading = 0;
        for (int i = 0; i < remaining; ++i) {
            if ((w & 1ull << (63 - i)) != 0) {
                break;
            }
            ++leading;
        }
        return static_cast<std::uint8_t>(leading + 1);
    }

    //из семинара
    static double alpha_m(std::uint32_t m) {
        if (m == 16) return 0.673;
        if (m == 32) return 0.697;
        if (m == 64) return 0.709;
        return 0.7213 / (1.0 + 1.079 / static_cast<double>(m));
    }

    int B_;
    std::uint32_t m_;
    std::vector<std::uint8_t> registers_;
};
