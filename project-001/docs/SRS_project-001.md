# System Requirements Specification (SRS)
**Project ID:** project-001  
**System Name:** Simple SOS Signal Generator System  
**Version:** 1.0  
**Status:** Release Baseline  
**Date:** 2025-10-05  
**Author:** [Project Team / Requirements Engineer]  
**Approved by:** [System Owner / Project Manager]

---

# 1. General System Description
The system is a **stand-alone SOS distress signal generator**.  
When connected to a power source, it automatically generates a periodic SOS distress signal using a visual LED indication on the STM NUCLEO-F401RE development board.  
The purpose of the system is to provide a simple embedded implementation of an automatic, timed distress signal for demonstration, testing, or evaluation purposes.

---

# 2. Functional Requirements

## FR01: Automatic Activation and Periodic Signaling
Upon connection to the main power supply, the system shall automatically initialize and begin generating the SOS distress signal within **1 ± 0.2 seconds**.  
After activation, the SOS distress signal shall be generated repeatedly at a fixed interval of **10 ± 0.5 seconds**.

---

## FR02: Visual Signaling of Distress Signal
The SOS distress signal shall be indicated **visually** using the **onboard LED1** of the STM NUCLEO-F401RE board.  
During active signaling, LED1 shall **flash ON and OFF** to represent the Morse code elements — a short flash for a **dit (·)** and a long flash for a **dah (–)**.

---

## FR03: Morse Code Compliance
The SOS distress signal shall conform to the **International Morse Code** as defined in **ITU-R M.1677-1**, representing the sequence “· · · – – – · · ·”.  
The timing of the signal shall adhere to the following relative durations:

| Element | Description | Duration (relative time units) |
|----------|--------------|--------------------------------|
| Dit (·) | short signal | 1 |
| Dah (–) | long signal | 3 |
| Intra-character gap | between dits and dahs of the same letter | 1 |
| Inter-character gap | between letters | 3 |
| Inter-word gap | between words or repetitions | 7 |

---

## FR04: SOS Signal Duration
The complete SOS distress signal sequence (“· · · – – – · · ·”) shall have a total duration of **5 ± 1 seconds**, measured from the start of the first signal element to the end of the last element.

---

## FR05: Repetition Interval
The system shall initiate a new SOS signal sequence every **10 ± 0.5 seconds**, measured from the start of one sequence to the start of the next.

---

# 3. Non-Functional Requirements

## NFR01: Hardware Platform
The system shall be implemented on the **STM NUCLEO-F401RE** development board.  
The onboard **LED1** (connected to pin **PA5**) shall be used exclusively for visual distress signal indication.

---

## NFR02: Development Environment
The system shall be developed and built using the following software environment:
- **Operating System:** Microsoft Windows 11  
- **Integrated Development Environment (IDE):** Visual Studio Code  
- **Extensions/Plugins:** PlatformIO, C/C++ extension, GitHub integration  
- **Framework:** STM32Cube HAL  

This configuration shall serve as the standard development and integration platform for the project.

---

## NFR03: Reliability
The system shall operate continuously for at least **72 hours** without manual intervention or reset under normal laboratory conditions (ambient temperature **25 °C ± 5 °C**).

---

## NFR04: Maintainability
The system’s source code shall conform to **MISRA C:2012** coding guidelines where applicable and include inline documentation consistent with the **Doxygen** documentation format.

---

## NFR05: Portability
The source code shall be written in a manner that allows migration to other **STM32 Nucleo** boards with minimal configuration changes (limited to GPIO pin reassignment and clock setup).

---

## NFR06: Power Supply
The system shall operate correctly with an input voltage of 3.3V ± 5%. The system shall initialize and function correctly after a power-on reset without manual intervention.

---

# 4. Verification & Validation Matrix — Functional Requirements

| ID | Requirement Title | Verification Method | Description of Verification Activity | Acceptance Criteria |
|----|-------------------|---------------------|--------------------------------------|---------------------|
| **FR01** | Automatic Activation and Periodic Signaling | **Test / Analysis** | Connect the system to main power and measure time from power-on to first LED activation, then measure the period between consecutive SOS sequences. | LED signaling starts within **1 ± 0.2 s** after power-on; SOS signal repeats every **10 ± 0.5 s**. |
| **FR02** | Visual Signaling of Distress Signal | **Inspection / Test** | Visually or electronically observe LED1 behavior during operation. Confirm ON/OFF flashing corresponds to Morse code elements. | LED1 flashes visibly to represent “dit” and “dah” elements of the SOS pattern. |
| **FR03** | Morse Code Compliance | **Analysis / Test** | Capture LED output using oscilloscope or logic analyzer and compare timing ratios of dits, dahs, and gaps to ITU-R M.1677-1 standard. | Measured timing ratios match **1 : 3 : 1 : 3 : 7** pattern within ± 10 % tolerance. |
| **FR04** | SOS Signal Duration | **Test** | Measure time from start to end of the SOS sequence using LED output trace. | Complete SOS sequence duration is **5 ± 1 s**. |
| **FR05** | Repetition Interval | **Test / Analysis** | Record multiple SOS sequences and measure interval between sequence start times. | New SOS sequence begins every **10 ± 0.5 s**, measured start-to-start. |

---

# 5. Verification & Validation Matrix — Non-Functional Requirements

| ID | Requirement Title | Verification Method | Description of Verification Activity | Acceptance Criteria |
|----|-------------------|---------------------|--------------------------------------|---------------------|
| **NFR01** | Hardware Platform | **Inspection** | Verify that the system is implemented on the STM NUCLEO-F401RE board and that LED1 (PA5) is configured for distress signal output. | System hardware matches the specified NUCLEO-F401RE board; LED1 operates as the designated output pin. |
| **NFR02** | Development Environment | **Analysis / Inspection** | Review build environment configuration, PlatformIO project files, and IDE settings to confirm compliance with defined toolchain. | Development performed using Windows 11, VS Code, PlatformIO, C/C++ extension, GitHub integration, and STM32Cube HAL. |
| **NFR03** | Reliability | **Test** | Operate the system continuously under normal lab conditions for 72 hours while monitoring LED signaling and MCU activity. | System maintains correct SOS signal operation for ≥ 72 hours without reset, lockup, or error. |
| **NFR04** | Maintainability | **Inspection / Analysis** | Review source code for adherence to MISRA C:2012 rules and Doxygen documentation format. Automated linting and documentation generation may be used. | Source code complies with MISRA C guidelines and successfully generates documentation via Doxygen. |
| **NFR05** | Portability | **Analysis / Demonstration** | Analyze hardware abstraction and project structure; attempt recompilation on an alternate STM32 Nucleo variant with minimal configuration changes. | System builds and runs correctly on another Nucleo board after limited configuration adjustments (GPIO and clock setup only). |
| **NFR06** | Operational conditions | **Test** | Test operation of the system under minimum and maximum operational voltage using adjustable power supply and voltmeter. | Systems runs properly. All functional tests are passing in both min and max levels. |

---

# 6. Document Control

| Revision | Date | Author | Description |
|-----------|------|---------|-------------|
| **1.0** | 2025-10-05 | [Your Name / Project Team] | Initial release baseline of the System Requirements Specification for project-001. |
