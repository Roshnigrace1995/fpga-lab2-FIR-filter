# FPGA Lab 2 – FIR Filter Optimization

This repository contains the implementation and evaluation of a **Finite Impulse Response (FIR) Filter** using Vivado HLS.  
The project explores **three implementations**:  
- **Baseline** (no optimizations)  
- **Loop Unrolling**  
- **Loop Pipelining**  

Each version is tested with the same testbench, and results are compared in terms of **latency, throughput, and hardware utilization**.

---

## Repository Structure

├── README.md # Project documentation
├── tb_fir_filter.cpp # Common testbench
├── fir_filter.h # Shared header (coefficients, constants)
├── baseline_fir_filter.cpp # Baseline implementation
├── pipeline_fir_filter.cpp # Loop pipelining implementation
├── unroll_fir_filter.cpp # Loop unrolling implementation
## How to Run

1. Open **Vivado HLS 2019.2** (or compatible version).  
2. Create a new project and import the required source files.  
3. Select the top function (`fir_filter`) from the chosen implementation (baseline, pipeline, or unroll).  
4. Run the following steps inside HLS:  
   - **C Simulation** (CSim)  
   - **C Synthesis**  
   - **RTL Co-Simulation**  
   - **Export RTL** (optional for FPGA implementation)  
5. For schematic visualization, import the synthesized RTL (`fir_filter.v`) into Vivado and open the **RTL Schematic**.

---

## Results Summary

- **Baseline:** Low resource usage, very high latency.  
- **Unrolling:** Improved performance vs. baseline, but increased DSP and LUT usage.  
- **Pipelining:** Best throughput (II = 1, latency ~138 cycles), but required significant hardware resources.  

This demonstrates the **trade-off between performance and area** when applying HLS optimizations.

---

## Repository Link

📌 GitHub Repo: [fpga-lab2-FIR-filter](https://github.com/Roshnigrace1995/fpga-lab2-FIR-filter)

---

## Author

Roshni Grace Vijayan  
Lehigh University – ECE Graduate Student
