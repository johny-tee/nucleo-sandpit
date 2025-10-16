# Simple SOS Signal Generator (project-001)

Target: STM NUCLEO-F401RE (LED1 on PA5)

## Build & Flash (PlatformIO)

1. Install PlatformIO in VS Code.
2. Open this project folder.
3. Build: `PlatformIO: Build`
4. Upload: `PlatformIO: Upload` (ensure board connected via ST-LINK)

## Notes
- The timing unit is configured to ~185 ms so the full SOS sequence lasts ~5 s.
- The code uses HAL_Delay for simplicity; porting to an RTOS or timer-driven
  non-blocking approach is straightforward if required.
