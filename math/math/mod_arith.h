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

// math/math/mod_arith.h

#pragma once

#include <assert.h>
#include <stdalign.h>
#include <stdckdint.h>
#include <stddef.h>
#include <stdint.h>

typedef struct Modulus {
  alignas(16) uint64_t mu;  ///< floor(2^64 / p)
  uint32_t p;               ///< (p < 2^30)
  uint32_t two_p;           ///< (2 * p)
} Modulus;

static_assert(sizeof(Modulus) == 16);
static_assert(alignof(Modulus) == 16);
static_assert(offsetof(Modulus, p) == 8);
static_assert(offsetof(Modulus, two_p) == 12);

typedef struct NttRoot {
  alignas(8) uint32_t zeta;  ///< root of unity modulo p
  uint32_t zeta_prime;       ///< floor(zeta * 2^32 / p)
} NttRoot;

static_assert(sizeof(NttRoot) == 8);
static_assert(alignof(NttRoot) == 8);
static_assert(offsetof(NttRoot, zeta_prime) == 4);

typedef struct PrimeSpec {
  Modulus mod;
  uint32_t g;
  uint32_t max_log2_n;
} PrimeSpec;

static_assert(sizeof(PrimeSpec) == 32);
static_assert(alignof(PrimeSpec) == 16);
static_assert(offsetof(PrimeSpec, g) == 16);
static_assert(offsetof(PrimeSpec, max_log2_n) == 20);

static_assert(sizeof(unsigned _BitInt(128)) == 16);

typedef unsigned _BitInt(128) uint128_t;

static constexpr uint32_t MOD_MAX_BITS = 30U;
static constexpr uint32_t MOD_MAX_VAL = (1U << MOD_MAX_BITS);
static constexpr uint32_t MOD_MIN_VAL = 3U;

#define MODULUS_INIT(prime_val)                                      \
  {.mu = (uint64_t)(((uint128_t)1U << 64U) / (uint32_t)(prime_val)), \
   .p = (uint32_t)(prime_val),                                       \
   .two_p = (uint32_t)(prime_val) * 2U}

/**
 * @brief Modulus constructor
 * @param prime_val a prime number (prime_val > 0 and prime_val < MOD_MAX_VAL)
 */
#define MODULUS_MAKE(prime_val) ((Modulus)MODULUS_INIT(prime_val))

#define NTT_ROOT_INIT(zeta_val, prime_val) \
  {.zeta = (uint32_t)(zeta_val),           \
   .zeta_prime =                           \
       (uint32_t)(((uint64_t)(zeta_val) << 32U) / (uint32_t)(prime_val))}

/**
 * @brief NttRoot constructor
 * @param zeta_val root of unity (0 <= zeta_val < prime_val)
 * @param prime_val prime modulus p (> 0)
 */
#define NTT_ROOT_MAKE(zeta_val, prime_val) \
  ((NttRoot)NTT_ROOT_INIT(zeta_val, prime_val))

#define PRIME_SPEC_INIT(prime_val, g_val, max_log2_n_val) \
  {.mod = MODULUS_INIT(prime_val),                        \
   .g = (uint32_t)(g_val),                                \
   .max_log2_n = (uint32_t)(max_log2_n_val)}

/**
 * @brief PrimeSpec constructor
 * @param prime_val Proth prime p = c * 2^n + 1 (3 <= prime_val < MOD_MAX_VAL)
 * @param g_val primitive root modulo p (2 <= g_val < prime_val)
 * @param max_log2_n_val max log2(N) such that 2^(max_log2_n_val + 1) | (p - 1)
 */
#define PRIME_SPEC_MAKE(prime_val, g_val, max_log2_n_val) \
  ((PrimeSpec)PRIME_SPEC_INIT(prime_val, g_val, max_log2_n_val))

static constexpr PrimeSpec PRIME_998244353 =
    PRIME_SPEC_INIT(998244353U, 3U, 22U);

static constexpr PrimeSpec PRIME_1004535809 =
    PRIME_SPEC_INIT(1004535809U, 3U, 20U);

static constexpr PrimeSpec PRIME_469762049 =
    PRIME_SPEC_INIT(469762049U, 3U, 25U);

// 998244353
static_assert(PRIME_998244353.mod.p >= MOD_MIN_VAL &&
              (PRIME_998244353.mod.p >> MOD_MAX_BITS) == 0U);
static_assert((PRIME_998244353.mod.p & 1U) == 1U);
static_assert(((PRIME_998244353.mod.p - 1U) %
               (1U << (PRIME_998244353.max_log2_n + 1U))) == 0U);
static_assert(PRIME_998244353.g >= 2U &&
              PRIME_998244353.g < PRIME_998244353.mod.p);

// 1004535809
static_assert(PRIME_1004535809.mod.p >= MOD_MIN_VAL &&
              (PRIME_1004535809.mod.p >> MOD_MAX_BITS) == 0U);
static_assert((PRIME_1004535809.mod.p & 1U) == 1U);
static_assert(((PRIME_1004535809.mod.p - 1U) %
               (1U << (PRIME_1004535809.max_log2_n + 1U))) == 0U);
static_assert(PRIME_1004535809.g >= 2U &&
              PRIME_1004535809.g < PRIME_1004535809.mod.p);

// 469762049
static_assert(PRIME_469762049.mod.p >= MOD_MIN_VAL &&
              (PRIME_469762049.mod.p >> MOD_MAX_BITS) == 0U);
static_assert((PRIME_469762049.mod.p & 1U) == 1U);
static_assert(((PRIME_469762049.mod.p - 1U) %
               (1U << (PRIME_469762049.max_log2_n + 1U))) == 0U);
