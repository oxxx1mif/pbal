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
#include <stddef.h>
#include <stdint.h>

typedef struct Modulus {
  alignas(16) uint64_t mu;
  uint32_t p;
  uint32_t two_p;
} Modulus;

static_assert(sizeof(Modulus) == 16);
static_assert(alignof(Modulus) == 16);
static_assert(offsetof(Modulus, p) == 8);
static_assert(offsetof(Modulus, two_p) == 12);

typedef struct NttRoot {
  alignas(8) uint32_t zeta;
  uint32_t zeta_prime;
} NttRoot;

static_assert(sizeof(NttRoot) == 8);
static_assert(alignof(NttRoot) == 8);
static_assert(offsetof(NttRoot, zeta_prime) == 4);

static_assert(sizeof(unsigned _BitInt(128)) == 16);
