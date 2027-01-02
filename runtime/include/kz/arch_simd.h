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
#ifndef _MM_SHUFFLE
#define _MM_SHUFFLE(z, y, x, w) (((z) << 6) | ((y) << 4) | ((x) << 2) | (w))
#endif
#define _mm_shuffle_epi32(a, imm8) (__extension__({ \
    __m128i _a = (a); int32_t _s[4], _d[4]; vst1q_s32(_s, _a); \
    int _i = (imm8); \
    _d[0] = _s[_i & 3]; _d[1] = _s[(_i >> 2) & 3]; _d[2] = _s[(_i >> 4) & 3]; _d[3] = _s[(_i >> 6) & 3]; \
    vld1q_s32(_d); }))
#define _mm_alignr_epi8(a, b, imm8) (__extension__({ \
    uint8_t _ba[16], _aa[16], _out[16]; \
    vst1q_u8(_ba, vreinterpretq_u8_s32((b))); vst1q_u8(_aa, vreinterpretq_u8_s32((a))); \
    int _n = (imm8); \
    for (int _k = 0; _k < 16; ++_k) { int _idx = _k + _n; _out[_k] = (_idx < 16) ? _ba[_idx] : ((_idx < 32) ? _aa[_idx - 16] : 0); } \
    vreinterpretq_s32_u8(vld1q_u8(_out)); }))
#define _mm_blend_epi32(a, b, imm8) (__extension__({ \
    int32_t _a[4], _b[4], _d[4]; vst1q_s32(_a, (a)); vst1q_s32(_b, (b)); int _m = (imm8); \
    for (int _k = 0; _k < 4; ++_k) _d[_k] = ((_m >> _k) & 1) ? _b[_k] : _a[_k]; \
    vld1q_s32(_d); }))
static inline __m128 _mm_add_ps(__m128 a, __m128 b) { return vaddq_f32(a, b); }
static inline __m128 _mm_sub_ps(__m128 a, __m128 b) { return vsubq_f32(a, b); }
static inline __m128 _mm_fmadd_ps(__m128 a, __m128 b, __m128 c) { return vfmaq_f32(c, a, b); }
static inline __m128i _mm_min_epi32(__m128i a, __m128i b) { return vminq_s32(a, b); }
static inline __m128i _mm_max_epi32(__m128i a, __m128i b) { return vmaxq_s32(a, b); }
static inline __m128i _mm_subs_epu8(__m128i a, __m128i b) { return vreinterpretq_s32_u8(vqsubq_u8(vreinterpretq_u8_s32(a), vreinterpretq_u8_s32(b))); }
static inline __m128i _mm_maddubs_epi16(__m128i a, __m128i b) {
    uint8x16_t _a = vreinterpretq_u8_s32(a); int8x16_t _b = vreinterpretq_s8_s32(b);
    int16x8_t lo = vmulq_s16(vreinterpretq_s16_u16(vmovl_u8(vget_low_u8(_a))), vmovl_s8(vget_low_s8(_b)));
    int16x8_t hi = vmulq_s16(vreinterpretq_s16_u16(vmovl_u8(vget_high_u8(_a))), vmovl_s8(vget_high_s8(_b)));
    int16_t al[8], ah[8], out[8]; vst1q_s16(al, lo); vst1q_s16(ah, hi);
    for (int i = 0; i < 4; ++i) {
        int s0 = (int)al[2*i] + (int)al[2*i+1];
        int s1 = (int)ah[2*i] + (int)ah[2*i+1];
        out[i] = (int16_t)(s0 > 32767 ? 32767 : (s0 < -32768 ? -32768 : s0));
        out[i+4] = (int16_t)(s1 > 32767 ? 32767 : (s1 < -32768 ? -32768 : s1));
    }
    return vreinterpretq_s32_s16(vld1q_s16(out));
}
static inline int _mm_movemask_ps(__m128 a) {
    uint32_t s[4]; vst1q_u32(s, vreinterpretq_u32_f32(a));
    return ((s[0] >> 31) & 1) | (((s[1] >> 31) & 1) << 1) | (((s[2] >> 31) & 1) << 2) | (((s[3] >> 31) & 1) << 3);
}
static inline __m128i _mm_packs_epi16(__m128i a, __m128i b) {
    return vreinterpretq_s32_s8(vcombine_s8(vqmovn_s16(vreinterpretq_s16_s32(a)), vqmovn_s16(vreinterpretq_s16_s32(b))));
}
static inline __m128i _mm_unpacklo_epi32(__m128i a, __m128i b) { return vzip1q_s32(a, b); }
static inline __m128i _mm_unpackhi_epi32(__m128i a, __m128i b) { return vzip2q_s32(a, b); }
#define _mm_shufflelo_epi16(a, imm8) (__extension__({ \
    int16_t _s[8], _d[8]; vst1q_s16(_s, vreinterpretq_s16_s32((a))); int _i = (imm8); \
    _d[0] = _s[_i & 3]; _d[1] = _s[(_i >> 2) & 3]; _d[2] = _s[(_i >> 4) & 3]; _d[3] = _s[(_i >> 6) & 3]; \
    _d[4] = _s[4]; _d[5] = _s[5]; _d[6] = _s[6]; _d[7] = _s[7]; \
    vreinterpretq_s32_s16(vld1q_s16(_d)); }))
