#pragma once
#include <arm_neon.h>
#include <stdint.h>
#include <stddef.h>

typedef float32x4_t __m128;
typedef int32x4_t __m128i;
typedef float64x2_t __m128d;

#define _MM_ROUND_NEAREST     0
#define _MM_ROUND_DOWN        1
#define _MM_ROUND_UP          2
#define _MM_ROUND_TOWARD_ZERO 3

static inline unsigned int _MM_GET_ROUNDING_MODE(void) { return _MM_ROUND_NEAREST; }
static inline void _MM_SET_ROUNDING_MODE(unsigned int) {}
static inline void _mm_pause(void) { __asm__ __volatile__("yield"); }
static inline void _mm_mfence(void) { __asm__ __volatile__("dmb ish" ::: "memory"); }

static inline __m128d _mm_set_sd(double a) { return vdupq_n_f64(a); }
static inline double _mm_cvtsd_f64(__m128d a) { return vgetq_lane_f64(a, 0); }
static inline __m128d _mm_fmadd_sd(__m128d a, __m128d b, __m128d c) { return vfmaq_f64(c, a, b); }

static inline __m128i _mm_setzero_si128(void) { return vdupq_n_s32(0); }
static inline __m128i _mm_set1_epi32(int v) { return vdupq_n_s32(v); }
static inline __m128i _mm_set1_epi16(short v) { return vreinterpretq_s32_s16(vdupq_n_s16(v)); }
static inline __m128i _mm_set1_epi8(char v) { return vreinterpretq_s32_s8(vdupq_n_s8(v)); }
static inline __m128i _mm_set1_epi64x(long long v) { return vreinterpretq_s32_s64(vdupq_n_s64(v)); }
static inline __m128i _mm_set_epi32(int w0, int w1, int w2, int w3) {
    int32_t lane[4] = {w3, w2, w1, w0};
    return vld1q_s32(lane);
}
static inline __m128i _mm_cvtsi32_si128(int v) { return vsetq_lane_s32(v, vdupq_n_s32(0), 0); }
static inline __m128 _mm_castsi128_ps(__m128i a) { return vreinterpretq_f32_s32(a); }
static inline __m128i _mm_castps_si128(__m128 a) { return vreinterpretq_s32_f32(a); }

static inline __m128i _mm_load_si128(const __m128i* p) { return vld1q_s32(reinterpret_cast<const int32_t*>(p)); }
static inline void _mm_store_si128(__m128i* p, __m128i v) { vst1q_s32(reinterpret_cast<int32_t*>(p), v); }

static inline __m128i _mm_and_si128(__m128i a, __m128i b) { return vandq_s32(a, b); }
static inline __m128i _mm_andnot_si128(__m128i a, __m128i b) { return vbicq_s32(b, a); }
static inline __m128i _mm_or_si128(__m128i a, __m128i b) { return vorrq_s32(a, b); }
static inline __m128i _mm_xor_si128(__m128i a, __m128i b) { return veorq_s32(a, b); }

static inline __m128i _mm_add_epi32(__m128i a, __m128i b) { return vaddq_s32(a, b); }
static inline __m128i _mm_sub_epi32(__m128i a, __m128i b) { return vsubq_s32(a, b); }
static inline __m128i _mm_add_epi16(__m128i a, __m128i b) { return vreinterpretq_s32_s16(vaddq_s16(vreinterpretq_s16_s32(a), vreinterpretq_s16_s32(b))); }
static inline __m128i _mm_sub_epi16(__m128i a, __m128i b) { return vreinterpretq_s32_s16(vsubq_s16(vreinterpretq_s16_s32(a), vreinterpretq_s16_s32(b))); }
static inline __m128i _mm_add_epi8(__m128i a, __m128i b) { return vreinterpretq_s32_s8(vaddq_s8(vreinterpretq_s8_s32(a), vreinterpretq_s8_s32(b))); }
static inline __m128i _mm_sub_epi8(__m128i a, __m128i b) { return vreinterpretq_s32_s8(vsubq_s8(vreinterpretq_s8_s32(a), vreinterpretq_s8_s32(b))); }

