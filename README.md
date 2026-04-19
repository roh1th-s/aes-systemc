# AES-128 implementation in SystemC

Barebones implementation of AES-128 encryption pass using SystemC HLS - done as a mini-project for a hardware acceleration course. It uses Galois Field arithmetic to perform S-box substitutions on the fly instead of using a precomputed lookup table.

- Verified on EDA playground. Here's the [playground link](https://www.edaplayground.com/x/e2jD).
- Synthesized using Cadence Stratus HLS, output artifacts are in [synth_artifacts](/synth_artifacts/)