//-----------------------------------------------------------------------------
//
// Source code for PBAL
// Copyright (c) Gleb Obitotsky 2026
// SPDX-License-Identifier: Apache-2.0
// See the "license.txt" file
//
//-----------------------------------------------------------------------------
//
// math/math/mod_arith.cppm
//
//----------------------------------------------------------------------------

module;

#include <stdckdint.h>

#include <cassert>
#include <concepts>
#include <cstddef>
#include <type_traits>
//#include <type_traits>

export module pbal.math.mod_arith;

import std;

export namespace pbal::math {

static_assert(sizeof(__uint128_t) == 16);

inline constexpr std::uint32_t MOD_MAX_BITS = 30U;
inline constexpr std::uint32_t MOD_MAX_VAL = (1U << MOD_MAX_BITS);
inline constexpr std::uint32_t MOD_MIN_VAL = 3U;

struct alignas(16) Modulus {
  std::uint64_t mu{};    ///< floor(2^64 / p)
  std::uint32_t p{};     ///< (p < 2^30)
  std::uint32_t two_p{}; ///< (p * 2)

  /**
   * @brief Modulus constructor
   * @param prime_val a prime number (prime_val > 0 and prime_val < MOD_MAX_VAL)
   */
  consteval explicit Modulus(std::uint32_t prime_val) noexcept
      : mu{static_cast<std::uint64_t>((__uint128_t{1} << 64U) / prime_val)},
        p{prime_val}, two_p{prime_val * 2U} {
    assert(is_valid() && "Invalid prime_val");
  }

  [[nodiscard]] constexpr bool is_valid() const noexcept {
    if (p < MOD_MIN_VAL || p >= MOD_MAX_VAL) {
      return false;
    }

    if ((p & 1U) == 0U) {
      return false;
    }
    if (two_p != p * 2U) {
      return false;
    }

    constexpr __uint128_t TWO_POW_64 = __uint128_t{1} << 64U;
    const auto p_wide = static_cast<__uint128_t>(p);
    const auto mu_wide = static_cast<__uint128_t>(mu);

    return (mu_wide * p_wide <= TWO_POW_64) &&
           ((mu_wide + 1U) * p_wide > TWO_POW_64);
  }

  friend constexpr bool operator==(const Modulus &, const Modulus &) = default;
};

static_assert(sizeof(Modulus) == 16);
static_assert(alignof(Modulus) == 16);
static_assert(std::is_trivially_copyable_v<Modulus>);
static_assert(offsetof(Modulus, mu) == 0);
static_assert(offsetof(Modulus, p) == 8);
static_assert(offsetof(Modulus, two_p) == 12);

struct alignas(8) NttRoot {
  std::uint32_t zeta{};       ///< root of unity modulo p
  std::uint32_t zeta_prime{}; ///< floor(zeta * 2^32 / p)

  /**
   * @brief NttRoot constructor
   * @param zeta_val root of unity (0 <= zeta_val < mod.p)
   * @param mod prime modulus structure
   */
  consteval NttRoot(std::uint32_t zeta_val, Modulus mod) noexcept
      : zeta{zeta_val},
        zeta_prime{static_cast<std::uint32_t>((
            static_cast<std::uint64_t>(zeta_val) << 32U) / mod.p)} {
    assert(mod.is_valid() && "Invalid mod");
    assert(zeta_val < mod.p && "Root of unity must be canonical (<p)");
  }

  friend constexpr bool operator==(const NttRoot &, const NttRoot &) = default;
};

static_assert(sizeof(NttRoot) == 8);
static_assert(alignof(NttRoot) == 8);
static_assert(std::is_trivially_copyable_v<NttRoot>);
static_assert(offsetof(NttRoot, zeta) == 0);
static_assert(offsetof(NttRoot, zeta_prime) == 4);

struct PrimeSpec {
  Modulus mod;                ///< modulus data
  std::uint32_t g{};          ///< primitive root modulo p
  std::uint32_t max_log2_n{}; ///< 2^(max_log2_n + 1) | (p - 1)

  /**
   * @brief PrimeSpec constructor
   * @param prime_val Proth prime p = c * 2^n + 1 (3 <= prime_val <
   * MOD_MAX_VAL)
   * @param g_val primitive root modulo p (2 <= g_val < prime_val)
   * @param max_log2_n_val max log2(N) such that 2^(max_log2_n_val + 1) | (p -
   * 1)
   */
  consteval PrimeSpec(std::uint32_t prime_val, std::uint32_t g_val,
                      std::uint32_t max_log2_n_val) noexcept
      : mod{prime_val}, g{g_val}, max_log2_n{max_log2_n_val} {
    assert(is_valid() && "Invalid PrimeSpec");
  }