static inline __m128i _mm_srli_epi32(__m128i a, int n) {
    if (n <= 0) return a;
    if (n >= 32) return vdupq_n_s32(0);
    return vreinterpretq_s32_u32(vshlq_u32(vreinterpretq_u32_s32(a), vdupq_n_s32(-n)));
}
static inline __m128i _mm_srai_epi32(__m128i a, int n) {
    if (n <= 0) return a;
    if (n >= 31) n = 31;
    return vshlq_s32(a, vdupq_n_s32(-n));
}
static inline __m128i _mm_slli_epi32(__m128i a, int n) {
    if (n <= 0) return a;
    if (n >= 32) return vdupq_n_s32(0);
    return vshlq_s32(a, vdupq_n_s32(n));
}
static inline __m128i _mm_slli_epi16(__m128i a, int n) {
    if (n <= 0) return a;
    if (n >= 16) return vdupq_n_s32(0);
    return vreinterpretq_s32_s16(vshlq_s16(vreinterpretq_s16_s32(a), vdupq_n_s16((int16_t)n)));
}
static inline __m128i _mm_sllv_epi32(__m128i a, __m128i count) {
    return vreinterpretq_s32_u32(vshlq_u32(vreinterpretq_u32_s32(a), count));
}
static inline __m128i _mm_srlv_epi32(__m128i a, __m128i count) {
    return vreinterpretq_s32_u32(vshlq_u32(vreinterpretq_u32_s32(a), vnegq_s32(count)));
}

static inline __m128i _mm_cmpeq_epi32(__m128i a, __m128i b) { return vreinterpretq_s32_u32(vceqq_s32(a, b)); }
static inline __m128i _mm_cmpgt_epi32(__m128i a, __m128i b) { return vreinterpretq_s32_u32(vcgtq_s32(a, b)); }
static inline __m128i _mm_cmpeq_epi8(__m128i a, __m128i b) { return vreinterpretq_s32_u8(vceqq_u8(vreinterpretq_u8_s32(a), vreinterpretq_u8_s32(b))); }
static inline __m128i _mm_cmpgt_epi8(__m128i a, __m128i b) { return vreinterpretq_s32_u8(vcgtq_s8(vreinterpretq_s8_s32(a), vreinterpretq_s8_s32(b))); }
static inline __m128i _mm_max_epu32(__m128i a, __m128i b) { return vreinterpretq_s32_u32(vmaxq_u32(vreinterpretq_u32_s32(a), vreinterpretq_u32_s32(b))); }
static inline __m128i _mm_avg_epu8(__m128i a, __m128i b) { return vreinterpretq_s32_u8(vrhaddq_u8(vreinterpretq_u8_s32(a), vreinterpretq_u8_s32(b))); }
static inline __m128i _mm_avg_epu16(__m128i a, __m128i b) { return vreinterpretq_s32_u16(vrhaddq_u16(vreinterpretq_u16_s32(a), vreinterpretq_u16_s32(b))); }

static inline int _mm_extract_epi16(__m128i a, int idx) {
    uint16_t lanes[8];
    vst1q_u16(lanes, vreinterpretq_u16_s32(a));
    return lanes[idx & 7];
}

static inline __m128i _mm_set_epi8(
    char b15, char b14, char b13, char b12, char b11, char b10, char b9, char b8,
    char b7,  char b6,  char b5,  char b4,  char b3,  char b2,  char b1, char b0) {
    uint8_t lanes[16] = {
        (uint8_t)b0, (uint8_t)b1, (uint8_t)b2,  (uint8_t)b3,  (uint8_t)b4,  (uint8_t)b5,  (uint8_t)b6,  (uint8_t)b7,
        (uint8_t)b8, (uint8_t)b9, (uint8_t)b10, (uint8_t)b11, (uint8_t)b12, (uint8_t)b13, (uint8_t)b14, (uint8_t)b15
    };
    return vreinterpretq_s32_u8(vld1q_u8(lanes));
}

