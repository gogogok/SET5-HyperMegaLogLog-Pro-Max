#include <random>
#include <string>

class HashFuncGen {
public:
    explicit HashFuncGen(const std::uint32_t seed = 0) : seed_(seed == 0 ? randomSeed32() : seed) {}

    std::uint32_t seed() const {
        return seed_;
    }

    std::uint32_t operator()(const std::string& s) const {
        return murmurHash(s.data(), static_cast<int>(s.size()), seed_);
    }

private:
    static std::uint32_t randomSeed32() {
        std::random_device rd;
        return rd();
    }

    static void mmix(unsigned int &h, unsigned int k, unsigned int m, int r)
    {
        k *= m;
        k ^= k >> r;
        k *= m;
        h *= m;
        h ^= k;
    }

    //mur mur hash из википедии
    static std::uint32_t murmurHash ( const void * key, int len, unsigned int seed )
    {
        const unsigned int m = 0x5bd1e995;
        constexpr int r = 24;
        unsigned int l = len;

        const auto * data = static_cast<const unsigned char *>(key);

        unsigned int h = seed;
        unsigned int k;

        while(len >= 4)
        {
            k = *(unsigned int*)data;
            mmix(h, k, m, r);

            data += 4;
            len -= 4;
        }

        unsigned int t = 0;

        switch(len)
        {
            case 3: t ^= data[2] << 16;
            case 2: t ^= data[1] << 8;
            case 1: t ^= data[0];
            default: ;
        };

        mmix(h, t, m, r);
        mmix(h, l, m, r);

        h ^= h >> 13;
        h *= m;
        h ^= h >> 15;

        return h;
    }

    std::uint32_t seed_;
};