  [[nodiscard]] constexpr bool is_valid() const noexcept {
    if (!mod.is_valid() || g < 2U || g >= mod.p) {
      return false;
    }
    return static_cast<std::uint32_t>(std::countr_zero(mod.p - 1U)) >=
           (max_log2_n + 1U);
  }

  friend constexpr bool operator==(const PrimeSpec &,
                                   const PrimeSpec &) = default;
};

static_assert(sizeof(PrimeSpec) == 32);
static_assert(alignof(PrimeSpec) == 16);
static_assert(std::is_trivially_copyable_v<PrimeSpec>);
static_assert(offsetof(PrimeSpec, g) == 16);
static_assert(offsetof(PrimeSpec, max_log2_n) == 20);

template<typename T>
concept ModWorld = std::unsigned_integral<T> && !std::same_as<T, bool>;

template<typename M>
concept ModulusSpace = requires(const M& m) {
  {m.p} -> std::convertible_to<std::uint32_t>;
  {m.is_valid} -> std::convertible_to<bool>;
};

template<ModulusSpace M = Modulus, ModWorld T = std::uint32_t>
[[nodiscard]] constexpr T mod_add(T a, T b, const M& mod) noexcept {
  assert(mod.is_valid());
  assert(a < mod.p && b < mod.p);

  T p = static_cast<T>(mod.p);

  T sum{};
  [[maybe_unused]] const bool overflow = ckd_add(&sum, a, b);
  assert(!overflow);

  T res{};
  const bool borrow = ckd_sub(&res, sum, p);
  const T mask = static_cast<T>(0) - static_cast<T>(borrow);
  return static_cast<T>(res + (p & mask));
}

// TODO:

/*
inline constexpr PrimeSpec PRIME_998244353 =
    PrimeSpec::make(998244353U, 3U, 22U);
inline constexpr PrimeSpec PRIME_1004535809 =
    PrimeSpec::make(1004535809U, 3U, 20U);
inline constexpr PrimeSpec PRIME_469762049 =
    PrimeSpec::make(469762049U, 3U, 25U);

static_assert(PRIME_998244353.mod_is_valid());
static_assert(PRIME_469762049.mod_is_valid());
static_assert(PRIME_1004535809.mod_is_valid());

inline constexpr std::size_t RNS_NUM_MODULI = 3U;
inline constexpr std::uint32_t RNS_MAX_LOG2_N = 20U;

inline constexpr std::array<PrimeSpec, RNS_NUM_MODULI> RNS_PRIMES = {
    PRIME_998244353,
    PRIME_1004535809,
    PRIME_469762049,
};

inline constexpr __uint128_t RNS_MODULI_PRODUCT =
    static_cast<__uint128_t>(PRIME_998244353.mod.p) *
    static_cast<__uint128_t>(PRIME_1004535809.mod.p) *
    static_cast<__uint128_t>(PRIME_469762049.mod.p);

static_assert(PRIME_998244353.mod.p != PRIME_1004535809.mod.p &&
              PRIME_1004535809.mod.p != PRIME_469762049.mod.p &&
              PRIME_998244353.mod.p != PRIME_469762049.mod.p);
static_assert(RNS_MAX_LOG2_N <= PRIME_998244353.max_log2_n &&
              RNS_MAX_LOG2_N <= PRIME_1004535809.max_log2_n &&
              RNS_MAX_LOG2_N <= PRIME_469762049.max_log2_n);
static_assert(RNS_MODULI_PRODUCT > (__uint128_t{1} << 88U));

*/

/**
 * @brief (a + b) mod p
 * @param a first operand (0 <= a < mod.p)
 * @param b second operand (0 <= b < mod.p)
 * @param mod validated prime modulus
 * @return canonical sum in [0, mod.p - 1]
 */
/*
constexpr std::uint32_t mod_add(std::uint32_t a, std::uint32_t b,
                                Modulus mod) noexcept {
  assert(mod.mod_is_valid());
  assert(a < mod.p && b < mod.p);

  std::uint32_t sum = 0U;
  [[maybe_unused]] const bool overflow = ckd_add(&sum, a, b);
  assert(!overflow);

  std::uint32_t res = 0U;
  const bool borrow = ckd_sub(&res, sum, mod.p);
  const std::uint32_t mask = 0U - static_cast<std::uint32_t>(borrow);
  const std::uint32_t out = res + (mod.p & mask);

  assert(out == static_cast<std::uint32_t>((static_cast<std::uint64_t>(a) +
                                            static_cast<std::uint64_t>(b)) %
                                           mod.p));

  return out;
}
*/
} // namespace pbal::math
