#include "fir_filter.h"

void fir_filter(const int16_t x[N_SAMPLES], int16_t y[N_SAMPLES]) {
    for (int n = 0; n < N_SAMPLES; ++n) {
        int32_t acc = 0;

        // Unroll inner MAC by 4
        #pragma HLS UNROLL factor=4
        for (int k = 0; k < N_TAPS; ++k) {
            int idx = n - k;
            int16_t xn = (idx >= 0) ? x[idx] : 0;
            acc += (int32_t)COEFF[k] * (int32_t)xn;
        }
        y[n] = sat16(acc);
    }
}
