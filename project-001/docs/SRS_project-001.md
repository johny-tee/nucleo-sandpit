# System Requirements Specification (SRS)
**Project ID:** project-001  
**System Name:** Simple SOS Signal Generator System  
**Version:** 2.0  
**Status:** Release Baseline  
**Date:** 2025-10-05  
**Author:** [Project Team / Requirements Engineer]  
**Approved by:** [System Owner / Project Manager]

---

## 1. General System Description

The system is a **stand-alone SOS distress signal generator**.  
When connected to a power source, it automatically generates a periodic SOS distress signal using a visual LED indication on the STM NUCLEO-F401RE development board.  
The purpose of the system is to provide a simple embedded implementation of an automatic, timed distress signal for demonstration, testing, or evaluation purposes.

### 1.1 Purpose
This document specifies the requirements for a Simple SOS Signal Generator System that provides both visual LED signaling and serial text output of distress signals.

### 1.2 Scope
The system shall automatically generate periodic SOS distress signals upon power-up without user intervention. The system includes visual signaling via onboard LED and serial text output with sequence tracking.

### 1.3 Definitions, Acronyms and Abbreviations
- **Dit (·):** Short signal element in Morse code
- **Dah (–):** Long signal element in Morse code  
- **Intra-character gap:** Pause between dits and dahs of the same letter
- **Inter-character gap:** Pause between letters
- **Inter-word gap:** Pause between words or repetitions
- **CRLF:** Carriage Return + Line Feed (\\r\\n)

---

## 2. Functional Requirements

### FR01: Automatic Activation and Periodic Signaling
Upon connection to the main power supply, the system shall automatically initialize and begin generating the SOS distress signal within **1 ± 0.2 seconds**.  
After activation, the SOS distress signal shall be generated repeatedly at a fixed interval of **10 ± 0.5 seconds**.

---

### FR02: Visual Signaling of Distress Signal
The SOS distress signal shall be indicated **visually** using the **onboard LED1** of the STM NUCLEO-F401RE board.  
During active signaling, LED1 shall **flash ON and OFF** to represent the Morse code elements — a short flash for a **dit (·)** and a long flash for a **dah (–)**.

---

### FR03: Morse Code Compliance
The SOS distress signal shall conform to the **International Morse Code** as defined in **ITU-R M.1677-1**, representing the sequence "· · · – – – · · ·".  
The timing of the signal shall adhere to the following relative durations:

| Element | Description | Duration (relative time units) |
|----------|--------------|--------------------------------|
| Dit (·) | short signal | 1 |
| Dah (–) | long signal | 3 |
| Intra-character gap | between dits and dahs of the same letter | 1 |
| Inter-character gap | between letters | 3 |
| Inter-word gap | between words or repetitions | 7 |

---

### FR04: SOS Signal Duration
The complete SOS distress signal sequence ("· · · – – – · · ·") shall have a total duration of **5 ± 1 seconds**, measured from the start of the first signal element to the end of the last element.

---

### FR05: Repetition Interval
The system shall initiate a new SOS signal sequence every **10 ± 0.5 seconds**, measured from the start of one sequence to the start of the next.

---

### FR06: Serial Message Transmission
With every new cycle of the SOS visual indication, the system shall transmit an **ASCII text message** over the serial communication interface. The message shall be transmitted at the **beginning** of each SOS cycle, synchronized with the start of the visual signal sequence.

---

### FR07: Serial Interface Configuration
The serial communication interface shall be configured with the following parameters:
- **Baud Rate:** 115200 bits per second
- **Data Bits:** 8
- **Parity:** None
- **Stop Bits:** 1
- **Flow Control:** None

---

### FR08: Message Formatting with Sequence Counter
The transmitted message shall consist of a **4-digit decimal sequence number**, followed by a colon and space, then the **ASCII characters 'S', 'O', 'S'**, followed by a **carriage return and line feed (CRLF)** sequence. The complete transmitted frame shall be: `XXXX: SOS\r\n` (where `XXXX` is the 4-digit sequence number).

---

### FR09: Sequence Counter Behavior
The sequence number shall start at `0000` upon system initialization (power-on). The sequence number shall increment by one for each complete SOS cycle. After reaching `9999`, the sequence number shall roll over to `0000`.

---

### FR10: Transmission Timing
The serial message transmission shall begin within **100 ms** of the start of the corresponding SOS visual sequence. The entire message shall be completely transmitted before the visual SOS sequence completes.

