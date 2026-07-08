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
###  Milestone 2 - Industrial Signal Conditioning & 64x ADC Oversampling Filter Loops.*
Implemented a Finite State Machine (FSM) architecture to handle low-current protection sweeps and real-time noise filtering.

###  Required Hardware Reference Layout
To prevent the probe pins from entering an unstable "floating antenna" state, a fixed reference voltage divider must be constructed on the breadboard:
1. Connect **Probe A (GPIO 32)** to a blank row.
2. Bridge that row to an adjacent row using a **1kΩ resistor**.
3. Connect **Probe B (GPIO 33)** into that second row.
4. Bridge the Probe B row straight to **GND** using a second **1kΩ resistor**.

###  Architectural Highlights
* **Phase 1 (Safety Pre-Sweep):** Code scans the passive network before power injection. If an unexpected high voltage shortcut (>3500 ADC units) is detected, the system automatically triggers a virtual breaker and halts to protect the ESP32 GPIO.
* **Phase 2 (Non-Blocking DSP Filter):** Replaced processing-heavy `for` loops with a fluid, non-blocking `if` iteration counter.
* **Oversampling Math Optimization:** Aggregates exactly 64 samples. Uses a single-clock-cycle bitwise right-shift operator (`>> 6`) instead of computationally heavy division logic to achieve a stable $\pm 2$ unit variance graph in the Serial Plotter.
