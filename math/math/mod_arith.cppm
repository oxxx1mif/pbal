/*
  Copyright 2026 Gleb Obitotsky

  Licensed under the Apache License, Version 2.0 (the "License");
  you may not use this file except in compliance with the License.
  You may obtain a copy of the License at

  http://www.apache.org/licenses/LICENSE-2.0

  Unless required by applicable law or agreed to in writing, software
  distributed under the License is distributed on an "AS IS" BASIS,
  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  See the License for the specific language governing permissions and
  limitations under the License.
 */

// math/math/mod_arith.cppm

module;

#include <stdckdint.h>

#include <cassert>
#include <cstddef>

export module pbal.math.mod_arith;

import std;

export namespace pbal::math {

static_assert(sizeof(__uint128_t) == 16);

inline constexpr std::uint32_t MOD_MAX_BITS = 30U;
inline constexpr std::uint32_t MOD_MAX_VAL = (1U << MOD_MAX_BITS);
inline constexpr std::uint32_t MOD_MIN_VAL = 3U;

struct alignas(16) Modulus {
  std::uint64_t mu;     ///< floor(2^64 / p)
  std::uint32_t p;      ///< (p < 2^30)
  std::uint32_t two_p;  ///< (p * 2)

  /**
   * @brief Modulus constructor
   * @param prime_val a prime number (prime_val > 0 and prime_val < MOD_MAX_VAL)
   */
  [[nodiscard]] static consteval Modulus make(
      std::uint32_t prime_val) noexcept {
    return Modulus{
        .mu = static_cast<std::uint64_t>((__uint128_t{1} << 64U) / prime_val),
        .p = prime_val,
        .two_p = prime_val * 2U,
    };
  }
};

static_assert(sizeof(Modulus) == 16);
static_assert(alignof(Modulus) == 16);
static_assert(offsetof(Modulus, mu) == 0);
static_assert(offsetof(Modulus, p) == 8);
static_assert(offsetof(Modulus, two_p) == 12);

struct alignas(8) NttRoot {
  std::uint32_t zeta;        ///< root of unity modulo p
  std::uint32_t zeta_prime;  /// floor(zeta * 2^32 / p)

  /**
   * @brief NttRoot constructor
   * @param zeta_val root of unity (0 <= zeta_val < prime_val)
   * @param prime_val prime modulus (p > 0)
   */
  [[nodiscard]] static consteval NttRoot make(
      std::uint32_t zeta_val, std::uint32_t prime_val) noexcept {
    return NttRoot{
        .zeta = zeta_val,
        .zeta_prime = static_cast<std::uint32_t>(
            (static_cast<std::uint64_t>(zeta_val) << 32U) / prime_val),
    };
  }
};

static_assert(sizeof(NttRoot) == 8);
static_assert(alignof(NttRoot) == 8);
static_assert(offsetof(NttRoot, zeta) == 0);
static_assert(offsetof(NttRoot, zeta_prime) == 4);

struct PrimeSpec {
  Modulus mod;               ///< modulus data
  std::uint32_t g;           ///< primitive root modulo p
  std::uint32_t max_log2_n;  ///< 2^(max_log2_n + 1) | (p - 1)

  /**
   * @brief PrimeSpec constructor
   * @param prime_val Proth prime p = c * 2^n + 1 (3 <= prime_val < MOD_MAX_VAL)
   * @param g_val primitive root modulo p (2 <= g_val < prime_val)
   * @param max_log2_n_val max log2(N) such that 2^(max_log2_n_val + 1) | (p -
   * 1)
   */
  [[nodiscard]] static consteval PrimeSpec make(
      std::uint32_t prime_val, std::uint32_t g_val,
      std::uint32_t max_log2_n_val) noexcept {
    return PrimeSpec{
        .mod = Modulus::make(prime_val),
        .g = g_val,
        .max_log2_n = max_log2_n_val,
    };
  }
};

static_assert(sizeof(PrimeSpec) == 32);
static_assert(alignof(PrimeSpec) == 16);
static_assert(offsetof(PrimeSpec, g) == 16);
static_assert(offsetof(PrimeSpec, max_log2_n) == 20);

}  // namespace pbal::math