---

## 3. Non-Functional Requirements

### NFR01: Hardware Platform
The system shall be implemented on the **STM NUCLEO-F401RE** development board.  
The onboard **LED1** (connected to pin **PA5**) shall be used exclusively for visual distress signal indication.

---

### NFR02: Development Environment
The system shall be developed and built using the following software environment:
- **Operating System:** Microsoft Windows 11  
- **Integrated Development Environment (IDE):** Visual Studio Code  
- **Extensions/Plugins:** PlatformIO, C/C++ extension, GitHub integration  
- **Framework:** STM32Cube HAL  

This configuration shall serve as the standard development and integration platform for the project.

---

### NFR03: Reliability
The system shall operate continuously for at least **72 hours** without manual intervention or reset under normal laboratory conditions (ambient temperature **25 °C ± 5 °C**).

---

### NFR04: Maintainability
The system's source code shall conform to **MISRA C:2012** coding guidelines where applicable and include inline documentation consistent with the **Doxygen** documentation format.

---

### NFR05: Portability
The source code shall be written in a manner that allows migration to other **STM32 Nucleo** boards with minimal configuration changes (limited to GPIO pin reassignment and clock setup).

---

### NFR06: Power Supply
The system shall operate correctly with an input voltage of **3.3V ± 5%**. The system shall initialize and function correctly after a power-on reset without manual intervention.

---

### NFR07: Serial Communication Reliability
The serial interface shall maintain **bit error rate less than 10⁻⁶** under normal operating conditions when connected to a properly configured host system.

---

### NFR08: Serial Resource Usage
The serial communication shall utilize the **USART2 peripheral** of the STM32F401RE microcontroller, connected to the **ST-LINK Virtual COM Port** via pins **PA2 (TX)** and **PA3 (RX)**.

---

### NFR09: Sequence Counter Integrity
The sequence counter shall maintain correct incrementing behavior without skipping, duplicating, or corrupting values throughout continuous operation. The counter shall be implemented using a 16-bit unsigned integer with explicit rollover handling.

---

## 4. Verification & Validation Matrix — Functional Requirements

| ID | Requirement Title | Verification Method | Description of Verification Activity | Acceptance Criteria |
|----|-------------------|---------------------|--------------------------------------|---------------------|
| **FR01** | Automatic Activation and Periodic Signaling | **Test / Analysis** | Connect the system to main power and measure time from power-on to first LED activation, then measure the period between consecutive SOS sequences. | LED signaling starts within **1 ± 0.2 s** after power-on; SOS signal repeats every **10 ± 0.5 s**. |
| **FR02** | Visual Signaling of Distress Signal | **Inspection / Test** | Visually or electronically observe LED1 behavior during operation. Confirm ON/OFF flashing corresponds to Morse code elements. | LED1 flashes visibly to represent "dit" and "dah" elements of the SOS pattern. |
| **FR03** | Morse Code Compliance | **Analysis / Test** | Capture LED output using oscilloscope or logic analyzer and compare timing ratios of dits, dahs, and gaps to ITU-R M.1677-1 standard. | Measured timing ratios match **1 : 3 : 1 : 3 : 7** pattern within ± 10 % tolerance. |
| **FR04** | SOS Signal Duration | **Test** | Measure time from start to end of the SOS sequence using LED output trace. | Complete SOS sequence duration is **5 ± 1 s**. |
| **FR05** | Repetition Interval | **Test / Analysis** | Record multiple SOS sequences and measure interval between sequence start times. | New SOS sequence begins every **10 ± 0.5 s**, measured start-to-start. |
| **FR06** | Serial Message Transmission | **Test** | Connect system to PC serial monitor, observe received messages during multiple SOS cycles. | Message appears in serial monitor once per SOS cycle, synchronized with visual signal. |
| **FR07** | Serial Interface Configuration | **Test / Inspection** | Verify serial port configuration in code and confirm settings match requirements using serial terminal software. | Serial communication established at 115200 8N1 without framing errors. |
| **FR08** | Message Formatting | **Test / Analysis** | Capture serial data with protocol analyzer or terminal software in hex mode. | Transmitted data matches format: `XXXX: SOS\r\n` (4-digit sequence number, colon, space, 'SOS', CR LF). |
| **FR09** | Sequence Counter Behavior | **Test** | Power on the system and observe the sequence number in the serial messages over multiple cycles (at least 100 cycles). | Sequence number starts at 0000, increments by one each cycle, and rolls over from 9999 to 0000. |
| **FR10** | Transmission Timing | **Test** | Use oscilloscope or logic analyzer to measure time between start of LED activation and start of serial transmission. | Serial transmission begins within 100 ms of visual SOS sequence start. |

