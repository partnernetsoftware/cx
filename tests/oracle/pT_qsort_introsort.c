#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static int cmp_int(const void *pa, const void *pb) {
  int a = *(const int *)pa;
  int b = *(const int *)pb;
  return (a > b) - (a < b);
}

/* McIlroy anti-qsort adversary: deterministic online comparison order. */
static int *g_anti_val;
static int g_anti_gas;
static int g_anti_nsolid;
static int g_anti_cand;

static int cmp_anti(const void *pa, const void *pb) {
  int x = *(const int *)pa;
  int y = *(const int *)pb;
  if (g_anti_val[x] == g_anti_gas && g_anti_val[y] == g_anti_gas) {
    if (x == g_anti_cand) g_anti_val[x] = g_anti_nsolid++;
    else g_anti_val[y] = g_anti_nsolid++;
  }
  if (g_anti_val[x] == g_anti_gas) g_anti_cand = x;
  else if (g_anti_val[y] == g_anti_gas) g_anti_cand = y;
  return (g_anti_val[x] > g_anti_val[y]) - (g_anti_val[x] < g_anti_val[y]);
}

static unsigned int g_rng = 0x12345678u;
static unsigned int next_u32(void) {
  unsigned int x = g_rng;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  g_rng = x;
  return x;
}

static uint64_t hash_bytes(const void *p, size_t n) {
  const unsigned char *b = (const unsigned char *)p;
  uint64_t h = 1469598103934665603ULL;
  for (size_t i = 0; i < n; i++) {
    h ^= (uint64_t)b[i];
    h *= 1099511628211ULL;
  }
  return h;
}

static int check_int_case(const char *name, int *a, int n, int kind) {
  qsort(a, (size_t)n, sizeof(int), cmp_int);
  int exact = 1;
  for (int i = 0; i < n; i++) {
    int exp = (kind == 0) ? i : (kind == 1) ? 42 : (i / 2);
    if (a[i] != exp) { exact = 0; break; }
  }
  printf("case=%s ok=%d exact=%d\n", name, exact, exact);
  return exact;
}

typedef struct { unsigned char b[3]; } s3_t;
typedef struct { long long k; int a; int b; unsigned char pad[8]; } s24_t;
typedef struct { long long k; unsigned char pad[88]; } s96_t;

static int cmp_u8(const void *pa, const void *pb) {
  unsigned char a = *(const unsigned char *)pa, b = *(const unsigned char *)pb;
  return (a > b) - (a < b);
}
static int cmp_s3(const void *pa, const void *pb) {
  const s3_t *a = (const s3_t *)pa, *b = (const s3_t *)pb;
  for (int i = 0; i < 3; i++) {
    if (a->b[i] != b->b[i]) return (a->b[i] > b->b[i]) - (a->b[i] < b->b[i]);
  }
  return 0;
}
static int cmp_i64(const void *pa, const void *pb) {
  long long a = *(const long long *)pa, b = *(const long long *)pb;
  return (a > b) - (a < b);
}
static int cmp_s24(const void *pa, const void *pb) {
  const s24_t *a = (const s24_t *)pa, *b = (const s24_t *)pb;
  if (a->k != b->k) return (a->k > b->k) - (a->k < b->k);
  if (a->a != b->a) return (a->a > b->a) - (a->a < b->a);
  if (a->b != b->b) return (a->b > b->b) - (a->b < b->b);
  return memcmp(a->pad, b->pad, 8);
}
static int cmp_s96(const void *pa, const void *pb) {
  const s96_t *a = (const s96_t *)pa, *b = (const s96_t *)pb;
  if (a->k != b->k) return (a->k > b->k) - (a->k < b->k);
  return memcmp(a->pad, b->pad, 88);
}

