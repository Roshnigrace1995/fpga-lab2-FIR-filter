#include "fir_filter.h"

void fir_filter(const int16_t x[N_SAMPLES], int16_t y[N_SAMPLES]) {
#pragma HLS INTERFACE ap_memory port=x
#pragma HLS INTERFACE ap_memory port=y
#pragma HLS INTERFACE ap_ctrl_hs port=return

    int16_t d[N_TAPS];
#pragma HLS ARRAY_PARTITION variable=d complete dim=1

    // init delay line
    for (int k = 0; k < N_TAPS; ++k) {
#pragma HLS UNROLL
        d[k] = 0;
    }

sample_loop:
    for (int n = 0; n < N_SAMPLES; ++n) {
#pragma HLS PIPELINE II=1
        // shift in new sample
        for (int k = N_TAPS-1; k > 0; --k) {
#pragma HLS UNROLL
            d[k] = d[k-1];
        }
        d[0] = x[n];

        // MAC
        int32_t acc = 0;
        for (int k = 0; k < N_TAPS; ++k) {
#pragma HLS UNROLL
            acc += (int32_t)COEFF[k] * (int32_t)d[k];
        }
        y[n] = sat16(acc);
    }
}