static inline __m128i _mm_shuffle_epi8(__m128i a, __m128i mask) {
    uint8x16_t tbl = vreinterpretq_u8_s32(a);
    uint8x16_t idx = vreinterpretq_u8_s32(mask);
    uint8x16_t msb_zero = vtstq_u8(idx, vdupq_n_u8(0x80));
    uint8x16_t clamped = vandq_u8(idx, vdupq_n_u8(0x0f));
    return vreinterpretq_s32_u8(vbslq_u8(msb_zero, vdupq_n_u8(0), vqtbl1q_u8(tbl, clamped)));
}

static inline __m128i _mm_blendv_epi8(__m128i a, __m128i b, __m128i mask) {
    uint8x16_t sel = vreinterpretq_u8_s8(vshrq_n_s8(vreinterpretq_s8_s32(mask), 7));
    return vreinterpretq_s32_u8(vbslq_u8(sel, vreinterpretq_u8_s32(b), vreinterpretq_u8_s32(a)));
}

static inline __m128i _mm_mullo_epi16(__m128i a, __m128i b) {
    return vreinterpretq_s32_s16(vmulq_s16(vreinterpretq_s16_s32(a), vreinterpretq_s16_s32(b)));
}

static inline __m128i _mm_mulhi_epu16(__m128i a, __m128i b) {
    uint16x8_t ua = vreinterpretq_u16_s32(a);
    uint16x8_t ub = vreinterpretq_u16_s32(b);
    uint16x4_t lo = vshrn_n_u32(vmull_u16(vget_low_u16(ua), vget_low_u16(ub)), 16);
    uint16x4_t hi = vshrn_n_u32(vmull_u16(vget_high_u16(ua), vget_high_u16(ub)), 16);
    return vreinterpretq_s32_u16(vcombine_u16(lo, hi));
}

static inline __m128i _mm_madd_epi16(__m128i a, __m128i b) {
    int16x8_t sa = vreinterpretq_s16_s32(a);
    int16x8_t sb = vreinterpretq_s16_s32(b);
    int32x4_t p0 = vmull_s16(vget_low_s16(sa), vget_low_s16(sb));
    int32x4_t p1 = vmull_s16(vget_high_s16(sa), vget_high_s16(sb));
    return vpaddq_s32(p0, p1);
}