---

## 5. Verification & Validation Matrix — Non-Functional Requirements

| ID | Requirement Title | Verification Method | Description of Verification Activity | Acceptance Criteria |
|----|-------------------|---------------------|--------------------------------------|---------------------|
| **NFR01** | Hardware Platform | **Inspection** | Verify that the system is implemented on the STM NUCLEO-F401RE board and that LED1 (PA5) is configured for distress signal output. | System hardware matches the specified NUCLEO-F401RE board; LED1 operates as the designated output pin. |
| **NFR02** | Development Environment | **Analysis / Inspection** | Review build environment configuration, PlatformIO project files, and IDE settings to confirm compliance with defined toolchain. | Development performed using Windows 11, VS Code, PlatformIO, C/C++ extension, GitHub integration, and STM32Cube HAL. |
| **NFR03** | Reliability | **Test** | Operate the system continuously under normal lab conditions for 72 hours while monitoring LED signaling and MCU activity. | System maintains correct SOS signal operation for ≥ 72 hours without reset, lockup, or error. |
| **NFR04** | Maintainability | **Inspection / Analysis** | Review source code for adherence to MISRA C:2012 rules and Doxygen documentation format. Automated linting and documentation generation may be used. | Source code complies with MISRA C guidelines and successfully generates documentation via Doxygen. |
| **NFR05** | Portability | **Analysis / Demonstration** | Analyze hardware abstraction and project structure; attempt recompilation on an alternate STM32 Nucleo variant with minimal configuration changes. | System builds and runs correctly on another Nucleo board after limited configuration adjustments (GPIO and clock setup only). |
| **NFR06** | Power Supply | **Test** | Test operation of the system under minimum and maximum operational voltage using adjustable power supply and voltmeter. | System runs properly. All functional tests are passing in both min and max levels. |
| **NFR07** | Serial Communication Reliability | **Test** | Transmit continuous test pattern for 1 hour, compare sent/received data counts. | Bit error rate < 10⁻⁶ (zero errors acceptable for practical testing). |
| **NFR08** | Serial Resource Usage | **Inspection / Analysis** | Review microcontroller configuration and schematic to verify peripheral and pin assignments. | USART2 configured on PA2(TX)/PA3(RX), connected to ST-LINK VCP. |
| **NFR09** | Sequence Counter Integrity | **Test / Analysis** | Monitor serial output for 100+ consecutive cycles and verify sequence progression. Review code for proper rollover implementation. | Sequence numbers increment sequentially without gaps or duplicates; proper rollover from 9999 to 0000 occurs. |

---

## 6. Document Control

| Revision | Date | Author | Description |
|-----------|------|---------|-------------|
| **1.0** | 2025-10-05 | [Your Name / Project Team] | Initial release baseline of the System Requirements Specification for project-001. |
| **2.0** | 2025-10-05 | [Your Name / Project Team] | Added serial communication functionality with sequence counter (FR06-FR10, NFR07-NFR09). Updated V&V matrices. |

---

## 7. Assumptions and Dependencies
- The system operates as a standalone device without user input
- Host PC serial terminal is properly configured to receive messages
- ST-LINK USB connection provides both programming and serial communication capabilities
- No error handling required for serial transmission failures

---

## 8. Risks and Mitigations
- **Risk:** Chosen time unit T may not align optimally with hardware timer capabilities
  - **Mitigation:** Select time unit T as a multiple of the system tick timer period
- **Risk:** Serial transmission may not complete before visual sequence ends
  - **Mitigation:** Ensure message transmission time is calculated and verified against timing requirements
- **Risk:** Sequence counter rollover logic may contain off-by-one errors
  - **Mitigation:** Implement and test rollover logic with boundary value analysis

---

# 6. Document Control

| Revision | Date | Author | Description |
|-----------|------|---------|-------------|
| **1.1** | 2025-10-16 | [Your Name / Project Team] | Initial release baseline of the System Requirements Specification for project-001. |
