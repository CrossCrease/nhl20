// CrossCrease CPU fingerprint for NHL 20 online play.
//
// NHL 20 uses the x86 "approximate reciprocal" instructions (RCPPS, RSQRTPS and their AVX forms)
// in its game code. Their results are only specified to about 12 bits, so two different CPU
// designs may return different values for the same input. A peer-to-peer match needs both PCs to
// compute exactly the same thing, so a difference here can split the two games.
//
// This program runs those instructions on every possible 32-bit float and prints a fingerprint of
// all results. Two PCs with the same fingerprints compute these instructions identically.
//
// Build: tools\cpu_fingerprint\build.ps1 (clang, AVX1, static C runtime).

#include <immintrin.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <intrin.h>
#else
#include <cpuid.h>
#endif

static void cpuid(int leaf, unsigned out[4]) {
#ifdef _WIN32
    __cpuid((int*)out, leaf);
#else
    __get_cpuid(leaf, &out[0], &out[1], &out[2], &out[3]);
#endif
}

static void cpu_name(char name[49]) {
    unsigned regs[12];
    cpuid(0x80000002, regs);
    cpuid(0x80000003, regs + 4);
    cpuid(0x80000004, regs + 8);
    memcpy(name, regs, 48);
    name[48] = 0;
}

// FNV-1a over 32-bit words, 64-bit state.
static inline uint64_t mix(uint64_t h, uint32_t v) {
    for (int i = 0; i < 4; i++) {
        h ^= (v >> (8 * i)) & 0xff;
        h *= 0x100000001b3ull;
    }
    return h;
}

typedef struct {
    uint64_t sse_rcp, sse_rsqrt, avx_rcp, avx_rsqrt;
    uint64_t diff_from_sse; // inputs where the AVX form differs from the SSE form on this CPU
} Result;

int main(void) {
    char name[49];
    cpu_name(name);
    const char* trimmed = name;
    while (*trimmed == ' ') trimmed++;
    for (size_t n = strlen(name); n > 0 && name[n - 1] == ' '; n--) name[n - 1] = 0;

    unsigned leaf1[4];
    cpuid(1, leaf1);
    unsigned family = ((leaf1[0] >> 8) & 0xf) + ((leaf1[0] >> 20) & 0xff);
    unsigned model = ((leaf1[0] >> 4) & 0xf) | (((leaf1[0] >> 16) & 0xf) << 4);

    printf("CrossCrease CPU fingerprint 1.0\n");
    printf("CPU: %s (family %02Xh, model %02Xh)\n", trimmed, family, model);
    printf("Testing all 4,294,967,296 inputs, this takes a minute...\n");
    fflush(stdout);

    Result r = {0xcbf29ce484222325ull, 0xcbf29ce484222325ull, 0xcbf29ce484222325ull,
                0xcbf29ce484222325ull, 0};

    // The instructions are written as inline assembly so the compiler cannot fold or replace them.
    for (uint64_t base = 0; base < (1ull << 32); base += 8) {
        int b0 = (int)(uint32_t)base; // AVX1 only: no 256-bit integer add
        __m256i idx = _mm256_setr_epi32(b0, b0 + 1, b0 + 2, b0 + 3, b0 + 4, b0 + 5, b0 + 6, b0 + 7);
        __m256 x = _mm256_castsi256_ps(idx);
        __m256 avx_rcp, avx_rsqrt;
        __asm__ volatile("vrcpps %1, %0" : "=x"(avx_rcp) : "x"(x));
        __asm__ volatile("vrsqrtps %1, %0" : "=x"(avx_rsqrt) : "x"(x));
        __m128 lo = _mm256_castps256_ps128(x), hi = _mm256_extractf128_ps(x, 1);
        __m128 sse_rcp_lo = lo, sse_rcp_hi = hi, sse_rsqrt_lo = lo, sse_rsqrt_hi = hi;
        __asm__ volatile("rcpps %0, %0" : "+x"(sse_rcp_lo));
        __asm__ volatile("rcpps %0, %0" : "+x"(sse_rcp_hi));
        __asm__ volatile("rsqrtps %0, %0" : "+x"(sse_rsqrt_lo));
        __asm__ volatile("rsqrtps %0, %0" : "+x"(sse_rsqrt_hi));

        uint32_t a[8], b[8], c[8], d[8];
        _mm256_storeu_ps((float*)a, avx_rcp);
        _mm256_storeu_ps((float*)b, avx_rsqrt);
        _mm_storeu_ps((float*)c, sse_rcp_lo);
        _mm_storeu_ps((float*)c + 4, sse_rcp_hi);
        _mm_storeu_ps((float*)d, sse_rsqrt_lo);
        _mm_storeu_ps((float*)d + 4, sse_rsqrt_hi);
        for (int i = 0; i < 8; i++) {
            r.avx_rcp = mix(r.avx_rcp, a[i]);
            r.avx_rsqrt = mix(r.avx_rsqrt, b[i]);
            r.sse_rcp = mix(r.sse_rcp, c[i]);
            r.sse_rsqrt = mix(r.sse_rsqrt, d[i]);
            r.diff_from_sse += (a[i] != c[i]) + (b[i] != d[i]);
        }
    }

    printf("\nRCPPS    %016llx\n", (unsigned long long)r.sse_rcp);
    printf("RSQRTPS  %016llx\n", (unsigned long long)r.sse_rsqrt);
    printf("VRCPPS   %016llx\n", (unsigned long long)r.avx_rcp);
    printf("VRSQRTPS %016llx\n", (unsigned long long)r.avx_rsqrt);
    printf("SSE/AVX differences on this CPU: %llu\n", (unsigned long long)r.diff_from_sse);
    printf("\nSend these lines to CrossCrease. Press Enter to close.\n");
    getchar();
    return 0;
}
