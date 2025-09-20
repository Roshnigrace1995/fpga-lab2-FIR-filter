# Lab 2 — FIR Filter (Vivado HLS → RTL → Vivado)
**Author:** Roshni Grace Vijayan

This repo contains a 16-tap FIR filter implemented three ways:
- **Baseline** (no HLS optimizations)
- **Pipelined** (outer sample loop pipelined, II=1)
- **Unrolled** (inner MAC loop unrolled by 4)

Each version was verified by C Simulation, synthesized in HLS (latency/II/resources), co-simulated (RTL), and exported to Vivado for schematic and (optional) RTL sim/waveforms.