int main(void) {
  int all_ok = 1;
  const int N = 20000;
  int *a = (int *)malloc((size_t)N * sizeof(int));
  if (!a) return 1;

  for (int i = 0; i < N; i++) a[i] = i;
  all_ok &= check_int_case("sorted", a, N, 0);

  for (int i = 0; i < N; i++) a[i] = N - 1 - i;
  all_ok &= check_int_case("reverse", a, N, 0);

  for (int i = 0; i < N; i++) a[i] = 42;
  all_ok &= check_int_case("equal", a, N, 1);

  for (int i = 0; i < N; i++) a[i] = (i < N / 2) ? i : (N - 1 - i);
  all_ok &= check_int_case("organ_pipe", a, N, 2);

  /* Anti-qsort permutation + sortedness check (complexity bound tested in tools/check-qsort-introsort.cx). */
  g_anti_val = (int *)malloc((size_t)N * sizeof(int));
  unsigned char *seen = (unsigned char *)calloc((size_t)N, 1);
  if (!g_anti_val || !seen) return 1;
  g_anti_gas = N - 1;
  g_anti_nsolid = 0;
  g_anti_cand = 0;
  for (int i = 0; i < N; i++) { a[i] = i; g_anti_val[i] = g_anti_gas; }
  qsort(a, (size_t)N, sizeof(int), cmp_anti);
  int anti_perm = 1;
  for (int i = 0; i < N; i++) {
    if (a[i] < 0 || a[i] >= N || seen[a[i]]) { anti_perm = 0; break; }
    seen[a[i]] = 1;
  }
  for (int i = 0; i < N && anti_perm; i++) if (!seen[i]) anti_perm = 0;
  int anti_sorted = anti_perm;
  if (anti_perm) {
    for (int i = 1; i < N; i++) {
      if (g_anti_val[a[i - 1]] > g_anti_val[a[i]]) { anti_sorted = 0; break; }
    }
  }
  int anti_ok = anti_sorted && anti_perm;
  printf("case=anti_qsort ok=%d sorted=%d perm=%d\n", anti_ok, anti_sorted, anti_perm);
  all_ok &= anti_ok;
  free(seen);
  free(g_anti_val);
  free(a);

  /* Edge sizes: 0, 1, 2, 3, 15, 16, 17, 31, 32, 33 */
  int edge_ns[] = {0, 1, 2, 3, 15, 16, 17, 31, 32, 33};
  int edge_ok = 1;
  for (size_t ei = 0; ei < sizeof(edge_ns) / sizeof(edge_ns[0]); ei++) {
    int n = edge_ns[ei];
    int buf[40];
    for (int i = 0; i < n; i++) buf[i] = (int)(next_u32() % 100u) - 50;
    qsort(buf, (size_t)n, sizeof(int), cmp_int);
    for (int i = 1; i < n; i++) if (buf[i - 1] > buf[i]) edge_ok = 0;
  }
  printf("edge_ok=%d\n", edge_ok);
  all_ok &= edge_ok;

  /* Fuzz element sizes 1, 3, 8, 24, 96 (compared against host libc via diff-oracle). */
  {
    const int FN = 513;
    unsigned char *u8 = (unsigned char *)malloc((size_t)FN);
    for (int i = 0; i < FN; i++) u8[i] = (unsigned char)(next_u32() & 0xffu);
    qsort(u8, (size_t)FN, 1, cmp_u8);
    printf("fuzz_sz1=%llu\n", (unsigned long long)hash_bytes(u8, (size_t)FN));
    free(u8);

    s3_t *v3 = (s3_t *)malloc((size_t)FN * sizeof(s3_t));
    for (int i = 0; i < FN; i++) {
      v3[i].b[0] = (unsigned char)(next_u32() & 0xffu);
      v3[i].b[1] = (unsigned char)(next_u32() & 0xffu);
      v3[i].b[2] = (unsigned char)(next_u32() & 0xffu);
    }
    qsort(v3, (size_t)FN, sizeof(s3_t), cmp_s3);
    printf("fuzz_sz3=%llu\n", (unsigned long long)hash_bytes(v3, (size_t)FN * sizeof(s3_t)));
    free(v3);

    long long *v8 = (long long *)malloc((size_t)FN * sizeof(long long));
    for (int i = 0; i < FN; i++) {
      uint64_t hi = (uint64_t)next_u32();
      uint64_t lo = (uint64_t)next_u32();
      v8[i] = (long long)((hi << 32) | lo);
    }
    qsort(v8, (size_t)FN, sizeof(long long), cmp_i64);
    printf("fuzz_sz8=%llu\n", (unsigned long long)hash_bytes(v8, (size_t)FN * sizeof(long long)));
    free(v8);

    s24_t *v24 = (s24_t *)malloc((size_t)FN * sizeof(s24_t));
    for (int i = 0; i < FN; i++) {
      v24[i].k = (long long)(int)next_u32();
      v24[i].a = (int)next_u32();
      v24[i].b = (int)next_u32();
      for (int j = 0; j < 8; j++) v24[i].pad[j] = (unsigned char)(next_u32() & 0xffu);
    }
    qsort(v24, (size_t)FN, sizeof(s24_t), cmp_s24);
    printf("fuzz_sz24=%llu\n", (unsigned long long)hash_bytes(v24, (size_t)FN * sizeof(s24_t)));
    free(v24);

    s96_t *v96 = (s96_t *)malloc((size_t)FN * sizeof(s96_t));
    for (int i = 0; i < FN; i++) {
      v96[i].k = (long long)(int)next_u32();
      for (int j = 0; j < 88; j++) v96[i].pad[j] = (unsigned char)(next_u32() & 0xffu);
    }
    qsort(v96, (size_t)FN, sizeof(s96_t), cmp_s96);
    printf("fuzz_sz96=%llu\n", (unsigned long long)hash_bytes(v96, (size_t)FN * sizeof(s96_t)));
    free(v96);
  }

  return all_ok ? 0 : 1;
}
