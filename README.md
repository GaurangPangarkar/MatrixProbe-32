# MatrixProbe-32: Autonomous In-Circuit Tester (ICT) Emulator

An industrial-grade hardware diagnostic firmware suite running natively on an ESP32 microcontroller. This system acts as an automated flying-probe style tester to map, verify, and diagnose component faults across multi-channel passive electronics networks.

##  Active Project Development Timeline

###  Milestone 1: Safe Probe Initialization Sequence (`/01_Safe_Probe_Init`)
- **Status:** Complete 
- **Objective:** Establish core system safety constraints and initialize the multi-channel test matrix.
- **Core Concepts Proven:** 
  - **Tri-State Logic Isolation:** Configured target GPIO test pins into a safe, High-Impedance (`INPUT`) configuration on boot to prevent active circuit shorting.
  - **Gatekeeper Execution Verification:** Implemented an array-based validation sweep that explicitly logs channel security states to the Serial interface at 115200 baud before transitioning a dedicated physical Status indicator LED `HIGH`.

---
*Next Up: Milestone 2 - Industrial Signal Conditioning & 64x ADC Oversampling Filter Loops.*