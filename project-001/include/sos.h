/**
 * @file sos.h
 * @brief SOS signal generator public interface
 *
 * This header exposes the public API for the SOS generator.
 */

#ifndef SOS_H
#define SOS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Initialize SOS subsystem and LED pin. */
void SOS_Init(void);

/**
 * Send the SOS Morse sequence once (blocking). The function will respect
 * timing defined by the unit duration configured at build/runtime.
 */
void SOS_SendOnce(void);

/** Set the unit period in milliseconds. Must be > 0. */
void SOS_SetUnitMs(uint32_t unit_ms);

#ifdef __cplusplus
}
#endif

#endif /* SOS_H */