static_assert(PRIME_469762049.g >= 2U &&
              PRIME_469762049.g < PRIME_469762049.mod.p);

static constexpr size_t RNS_NUM_MODULI = 3U;
static constexpr uint32_t RNS_MAX_LOG2_N = 20U;

static constexpr PrimeSpec RNS_PRIMES[RNS_NUM_MODULI] = {
    PRIME_998244353,
    PRIME_1004535809,
    PRIME_469762049,
};

static constexpr uint128_t RNS_MODULI_PRODUCT =
    (uint128_t)PRIME_998244353.mod.p * (uint128_t)PRIME_1004535809.mod.p *
    (uint128_t)PRIME_469762049.mod.p;

static_assert(PRIME_998244353.mod.p != PRIME_1004535809.mod.p &&
              PRIME_1004535809.mod.p != PRIME_469762049.mod.p &&
              PRIME_998244353.mod.p != PRIME_469762049.mod.p);
static_assert(RNS_MAX_LOG2_N <= PRIME_998244353.max_log2_n &&
              RNS_MAX_LOG2_N <= PRIME_1004535809.max_log2_n &&
              RNS_MAX_LOG2_N <= PRIME_469762049.max_log2_n);
static_assert(RNS_MODULI_PRODUCT > ((uint128_t)1U << 88U));

[[nodiscard]] static inline bool mod_is_valid(Modulus mod) {
  if (mod.p < MOD_MIN_VAL || mod.p >= MOD_MAX_VAL) {
    return false;
  }
  if ((mod.p & 1U) == 0U) {
    return false;
  }
  if (mod.two_p != mod.p * 2U) {
    return false;
  }

  constexpr uint128_t TWO_POW_64 = (uint128_t)1U << 64U;
  const uint128_t p_wide = (uint128_t)mod.p;
  const uint128_t mu_wide = (uint128_t)mod.mu;

  return (mu_wide * p_wide <= TWO_POW_64) &&
         ((mu_wide + 1U) * p_wide > TWO_POW_64);
}

/**
 * @brief (a + b) mod p
 * @param a first operand (0 <= a < mod.p)
 * @param b second operand (0 <= b < mod.p)
 * @param mod validated prime modulus
 * @return canonical sum in [0, mod.p - 1]
 */
[[nodiscard]] static inline uint32_t mod_add(uint32_t a, uint32_t b,
                                             Modulus mod) {
  assert(mod_is_valid(mod));
  assert(a < mod.p && b < mod.p);

  uint32_t sum = 0U;
  [[maybe_unused]] const bool overflow = ckd_add(&sum, a, b);
  assert(!overflow);

  uint32_t res = 0U;
  const bool borrow = ckd_sub(&res, sum, mod.p);
  const uint32_t mask = 0U - (uint32_t)borrow;
  const uint32_t out = res + (mod.p & mask);

  assert(out == (uint32_t)(((uint64_t)a + (uint64_t)b) % mod.p));
  return out;
}

/**
 * @brief (a - b) mod p
 * @param a first operand (0 <= a < mod.p)
 * @param b second operand (0 <= b < mod.p)
 * @param mod validated prime modulus
 * @return canonical sub in [0, mod.p -1]
 */
[[nodiscard]] static inline uint32_t mod_sub(uint32_t a, uint32_t b,
                                             Modulus mod) {
  assert(mod_is_valid(mod));
  assert(a < mod.p && b < mod.p);

  uint32_t diff = 0U;
  const bool borrow = ckd_sub(&diff, a, b);
  const uint32_t mask = 0U - (uint32_t)borrow;
  const uint32_t out = diff + (mod.p & mask);

  assert(out ==
         (uint32_t)(((uint64_t)a + (uint64_t)mod.p - (uint64_t)b) % mod.p));
  return out;
}

/**
 * @brief (-a) mod p
 * @param a operand (0 <= a < mod.p)
 * @param mod validated prime modulus
 * @return canonical additive inverse in [0, mod.p - 1]
 */
[[nodiscard]] static inline uint32_t mod_neg(uint32_t a, Modulus mod) {
  assert(mod_is_valid(mod));
  assert(a < mod.p);

  uint32_t diff = 0U;
  [[maybe_unused]] const bool borrow = ckd_sub(&diff, mod.p, a);
  assert(!borrow);

  const uint32_t mask = 0U - (uint32_t)(a != 0U);
  const uint32_t out = diff & mask;

  assert(out == (uint32_t)(((uint64_t)mod.p - (uint64_t)a) % mod.p));
  return out;
}

/**
 * @brief (a * b) mod p using Barrett reduction
 * @param a first operand (0 <= a < mod.p)
 * @param b second operand (0 <= b < mod.p)
 * @param mod validated prime modulus (p < 2^30)
 * @return canonical product in [0, mod.p - 1]
 */
[[nodiscard]] static inline uint32_t mod_mul_barrett(uint32_t a, uint32_t b,
                                                     Modulus mod) {
  assert(mod_is_valid(mod));
  assert(a < mod.p && b < mod.p);

  const uint64_t x = (uint64_t)a * (uint64_t)b;
  const uint64_t q_hat = (uint64_t)(((uint128_t)x * (uint128_t)mod.mu) >> 64U);
  const uint32_t r_tilde = (uint32_t)(x - q_hat * (uint64_t)mod.p);

  uint32_t res = 0U;
  const bool borrow = ckd_sub(&res, r_tilde, mod.p);
  const uint32_t mask = 0U - (uint32_t)borrow;
  const uint32_t out = res + (mod.p & mask);

  assert(out == (uint32_t)(x % (uint64_t)mod.p));
  return out;
}
