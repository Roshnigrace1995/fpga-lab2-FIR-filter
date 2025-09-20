#ifndef FIR_FILTER_H
#define FIR_FILTER_H

#include <stdint.h>

#define N_TAPS     16
#define N_SAMPLES  256

static const int16_t COEFF[N_TAPS] = {
    1,  2,  0, -3,  0,  4, -5,  0,
    1, -2,  0, -3,  0,  4, -5,  0
};

// Saturate 32-bit to 16-bit signed
static inline int16_t sat16(int32_t v) {
    if (v >  32767) return  32767;
    if (v < -32768) return -32768;
    return (int16_t)v;
}

void fir_filter(const int16_t x[N_SAMPLES], int16_t y[N_SAMPLES]);

#endif
