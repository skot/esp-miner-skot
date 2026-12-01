#ifndef ASIC_INIT_H_
#define ASIC_INIT_H_

#include "global_state.h"
#include <stdint.h>

typedef enum {
    ASIC_INIT_COLD_BOOT,    // Fresh system startup - calls SERIAL_init()
    ASIC_INIT_RECOVERY      // Live recovery - only resets baud rate
} asic_init_mode_t;

/**
 * Put the ASIC power controls in a safe state before regulator setup.
 *
 * Holds ASIC reset low on every board. Proto additionally forces VDDIO off so
 * VDDIO and Vcore can later be enabled in a deterministic order.
 */
esp_err_t asic_prepare_power(const GlobalState *GLOBAL_STATE);

/**
 * Initialize or reinitialize ASIC chip(s)
 * 
 * Handles both cold boot initialization and live recovery scenarios.
 * Key difference: Cold boot does full UART init, recovery only resets baud.
 * 
 * @param mode ASIC_INIT_COLD_BOOT for startup, ASIC_INIT_RECOVERY for live recovery
 */
uint8_t asic_initialize(GlobalState *GLOBAL_STATE, asic_init_mode_t mode, uint32_t stabilization_delay_ms);

/**
 * Read every MC3 PVT voltage tap and log D0-D3 internal domain voltages per ASIC.
 * Diagnostic only: performs a voltage-sensor sweep, no PLL/work changes.
 */
void log_proto_pvt_stack_voltages(GlobalState *GLOBAL_STATE, const char *profile, uint8_t expected_chip_count);

/**
 * Re-qualify a running Proto chain from its current frequency to
 * POWER_MANAGEMENT_MODULE.frequency_value in 25 MHz steps, without a power cycle.
 * Returns 1 on success, 0 on failure (caller should power-cycle), -1 on over-temperature.
 */
int asic_proto_retarget_frequency(GlobalState *GLOBAL_STATE, float current_frequency_mhz);

#endif /* ASIC_INIT_H_ */
