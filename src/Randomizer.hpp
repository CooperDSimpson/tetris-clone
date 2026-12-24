/*
    ============================================================
        rng.hpp - Single Header High Performance RNG Library
    ============================================================

    Features:
    - Header-only
    - Fast default engine (xoshiro256++)
    - Optional std::mt19937_64
    - Optional hardware entropy seeding
    - Optional deterministic seeding
    - Integer ranges
    - Floating point ranges
    - Boolean chance rolls
    - Vector shuffle
    - Random element selection
    - UUID generation
    - Normal distribution
    - Thread-local global RNG
    - Compile-time engine selection
    - Zero dependencies beyond STL

    Usage:

        #define RNG_IMPLEMENTATION
        #include "rng.hpp"

        rng::Random r;

        int x = r.range(1, 10);
        float y = r.frange(0.0f, 1.0f);

        if(r.chance(0.25))
        {
            // 25%
        }

        auto uuid = r.uuid();

    ============================================================
*/

#pragma once

#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <limits>
#include <random>
#include <string>
#include <thread>
#include <type_traits>
#include <vector>
#include <algorithm>

namespace rng {

    // ============================================================
    // ENGINE TYPES
    // ============================================================

    enum class EngineType {
        XOSHIRO256PP,
        MT19937_64
    };

    enum class SeedMode {
        PSEUDO_RANDOM,
        TRUE_RANDOM
    };

    // ============================================================
    // SPLITMIX64
    // ============================================================

    class SplitMix64 {
    public:
        static inline uint64_t next(uint64_t& state) {
            uint64_t z = (state += 0x9e3779b97f4a7c15ULL);

            z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
            z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;

            return z ^ (z >> 31);
        }
    };

    // ============================================================
    // XOSHIRO256++
    // Extremely fast high quality RNG
    // ============================================================

    class Xoshiro256PP {
    private:
        uint64_t s[4];

        static inline uint64_t rotl(const uint64_t x, int k) {
            return (x << k) | (x >> (64 - k));
        }

    public:

        Xoshiro256PP() {
            seed();
        }

        explicit Xoshiro256PP(uint64_t value) {
            seed(value);
        }

        inline void seed(uint64_t value) {
            uint64_t sm = value;

            for(int i = 0; i < 4; i++) {
                s[i] = SplitMix64::next(sm);
            }
        }

        inline void seed() {
            std::random_device rd;

            uint64_t seed_value =
                (static_cast<uint64_t>(rd()) << 32)
                | rd();

            seed(seed_value);
        }

        inline uint64_t next() {

            const uint64_t result =
                rotl(s[0] + s[3], 23) + s[0];

            const uint64_t t = s[1] << 17;

            s[2] ^= s[0];
            s[3] ^= s[1];
            s[1] ^= s[2];
            s[0] ^= s[3];

            s[2] ^= t;

            s[3] = rotl(s[3], 45);

            return result;
        }
    };

    // ============================================================
    // RANDOM CLASS
    // ============================================================

    class Random {
    private:

        EngineType engine_type;

        Xoshiro256PP xoshiro;
        std::mt19937_64 mt;

        inline uint64_t raw() {

            switch(engine_type) {

                case EngineType::XOSHIRO256PP:
                    return xoshiro.next();

                case EngineType::MT19937_64:
                    return mt();

                default:
                    return xoshiro.next();
            }
        }

        static inline uint64_t pseudo_seed() {

            uint64_t time =
                static_cast<uint64_t>(
                    std::chrono::high_resolution_clock::now()
                    .time_since_epoch()
                    .count()
                );

            uint64_t thread =
                static_cast<uint64_t>(
                    std::hash<std::thread::id>{}(
                        std::this_thread::get_id()
                    )
                );

            return time ^ thread;
        }

        static inline uint64_t true_seed() {

            std::random_device rd;

            uint64_t seed =
                (static_cast<uint64_t>(rd()) << 32)
                | rd();

            return seed;
        }

    public:

        // ========================================================
        // CONSTRUCTORS
        // ========================================================

