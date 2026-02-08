#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

class RandomStreamGen {
public:

    const std::string alphabet ="abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";

    struct Config {
        std::size_t stream_size = 100000;
        std::size_t max_len = 30;
        std::uint64_t seed = 0;
    };

    explicit RandomStreamGen(const Config& cfg)
        : cfg_(cfg),
          rng_(initSeed(cfg.seed)),
          len_dist_(1, static_cast<int>(cfg.max_len)),
          char_dist_(0, static_cast<int>(alphabet.size() - 1)) {
        if (cfg_.max_len == 0 || cfg_.max_len > 30) {
            throw std::invalid_argument("");
        }
        generate();
    }

    const std::vector<std::string>& stream() const {
        return stream_;
    }

    //Вернуть первые % элементов (момент времени t)
    std::vector<std::string> prefixByPercent(const int percent) const {
        if (percent < 0 || percent > 100) {
            throw std::invalid_argument("");
        }
        const std::size_t k = stream_.size() * static_cast<std::size_t>(percent) / 100;
        return {stream_.begin(), stream_.begin() + static_cast<std::ptrdiff_t>(k)};
    }

    //Вернуть первые k элементов
    std::vector<std::string> prefixByCount(std::size_t k) const {
        k = std::min(k, stream_.size());
        return {stream_.begin(), stream_.begin() + static_cast<std::ptrdiff_t>(k)};
    }

    static std::vector<int> percentGrid(int step_percent) {
        if (step_percent <= 0 || step_percent > 100) {
            throw std::invalid_argument("");
        }
        std::vector<int> grid;
        for (int p = step_percent; p <= 100; p += step_percent) {
            grid.push_back(p);
        }
        if (grid.empty() || grid.back() != 100) {
            grid.push_back(100);
        }
        return grid;
    }

private:
    static std::uint64_t initSeed(std::uint64_t user_seed) {
        if (user_seed != 0) {
            return user_seed;
        }
        std::random_device rd;
        const std::uint64_t a = rd();
        const std::uint64_t b = rd();
        return a << 32 ^ b;
    }


    std::string genOne() {
        const int len = len_dist_(rng_);
        std::string s;
        s.reserve(static_cast<std::size_t>(len));
        for (int i = 0; i < len; ++i) {
            s.push_back(alphabet[static_cast<std::size_t>(char_dist_(rng_))]);
        }
        return s;
    }

    void generate() {
        stream_.clear();
        stream_.reserve(cfg_.stream_size);
        for (std::size_t i = 0; i < cfg_.stream_size; ++i) {
            stream_.push_back(genOne());
        }
    }

    Config cfg_;
    std::mt19937_64 rng_;
    std::uniform_int_distribution<> len_dist_;
    std::uniform_int_distribution<> char_dist_;
    std::vector<std::string> stream_;
};
