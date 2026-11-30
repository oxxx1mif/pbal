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

// tests mod_arith.h

#include <inttypes.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "../math/mod_arith.h"

#define CHECK(cond)                                                     \
  do {                                                                  \
    if (!(cond)) {                                                      \
      fprintf(stderr, "[FAIL] %s:%d: %s\n", __FILE__, __LINE__, #cond); \
      exit(EXIT_FAILURE);                                               \
    }                                                                   \
  } while (0)

static_assert(MOD_MAX_BITS == 30U);
static_assert(MOD_MAX_VAL == 1073741824U);

[[maybe_unused]] constexpr Modulus C_MOD_3 = MODULUS_MAKE(3U);
static_assert(C_MOD_3.p == 3U);
static_assert(C_MOD_3.two_p == 6U);
static_assert(C_MOD_3.mu == 6148914691236517205ULL);  // floor(2^64 / 3)

[[maybe_unused]] constexpr Modulus C_MOD_998 = MODULUS_MAKE(998244353U);
static_assert(C_MOD_998.p == 998244353U);
static_assert(C_MOD_998.two_p == 1996488706U);
static_assert(C_MOD_998.mu == 18479187002ULL);  // floor(2^64 / 998244353)

[[maybe_unused]] constexpr Modulus C_MOD_MAX =
    MODULUS_MAKE(1073741789U);  // 2^30 - 35
static_assert(C_MOD_MAX.p == 1073741789U);
static_assert(C_MOD_MAX.two_p == 2147483578U);
static_assert(C_MOD_MAX.mu == 17179869744ULL);  // floor(2^64 / 1073741789)

[[maybe_unused]] constexpr NttRoot C_ROOT_ZERO = NTT_ROOT_MAKE(0U, 998244353U);
static_assert(C_ROOT_ZERO.zeta == 0U);
static_assert(C_ROOT_ZERO.zeta_prime == 0U);

[[maybe_unused]] constexpr NttRoot C_ROOT_ONE = NTT_ROOT_MAKE(1U, 998244353U);
static_assert(C_ROOT_ONE.zeta == 1U);
static_assert(C_ROOT_ONE.zeta_prime == 4U);

[[maybe_unused]] constexpr NttRoot C_ROOT_3 = NTT_ROOT_MAKE(3U, 998244353U);
static_assert(C_ROOT_3.zeta == 3U);
static_assert(C_ROOT_3.zeta_prime == 12U);

[[maybe_unused]] constexpr NttRoot C_ROOT_MAX =
    NTT_ROOT_MAKE(998244352U, 998244353U);
static_assert(C_ROOT_MAX.zeta == 998244352U);
static_assert(C_ROOT_MAX.zeta_prime == 4294967291U);

[[maybe_unused]] constexpr NttRoot C_ROOT_TABLE[3] = {
    NTT_ROOT_MAKE(1U, 17U),
    NTT_ROOT_MAKE(3U, 17U),
    NTT_ROOT_MAKE(16U, 17U),
};

static void verify_modulus_invariants(uint32_t p) {
  Modulus m = MODULUS_MAKE(p);

  CHECK(m.p == p);
  CHECK(m.two_p == p * 2U);
  CHECK(m.two_p > m.p);

  const uint128_t one = 1;
  uint128_t two_pow_64 = one << 64;
  uint128_t lower = (uint128_t)m.mu * (uint128_t)p;
  uint128_t upper = ((uint128_t)m.mu + one) * (uint128_t)p;

  CHECK(lower <= two_pow_64);
  CHECK(two_pow_64 < upper);
}

static void verify_ntt_root_invariants(uint32_t zeta, uint32_t p) {
  NttRoot r = NTT_ROOT_MAKE(zeta, p);

  CHECK(r.zeta == zeta);

  uint64_t scaled = (uint64_t)zeta << 32;
  uint64_t lower = (uint64_t)r.zeta_prime * (uint64_t)p;
  uint64_t upper = ((uint64_t)r.zeta_prime + 1ULL) * (uint64_t)p;

  CHECK(lower <= scaled);
  CHECK(scaled < upper);
}

static void test_exhaustive_small_primes(void) {
  const uint32_t small_primes[] = {3U,  5U,  7U,  11U,  13U,
                                   17U, 31U, 97U, 257U, 769U};

  for (size_t i = 0; i < sizeof(small_primes) / sizeof(small_primes[0]); ++i) {
    uint32_t p = small_primes[i];
    verify_modulus_invariants(p);

    for (uint32_t zeta = 0U; zeta < p; ++zeta) {
      verify_ntt_root_invariants(zeta, p);
    }
  }
}

static void test_large_ntt_primes_and_boundaries(void) {
  const uint32_t large_primes[] = {
      65537U,           // 2^16 + 1
      7340033U,         // 7 * 2^20 + 1
      167772161U,       // 5 * 2^25 + 1
      469762049U,       // 7 * 2^26 + 1
      998244353U,       // 119 * 2^23 + 1
      1004535809U,      // 479 * 2^21 + 1
      1073479681U,      // 4095 * 2^18 + 1
      1073741789U,      // 2^30 - 35
      MOD_MAX_VAL - 1U  // 2^30 - 1
  };

  for (size_t i = 0; i < sizeof(large_primes) / sizeof(large_primes[0]); ++i) {
    uint32_t p = large_primes[i];
    verify_modulus_invariants(p);

    const uint32_t edge_zetas[] = {
        0U,     1U,          2U,     3U,     p / 2U - 1U,
        p / 2U, p / 2U + 1U, p - 3U, p - 2U, p - 1U,
    };

    for (size_t j = 0; j < sizeof(edge_zetas) / sizeof(edge_zetas[0]); ++j) {
      verify_ntt_root_invariants(edge_zetas[j], p);
    }

    uint64_t g = 3ULL;
    for (size_t step = 0; step < 10000; ++step) {
      verify_ntt_root_invariants((uint32_t)g, p);
      g = (g * 3ULL) % p;
    }
  }
}

static void test_array_alignment_and_expressions(void) {
  CHECK(C_ROOT_TABLE[0].zeta == 1U && C_ROOT_TABLE[0].zeta_prime == 252645135U);
  CHECK(C_ROOT_TABLE[1].zeta == 3U && C_ROOT_TABLE[1].zeta_prime == 757935405U);
  CHECK(C_ROOT_TABLE[2].zeta == 16U &&
        C_ROOT_TABLE[2].zeta_prime == 4042322160U);

  uint32_t base = 998244350U;
  Modulus m_expr = MODULUS_MAKE(base + 3U);
  CHECK(m_expr.p == 998244353U);
  CHECK(m_expr.two_p == 1996488706U);
  CHECK(m_expr.mu == 18479187002ULL);

  NttRoot r_expr = NTT_ROOT_MAKE(1U + 2U, base + 3U);
  CHECK(r_expr.zeta == 3U);
  CHECK(r_expr.zeta_prime == 12U);

  Modulus mods[4] = {
      MODULUS_MAKE(3U),
      MODULUS_MAKE(17U),
      MODULUS_MAKE(998244353U),
      MODULUS_MAKE(1073741789U),
  };
  for (size_t i = 0; i < 4; ++i) {
    CHECK(((uintptr_t)&mods[i] % alignof(Modulus)) == 0);
  }

  NttRoot roots[4] = {
      NTT_ROOT_MAKE(0U, 998244353U),
      NTT_ROOT_MAKE(1U, 998244353U),
      NTT_ROOT_MAKE(3U, 998244353U),
      NTT_ROOT_MAKE(998244352U, 998244353U),
  };
  for (size_t i = 0; i < 4; ++i) {
    CHECK(((uintptr_t)&roots[i] % alignof(NttRoot)) == 0);
  }
}

int main(void) {
  printf("test_exhaustive_small_primes\n");
  test_exhaustive_small_primes();

  printf("test_large_ntt_primes_and_boundaries\n");
  test_large_ntt_primes_and_boundaries();

  printf("test_array_alignment_and_expressions\n");
  test_array_alignment_and_expressions();

  printf("verified\n");
  return EXIT_SUCCESS;
}