        Random(
            EngineType engine = EngineType::XOSHIRO256PP,
            SeedMode seed_mode = SeedMode::PSEUDO_RANDOM
        ) : engine_type(engine)
        {
            uint64_t seed =
                (seed_mode == SeedMode::TRUE_RANDOM)
                ? true_seed()
                : pseudo_seed();

            set_seed(seed);
        }

        Random(
            uint64_t seed,
            EngineType engine = EngineType::XOSHIRO256PP
        ) : engine_type(engine)
        {
            set_seed(seed);
        }

        // ========================================================
        // SEEDING
        // ========================================================

        inline void set_seed(uint64_t seed) {

            xoshiro.seed(seed);
            mt.seed(seed);
        }

        // ========================================================
        // RAW
        // ========================================================

        inline uint64_t next_u64() {
            return raw();
        }

        inline uint32_t next_u32() {
            return static_cast<uint32_t>(raw());
        }

        // ========================================================
        // INTEGER RANGE
        // ========================================================

        template<typename T>
        inline T range(T min, T max) {

            static_assert(std::is_integral_v<T>);

            if(min > max)
                std::swap(min, max);

            uint64_t span =
                static_cast<uint64_t>(max) -
                static_cast<uint64_t>(min) + 1ULL;

            return static_cast<T>(
                min + (raw() % span)
            );
        }

        // ========================================================
        // FLOAT RANGE
        // ========================================================

        template<typename T>
        inline T frange(T min, T max) {

            static_assert(std::is_floating_point_v<T>);

            if(min > max)
                std::swap(min, max);

            constexpr long double INV =
                1.0L /
                static_cast<long double>(
                    std::numeric_limits<uint64_t>::max()
                );

            long double t =
                static_cast<long double>(raw()) * INV;

            return static_cast<T>(
                min + (max - min) * t
            );
        }

        // ========================================================
        // CHANCE
        // ========================================================

        inline bool chance(double probability) {

            if(probability <= 0.0)
                return false;

            if(probability >= 1.0)
                return true;

            return frange<double>(0.0, 1.0) < probability;
        }

        // ========================================================
        // NORMAL DISTRIBUTION
        // ========================================================

        inline double normal(
            double mean = 0.0,
            double stddev = 1.0
        ) {
            std::normal_distribution<double> dist(mean, stddev);

            return dist(mt);
        }

        // ========================================================
        // RANDOM ELEMENT
        // ========================================================

        template<typename T>
        inline T& element(std::vector<T>& vec) {

            size_t index =
                range<size_t>(0, vec.size() - 1);

            return vec[index];
        }

        template<typename T>
        inline const T& element(const std::vector<T>& vec) const {

            size_t index =
                const_cast<Random*>(this)
                ->range<size_t>(0, vec.size() - 1);

            return vec[index];
        }

        // ========================================================
        // SHUFFLE
        // ========================================================

        template<typename T>
        inline void shuffle(std::vector<T>& vec) {

            for(size_t i = vec.size() - 1; i > 0; --i) {

                size_t j =
                    range<size_t>(0, i);

                std::swap(vec[i], vec[j]);
            }
        }

        // ========================================================
        // UUID
        // ========================================================

        inline std::string uuid() {

            static constexpr char hex[] =
                "0123456789abcdef";

            std::string out;
            out.reserve(36);

            for(int i = 0; i < 36; i++) {

                switch(i) {

                    case 8:
                    case 13:
                    case 18:
                    case 23:
                        out += '-';
                        break;

                    default: {
                        uint8_t v =
                            range<uint8_t>(0, 15);

                        out += hex[v];
                    }
                }
            }

            return out;
        }
    };

    // ============================================================
    // THREAD LOCAL GLOBAL RNG
    // ============================================================

    inline Random& global() {

        thread_local Random rng;

        return rng;
    }

    // ============================================================
    // FREE FUNCTIONS
    // ============================================================

    template<typename T>
    inline T range(T min, T max) {
        return global().range(min, max);
    }

    template<typename T>
    inline T frange(T min, T max) {
        return global().frange(min, max);
    }

    inline bool chance(double probability) {
        return global().chance(probability);
    }

} // namespace rng

