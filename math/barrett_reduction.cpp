struct barret {
    uint32_t n;
    uint64_t f;

    // Default constructor (useful if you need to declare the struct globally before reading the mod)
    barret() : n(1), f(0) {} 

    // Constructor that precomputes the magic multiplier at runtime
    barret(uint32_t mod) : n(mod) {
        f = (uint64_t)(((__uint128_t)1 << 64) / n);
    }

    [[nodiscard]]
    uint32_t reduce(uint64_t x) const {
        uint64_t q = (uint64_t)(((__uint128_t)x * f) >> 64);
        uint32_t r = x - q * n;
        return r < n ? r : r - n;
    }

    [[nodiscard]]
    uint32_t multiply(uint32_t x, uint32_t y) const {
        return reduce((uint64_t)x * y);
    }
};