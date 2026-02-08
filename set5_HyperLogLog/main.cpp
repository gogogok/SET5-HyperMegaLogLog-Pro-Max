 #include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_set>
#include "RandomStreamGen.cpp"
// #include "HashFuncGen.cpp"
// #include "HyperLogLog.cpp"
#include "HashFuncGen64.cpp"
#include "HyperLogLogplus.cpp"

int main() {
    const int B = 6;
    const int STREAMS = 5;
    const int STEP_PERCENT = 10;

    RandomStreamGen::Config cfg;
    cfg.stream_size = 20000;
    cfg.max_len = 30;

    HashFuncGen64 hasher(777);

    const std::vector<int> grid = RandomStreamGen::percentGrid(STEP_PERCENT);
    const std::size_t T = grid.size();

    std::vector<std::vector<double>> allNt(T);

    for (int s = 0; s < STREAMS; ++s) {
        cfg.seed = 1000 + s;
        RandomStreamGen gen(cfg);

        HyperLogLogplus hll(B);
        std::unordered_set<std::string> exact;
        exact.reserve(cfg.stream_size);

        std::ofstream out("stream64_" + std::to_string(s) + ".csv");
        out << "t_percent,processed,F0_exact,Nt_est\n";

        const auto& stream = gen.stream();
        std::size_t prev = 0;

        for (std::size_t ti = 0; ti < T; ++ti) {
            const int t = grid[ti];
            const std::size_t target =
                stream.size() * static_cast<std::size_t>(t) / 100;

            for (std::size_t i = prev; i < target; ++i) {
                const std::string& x = stream[i];
                exact.insert(x);
                hll.addHash(hasher(x));
            }
            prev = target;

            const std::size_t F0 = exact.size();
            const double Nt = hll.estimate();

            allNt[ti].push_back(Nt);

            out << t << ","
                << target << ","
                << F0 << ","
                << Nt << "\n";
        }

        out.close();
        std::cout << "stream_" << s << ".csv\n";
    }

    std::ofstream stats("stats64.csv");
    stats << "t_percent,E_Nt,sigma_Nt,E_plus_sigma,E_minus_sigma\n";

    for (std::size_t ti = 0; ti < T; ++ti) {
        const double mu = HyperLogLogplus::mean(allNt[ti]);
        const double sd = HyperLogLogplus::stdev_sample(allNt[ti]);
        const int t = grid[ti];

        stats << t << ","
              << mu << ","
              << sd << ","
              << (mu + sd) << ","
              << (mu - sd) << "\n";
    }

    stats.close();
    std::cout << "stats64.csv\n";
    std::cout << "Done.\n";

    return 0;
}