static inline __m128i _mm_blend_epi16(__m128i a, __m128i b, int imm8) {
    uint16x8_t va = vreinterpretq_u16_s32(a);
    uint16x8_t vb = vreinterpretq_u16_s32(b);
    uint16_t mask[8];
    for (int i = 0; i < 8; ++i) mask[i] = ((imm8 >> i) & 1) ? 0xffffu : 0x0000u;
    return vreinterpretq_s32_u16(vbslq_u16(vld1q_u16(mask), vb, va));
}
static inline int _mm_cvtsi128_si32(__m128i a) { return vgetq_lane_s32(a, 0); }
static inline __m128i _mm_srav_epi32(__m128i a, __m128i count) { return vshlq_s32(a, vnegq_s32(count)); }
static inline __m128i _mm_srai_epi16(__m128i a, int n) { return n <= 0 ? a : vreinterpretq_s32_s16(vshlq_s16(vreinterpretq_s16_s32(a), vdupq_n_s16((int16_t)-(n >= 15 ? 15 : n)))); }
static inline __m128i _mm_srli_epi16(__m128i a, int n) { return n <= 0 ? a : (n >= 16 ? vdupq_n_s32(0) : vreinterpretq_s32_u16(vshlq_u16(vreinterpretq_u16_s32(a), vdupq_n_s16((int16_t)-n)))); }
static inline __m128i _mm_mullo_epi32(__m128i a, __m128i b) { return vmulq_s32(a, b); }
static inline __m128i _mm_slli_si128(__m128i a, int imm8) { uint8_t z[16]={0}, d[16]; vst1q_u8(d, vreinterpretq_u8_s32(a)); if (imm8>0 && imm8<16) { for (int i=15;i>=imm8;--i) d[i]=d[i-imm8]; for (int i=0;i<imm8;++i) d[i]=0; } else if (imm8>=16) return vreinterpretq_s32_u8(vld1q_u8(z)); return vreinterpretq_s32_u8(vld1q_u8(d)); }
static inline __m128i _mm_srli_si128(__m128i a, int imm8) { uint8_t z[16]={0}, d[16]; vst1q_u8(d, vreinterpretq_u8_s32(a)); if (imm8>0 && imm8<16) { for (int i=0;i<16-imm8;++i) d[i]=d[i+imm8]; for (int i=16-imm8;i<16;++i) d[i]=0; } else if (imm8>=16) return vreinterpretq_s32_u8(vld1q_u8(z)); return vreinterpretq_s32_u8(vld1q_u8(d)); }
static inline __m128i _mm_sll_epi64(__m128i a, __m128i count) { int n = vgetq_lane_s32(count, 0); return n >= 64 ? vdupq_n_s32(0) : vreinterpretq_s32_u64(vshlq_u64(vreinterpretq_u64_s32(a), vdupq_n_s64(n))); }
static inline __m128i _mm_srl_epi64(__m128i a, __m128i count) { int n = vgetq_lane_s32(count, 0); return n >= 64 ? vdupq_n_s32(0) : vreinterpretq_s32_u64(vshlq_u64(vreinterpretq_u64_s32(a), vdupq_n_s64(-n))); }
static inline __m128i _mm_packus_epi16(__m128i a, __m128i b) { return vreinterpretq_s32_u8(vcombine_u8(vqmovun_s16(vreinterpretq_s16_s32(a)), vqmovun_s16(vreinterpretq_s16_s32(b)))); }
static inline __m128i _mm_packus_epi32(__m128i a, __m128i b) { return vreinterpretq_s32_u16(vcombine_u16(vqmovun_s32(a), vqmovun_s32(b))); }
static inline __m128i _mm_min_epu16(__m128i a, __m128i b) { return vreinterpretq_s32_u16(vminq_u16(vreinterpretq_u16_s32(a), vreinterpretq_u16_s32(b))); }
static inline __m128i _mm_min_epu32(__m128i a, __m128i b) { return vreinterpretq_s32_u32(vminq_u32(vreinterpretq_u32_s32(a), vreinterpretq_u32_s32(b))); }
static inline __m128i _mm_cvtepi16_epi32(__m128i a) { return vmovl_s16(vget_low_s16(vreinterpretq_s16_s32(a))); }
static inline __m128 _mm_set1_ps(float v) { return vdupq_n_f32(v); }
static inline __m128 _mm_mul_ps(__m128 a, __m128 b) { return vmulq_f32(a, b); }
static inline __m128 _mm_xor_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(veorq_u32(vreinterpretq_u32_f32(a), vreinterpretq_u32_f32(b))); }
static inline __m128 _mm_cmpge_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(vcgeq_f32(a, b)); }
static inline __m128 _mm_cmpord_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(vandq_u32(vceqq_f32(a, a), vceqq_f32(b, b))); }
static inline __m128 _mm_cvtepi32_ps(__m128i a) { return vcvtq_f32_s32(a); }
static inline __m128i _mm_cvttps_epi32(__m128 a) { return vcvtq_s32_f32(a); }
static inline __m128 _mm_fmsub_ps(__m128 a, __m128 b, __m128 c) { return vfmaq_f32(vnegq_f32(c), a, b); }
static inline __m128 _mm_max_ps(__m128 a, __m128 b) { return vmaxq_f32(a, b); }
static inline __m128 _mm_min_ps(__m128 a, __m128 b) { return vminq_f32(a, b); }
static inline __m128 _mm_and_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(vandq_u32(vreinterpretq_u32_f32(a), vreinterpretq_u32_f32(b))); }
static inline __m128 _mm_or_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(vorrq_u32(vreinterpretq_u32_f32(a), vreinterpretq_u32_f32(b))); }
static inline __m128 _mm_cmpunord_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(vmvnq_u32(vandq_u32(vceqq_f32(a, a), vceqq_f32(b, b)))); }
static inline __m128 _mm_div_ps(__m128 a, __m128 b) { return vdivq_f32(a, b); }
static inline __m128 _mm_sqrt_ps(__m128 a) { return vsqrtq_f32(a); }
static inline __m128 _mm_cmpnle_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(vmvnq_u32(vcleq_f32(a, b))); }
static inline __m128 _mm_cmpnge_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(vmvnq_u32(vcgeq_f32(a, b))); }
static inline int _mm_movemask_epi8(__m128i a) { uint8_t d[16]; vst1q_u8(d, vreinterpretq_u8_s32(a)); int m=0; for(int i=0;i<16;++i) m|=((d[i]>>7)<<i); return m; }
static inline int _mm_testz_si128(__m128i a, __m128i b) { uint64x2_t x=vreinterpretq_u64_s32(vandq_s32(a,b)); return (vgetq_lane_u64(x,0)|vgetq_lane_u64(x,1))==0; }
static inline __m128i _mm_setr_epi8(
    char b0, char b1, char b2,  char b3,  char b4,  char b5,  char b6,  char b7,
    char b8, char b9, char b10, char b11, char b12, char b13, char b14, char b15) {
    return _mm_set_epi8(b15, b14, b13, b12, b11, b10, b9, b8, b7, b6, b5, b4, b3, b2, b1, b0);
}
static inline __m128i _mm_loadu_si128(const __m128i* p) { return _mm_load_si128(p); }
static inline void _mm_storeu_si128(__m128i* p, __m128i v) { _mm_store_si128(p, v); }
typedef struct { __m128i lo, hi; } __m256i;
static inline __m256i _mm256_setr_epi8(
    char b0,  char b1,  char b2,  char b3,  char b4,  char b5,  char b6,  char b7,
    char b8,  char b9,  char b10, char b11, char b12, char b13, char b14, char b15,
    char b16, char b17, char b18, char b19, char b20, char b21, char b22, char b23,
    char b24, char b25, char b26, char b27, char b28, char b29, char b30, char b31) {
    __m256i r;
    r.lo = _mm_setr_epi8(b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15);
    r.hi = _mm_setr_epi8(b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26, b27, b28, b29, b30, b31);
    return r;
}
static inline __m256i _mm256_load_si256(const __m256i* p) {
    __m256i r;
    const __m128i* m = (const __m128i*)p;
    r.lo = _mm_loadu_si128(m);
    r.hi = _mm_loadu_si128(m + 1);
    return r;
}
static inline __m256i _mm256_loadu_si256(const __m256i* p) { return _mm256_load_si256(p); }
static inline void _mm256_storeu_si256(__m256i* p, __m256i v) {
    __m128i* m = (__m128i*)p;
    _mm_storeu_si128(m, v.lo);
    _mm_storeu_si128(m + 1, v.hi);
}
static inline __m256i _mm256_shuffle_epi8(__m256i a, __m256i mask) {
    __m256i r;
    r.lo = _mm_shuffle_epi8(a.lo, mask.lo);
    r.hi = _mm_shuffle_epi8(a.hi, mask.hi);
    return r;
}
static inline __m256i _mm256_set1_epi32(int v) { return { _mm_set1_epi32(v), _mm_set1_epi32(v) }; }
static inline __m256i _mm256_setzero_si256(void) { return { _mm_setzero_si128(), _mm_setzero_si128() }; }
static inline __m256i _mm256_or_si256(__m256i a, __m256i b) { return { _mm_or_si128(a.lo, b.lo), _mm_or_si128(a.hi, b.hi) }; }
static inline __m256i _mm256_cmpeq_epi32(__m256i a, __m256i b) { return { _mm_cmpeq_epi32(a.lo, b.lo), _mm_cmpeq_epi32(a.hi, b.hi) }; }
static inline __m256i _mm256_min_epu32(__m256i a, __m256i b) { return { _mm_min_epu32(a.lo, b.lo), _mm_min_epu32(a.hi, b.hi) }; }
static inline __m256i _mm256_max_epu32(__m256i a, __m256i b) { return { _mm_max_epu32(a.lo, b.lo), _mm_max_epu32(a.hi, b.hi) }; }
static inline __m256i _mm256_cvtepu16_epi32(__m128i a) {
    uint16x8_t u = vreinterpretq_u16_s32(a);
    return { vreinterpretq_s32_u32(vmovl_u16(vget_low_u16(u))), vreinterpretq_s32_u32(vmovl_u16(vget_high_u16(u))) };
}
static inline void _mm256_store_si256(__m256i* p, __m256i v) { _mm256_storeu_si256(p, v); }
static inline int _mm256_testz_si256(__m256i a, __m256i b) { return _mm_testz_si128(a.lo, b.lo) && _mm_testz_si128(a.hi, b.hi); }
static inline __m256i _mm256_sub_epi32(__m256i a, __m256i b) { return { _mm_sub_epi32(a.lo, b.lo), _mm_sub_epi32(a.hi, b.hi) }; }
static inline __m256i _mm256_packus_epi32(__m256i a, __m256i b) { return { _mm_packus_epi32(a.lo, b.lo), _mm_packus_epi32(a.hi, b.hi) }; }
static inline __m256i _mm256_permute4x64_epi64(__m256i a, int imm8) {
    uint64_t l[4], r[4];
    vst1q_u64(l, vreinterpretq_u64_s32(a.lo));
    vst1q_u64(l + 2, vreinterpretq_u64_s32(a.hi));
    for (int i = 0; i < 4; ++i) r[i] = l[(imm8 >> (2 * i)) & 3];
    return { vreinterpretq_s32_u64(vld1q_u64(r)), vreinterpretq_s32_u64(vld1q_u64(r + 2)) };
}
static inline uint64_t __rdtsc(void) {
    uint64_t v;
    __asm__ __volatile__("mrs %0, cntvct_el0" : "=r"(v));
    return v;
}
static inline int _mm_extract_epi32(__m128i a, int idx) {
    int32_t lane[4];
    vst1q_s32(lane, a);
    return lane[idx & 3];
}
static inline __m128i _mm_set_epi64x(long long hi, long long lo) {
    int64_t v[2] = { lo, hi };
    return vreinterpretq_s32_s64(vld1q_s64(v));
}
static inline __m128i _mm_insert_epi32(__m128i a, int val, int idx) {
    int32_t lane[4]; vst1q_s32(lane, a); lane[idx & 3] = val; return vld1q_s32(lane);
}
static inline __m256i _mm256_xor_si256(__m256i a, __m256i b) {
    return { vreinterpretq_s32_u32(veorq_u32(vreinterpretq_u32_s32(a.lo), vreinterpretq_u32_s32(b.lo))),
             vreinterpretq_s32_u32(veorq_u32(vreinterpretq_u32_s32(a.hi), vreinterpretq_u32_s32(b.hi))) };
}
static inline unsigned int _mm_getcsr(void) { return 0; }
static inline void _mm_setcsr(unsigned int) {}
