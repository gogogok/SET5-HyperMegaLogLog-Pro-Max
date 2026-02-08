#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include "RandomStreamGen.cpp"
#include "HashFuncGen.cpp"

static std::uint32_t topB(const std::uint32_t x, const int B) {
  return x >> (32 - B);
}

int main() {
  RandomStreamGen::Config cfg;
  cfg.stream_size = 100000;
  cfg.max_len = 30;
  cfg.seed = 42;

  const RandomStreamGen gen(cfg);
  const HashFuncGen hasher(777);

  const auto& stream = gen.stream();

  const std::vector Bs = {4, 5, 6, 7, 8};

  std::cout << "B\tm\tmin\tmax\tavg\n";

  for (int B : Bs) {
    const std::uint32_t m = 1u << B;
    std::vector<std::uint32_t> cnt(m, 0);

    for (const std::string& s : stream) {
      const std::uint32_t h = hasher(s);
      const std::uint32_t idx = topB(h, B);
      cnt[idx]++;
    }

    auto [mn, mx] = std::minmax_element(cnt.begin(), cnt.end());
    const double avg = static_cast<double>(stream.size()) / m;

    std::cout << B << "\t"
        << m << "\t"
        << *mn << "\t"
        << *mx << "\t"
        << avg << "\n";
  }
  std::cout << "Для выбора параметра B была проведена проверка равномерности распределения элементов по субпотокам для различных значений B. Для каждого B вычислялись минимальное, максимальное и среднее число элементов, попавших в субпотоки. Эксперименты показали, что при увеличении B элементы распределяются равномерно, без особенных перекосов между субпотоками.В качестве среднего между точностью оценки и потреблением памяти было выбрано значение B = 6";

  return 0;
}
