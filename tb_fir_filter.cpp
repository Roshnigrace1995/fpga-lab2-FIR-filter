#include <iostream>
#include <fstream>
#include <iomanip>
#include <stdint.h>
#include "fir_filter.h"

// Golden reference (zero-padding)
static inline int16_t sat16_ref(int32_t v) {
    if (v >  32767) return  32767;
    if (v < -32768) return -32768;
    return (int16_t)v;
}
static void fir_golden(const int16_t x[N_SAMPLES], int16_t y[N_SAMPLES]) {
    for (int n = 0; n < N_SAMPLES; ++n) {
        int32_t acc = 0;
        for (int k = 0; k < N_TAPS; ++k) {
            int idx = n - k;
            int16_t xn = (idx >= 0) ? x[idx] : 0;
            acc += (int32_t)COEFF[k] * (int32_t)xn;
        }
        y[n] = sat16_ref(acc);
    }
}

int main() {
    int16_t x[N_SAMPLES] = {0};
    // Deterministic pattern: impulse + small ramp + alt sign
    for (int i = 0; i < N_SAMPLES; ++i) {
        if (i == 0) x[i] = 3000;
        else if (i < 16) x[i] = (int16_t)(i * 10);
        else x[i] = (int16_t)(((i % 23) - 11) * ((i & 1) ? 9 : 7));
    }

    int16_t y_dut[N_SAMPLES] = {0};
    int16_t y_gld[N_SAMPLES] = {0};

    fir_filter(x, y_dut);
    fir_golden(x, y_gld);

    int errors = 0;
    for (int i = 0; i < N_SAMPLES; ++i) {
        if (y_dut[i] != y_gld[i]) {
            if (errors < 16) {
                std::cout << "Mismatch @ " << std::setw(3) << i
                          << "  dut=" << std::setw(6) << y_dut[i]
                          << "  gld=" << std::setw(6) << y_gld[i] << "\n";
            }
            ++errors;
        }
    }

    std::ofstream f_dut("y_dut.txt"), f_gld("y_golden.txt");
    for (int i = 0; i < N_SAMPLES; ++i) {
        f_dut << y_dut[i] << "\n";
        f_gld << y_gld[i] << "\n";
    }

    if (errors == 0) {
        std::cout << "PASS: FIR output matches golden for all "
                  << N_SAMPLES << " samples.\n";
        return 0;
    } else {
        std::cout << "FAIL: " << errors << " mismatches.\n";
        return 1;
    }
}