#define _mm_shufflehi_epi16(a, imm8) (__extension__({ \
    int16_t _s[8], _d[8]; vst1q_s16(_s, vreinterpretq_s16_s32((a))); int _i = (imm8); \
    _d[0] = _s[0]; _d[1] = _s[1]; _d[2] = _s[2]; _d[3] = _s[3]; \
    _d[4] = _s[4 + (_i & 3)]; _d[5] = _s[4 + ((_i >> 2) & 3)]; _d[6] = _s[4 + ((_i >> 4) & 3)]; _d[7] = _s[4 + ((_i >> 6) & 3)]; \
    vreinterpretq_s32_s16(vld1q_s16(_d)); }))
static inline __m128i _mm_set_epi16(short e7, short e6, short e5, short e4, short e3, short e2, short e1, short e0) {
    int16_t v[8] = { e0, e1, e2, e3, e4, e5, e6, e7 };
    return vreinterpretq_s32_s16(vld1q_s16(v));
}
static inline __m128i _mm_cmpeq_epi16(__m128i a, __m128i b) { return vreinterpretq_s32_u16(vceqq_s16(vreinterpretq_s16_s32(a), vreinterpretq_s16_s32(b))); }
static inline __m128i _mm_cmpgt_epi16(__m128i a, __m128i b) { return vreinterpretq_s32_u16(vcgtq_s16(vreinterpretq_s16_s32(a), vreinterpretq_s16_s32(b))); }
static inline __m128i _mm_cvtsi64_si128(long long v) { int64_t a[2] = { v, 0 }; return vreinterpretq_s32_s64(vld1q_s64(a)); }
static inline long long _mm_cvtsi128_si64(__m128i a) { return vgetq_lane_s64(vreinterpretq_s64_s32(a), 0); }
static inline __m128d _mm_castsi128_pd(__m128i a) { return vreinterpretq_f64_s32(a); }
static inline __m128i _mm_castpd_si128(__m128d a) { return vreinterpretq_s32_f64(a); }
typedef struct { __m128d lo, hi; } __m256d;
static inline __m256i _mm256_cvtepi32_epi64(__m128i a) {
    return { vreinterpretq_s32_s64(vmovl_s32(vget_low_s32(a))), vreinterpretq_s32_s64(vmovl_s32(vget_high_s32(a))) };
}
static inline __m256i _mm256_cvtepu32_epi64(__m128i a) {
    uint32x4_t u = vreinterpretq_u32_s32(a);
    return { vreinterpretq_s32_u64(vmovl_u32(vget_low_u32(u))), vreinterpretq_s32_u64(vmovl_u32(vget_high_u32(u))) };
}
static inline __m256i _mm256_set1_epi64x(long long v) {
    __m128i r = vreinterpretq_s32_s64(vdupq_n_s64(v));
    return { r, r };
}
static inline __m256i _mm256_andnot_si256(__m256i a, __m256i b) {
    return { vreinterpretq_s32_u32(vbicq_u32(vreinterpretq_u32_s32(b.lo), vreinterpretq_u32_s32(a.lo))),
             vreinterpretq_s32_u32(vbicq_u32(vreinterpretq_u32_s32(b.hi), vreinterpretq_u32_s32(a.hi))) };
}
static inline __m256d _mm256_castsi256_pd(__m256i a) { return { vreinterpretq_f64_s32(a.lo), vreinterpretq_f64_s32(a.hi) }; }
static inline __m256i _mm256_srli_epi64(__m256i a, int imm) {
    int64x2_t s = vdupq_n_s64(-imm);
    return { vreinterpretq_s32_u64(vshlq_u64(vreinterpretq_u64_s32(a.lo), s)),
             vreinterpretq_s32_u64(vshlq_u64(vreinterpretq_u64_s32(a.hi), s)) };
}
static inline __m256i _mm256_slli_epi64(__m256i a, int imm) {
    int64x2_t s = vdupq_n_s64(imm);
    return { vreinterpretq_s32_u64(vshlq_u64(vreinterpretq_u64_s32(a.lo), s)),
             vreinterpretq_s32_u64(vshlq_u64(vreinterpretq_u64_s32(a.hi), s)) };
}
static inline __m256i _mm256_and_si256(__m256i a, __m256i b) {
    return { vreinterpretq_s32_u32(vandq_u32(vreinterpretq_u32_s32(a.lo), vreinterpretq_u32_s32(b.lo))),
             vreinterpretq_s32_u32(vandq_u32(vreinterpretq_u32_s32(a.hi), vreinterpretq_u32_s32(b.hi))) };
}
static inline __m256i _mm256_sub_epi64(__m256i a, __m256i b) {
    return { vreinterpretq_s32_s64(vsubq_s64(vreinterpretq_s64_s32(a.lo), vreinterpretq_s64_s32(b.lo))),
             vreinterpretq_s32_s64(vsubq_s64(vreinterpretq_s64_s32(a.hi), vreinterpretq_s64_s32(b.hi))) };
}
static inline __m256i _mm256_cmpgt_epi64(__m256i a, __m256i b) {
    return { vreinterpretq_s32_u64(vcgtq_s64(vreinterpretq_s64_s32(a.lo), vreinterpretq_s64_s32(b.lo))),
             vreinterpretq_s32_u64(vcgtq_s64(vreinterpretq_s64_s32(a.hi), vreinterpretq_s64_s32(b.hi))) };
}
static inline __m256i _mm256_blendv_epi8(__m256i a, __m256i b, __m256i mask) {
    return { _mm_blendv_epi8(a.lo, b.lo, mask.lo), _mm_blendv_epi8(a.hi, b.hi, mask.hi) };
}
static inline __m256i _mm256_setr_epi32(int e0, int e1, int e2, int e3, int e4, int e5, int e6, int e7) {
    int32_t lo[4] = { e0, e1, e2, e3 }, hi[4] = { e4, e5, e6, e7 };
    return { vld1q_s32(lo), vld1q_s32(hi) };
}
static inline __m256d _mm256_mul_pd(__m256d a, __m256d b) { return { vmulq_f64(a.lo, b.lo), vmulq_f64(a.hi, b.hi) }; }
static inline __m256d _mm256_add_pd(__m256d a, __m256d b) { return { vaddq_f64(a.lo, b.lo), vaddq_f64(a.hi, b.hi) }; }
static inline __m256i _mm256_permutevar8x32_epi32(__m256i a, __m256i idx) {
    int32_t src[8], id[8], dst[8];
    vst1q_s32(src, a.lo); vst1q_s32(src + 4, a.hi);
    vst1q_s32(id, idx.lo); vst1q_s32(id + 4, idx.hi);
    for (int k = 0; k < 8; k++) dst[k] = src[id[k] & 7];
    return { vld1q_s32(dst), vld1q_s32(dst + 4) };
}
#ifndef _CMP_EQ_OQ
#define _CMP_EQ_OQ  0x00
#define _CMP_LT_OQ  0x11
#define _CMP_GT_OQ  0x1e
#define _CMP_NLT_UQ 0x15
#endif
static inline __m128 _mm_setzero_ps(void) { return vdupq_n_f32(0.0f); }
static inline __m128 _mm_fnmadd_ps(__m128 a, __m128 b, __m128 c) { return vfmsq_f32(c, a, b); }
static inline __m128 _mm_cmpeq_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(vceqq_f32(a, b)); }
static inline __m128 _mm_cmpgt_ps(__m128 a, __m128 b) { return vreinterpretq_f32_u32(vcgtq_f32(a, b)); }
static inline __m128 _mm_cmp_ps(__m128 a, __m128 b, int imm) {
    switch (imm) {
        case _CMP_EQ_OQ:  return vreinterpretq_f32_u32(vceqq_f32(a, b));
        case _CMP_GT_OQ:  return vreinterpretq_f32_u32(vcgtq_f32(a, b));
        case _CMP_NLT_UQ: return vreinterpretq_f32_u32(vmvnq_u32(vcltq_f32(a, b)));
        default:          return vreinterpretq_f32_u32(vceqq_f32(a, b));
    }
}
static inline __m128 _mm_blendv_ps(__m128 a, __m128 b, __m128 mask) {
    uint32x4_t m = vreinterpretq_u32_s32(vshrq_n_s32(vreinterpretq_s32_f32(mask), 31));
    return vbslq_f32(m, b, a);
}
static inline __m128d _mm_cmpunord_pd(__m128d a, __m128d b) {
    uint64x2_t eq = vandq_u64(vceqq_f64(a, a), vceqq_f64(b, b));
    return vreinterpretq_f64_u32(vmvnq_u32(vreinterpretq_u32_u64(eq)));
}
static inline __m128d _mm_blendv_pd(__m128d a, __m128d b, __m128d mask) {
    uint64x2_t m = vreinterpretq_u64_s64(vshrq_n_s64(vreinterpretq_s64_f64(mask), 63));
    return vbslq_f64(m, b, a);
}
static inline __m128d _mm_xor_pd(__m128d a, __m128d b) {
    return vreinterpretq_f64_u64(veorq_u64(vreinterpretq_u64_f64(a), vreinterpretq_u64_f64(b)));
}
static inline __m128i _mm_sign_epi32(__m128i a, __m128i b) {
    uint32x4_t z = vceqq_s32(b, vdupq_n_s32(0));
    uint32x4_t n = vcltq_s32(b, vdupq_n_s32(0));
    return vbslq_s32(z, vdupq_n_s32(0), vbslq_s32(n, vnegq_s32(a), a));
}
static inline int64_t _mm_extract_epi64(__m128i a, int idx) {
    return idx ? vgetq_lane_s64(vreinterpretq_s64_s32(a), 1) : vgetq_lane_s64(vreinterpretq_s64_s32(a), 0);
}
static inline __m128i _mm_cvtepu32_epi64(__m128i a) {
    return vreinterpretq_s32_u64(vmovl_u32(vget_low_u32(vreinterpretq_u32_s32(a))));
}
static inline __m128i _mm_slli_epi64(__m128i a, int imm) {
    return vreinterpretq_s32_u64(vshlq_u64(vreinterpretq_u64_s32(a), vdupq_n_s64(imm)));
}
static inline __m256i _mm256_add_epi64(__m256i a, __m256i b) {
    return { vreinterpretq_s32_s64(vaddq_s64(vreinterpretq_s64_s32(a.lo), vreinterpretq_s64_s32(b.lo))),
             vreinterpretq_s32_s64(vaddq_s64(vreinterpretq_s64_s32(a.hi), vreinterpretq_s64_s32(b.hi))) };
}
static inline __m256i _mm256_castpd_si256(__m256d a) {
    return { vreinterpretq_s32_f64(a.lo), vreinterpretq_s32_f64(a.hi) };
}
static inline __m128i _mm256_castsi256_si128(__m256i a) { return a.lo; }
static inline __m128i _mm_unpackhi_epi16(__m128i a, __m128i b) {
    return vreinterpretq_s32_s16(vzip2q_s16(vreinterpretq_s16_s32(a), vreinterpretq_s16_s32(b)));
}
static inline __m128d _mm_cmpgt_pd(__m128d a, __m128d b) {
    return vreinterpretq_f64_u64(vcgtq_f64(a, b));
}
static inline __m128d _mm_cmpeq_pd(__m128d a, __m128d b) {
    return vreinterpretq_f64_u64(vceqq_f64(a, b));
}
static inline __m128i _mm_unpacklo_epi16(__m128i a, __m128i b) {
    return vreinterpretq_s32_s16(vzip1q_s16(vreinterpretq_s16_s32(a), vreinterpretq_s16_s32(b)));
}
static inline __m128i _mm_adds_epu16(__m128i a, __m128i b) {
    return vreinterpretq_s32_u16(vqaddq_u16(vreinterpretq_u16_s32(a), vreinterpretq_u16_s32(b)));
}
