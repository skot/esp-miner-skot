#ifndef POWER_MANAGEMENT_TASK_H_
#define POWER_MANAGEMENT_TASK_H_

#include <stdint.h>

#define MAX_ASIC_TEMPS 8
#define MAX_VOLTAGE_DOMAINS 4

typedef struct
{
    float fan_perc;
    uint16_t fan_rpm;
    uint16_t fan2_rpm;
    float chip_temp_avg;
    float chip_temp2_avg;
    float asic_temps[MAX_ASIC_TEMPS];
    uint8_t asic_temp_count;
    float asic_voltages[MAX_ASIC_TEMPS];
    uint8_t asic_voltage_count;
    float domain_voltages[MAX_VOLTAGE_DOMAINS];
    uint8_t domain_voltage_count;
    float vr_temp;
    float voltage;
    float frequency_value;
    float actual_frequency;    
    float expected_hashrate;
    float power;
    float current;
    float core_voltage;
    float regulator_voltage;
    // MC3 internal series domains (D0..D3) per ASIC, mV; 0 = sensor invalid
    float asic_domain_mv[MAX_ASIC_TEMPS][4];
    uint8_t asic_domain_count;
    // Absolute per-domain throughput (% of ideal) from the latest qualification step
    float asic_domain_pct[MAX_ASIC_TEMPS][4];
    uint8_t asic_domain_pct_count;
    // Qualification progress (published while ASICs are being qualified)
    uint8_t qual_active;
    float qual_frequency;
    float qual_throughput;
    float qual_min_chip;
    int16_t qual_balance_mv;
    char qual_status[8];
} PowerManagementModule;

void POWER_MANAGEMENT_init_frequency(void * pvParameters);

void POWER_MANAGEMENT_task(void * pvParameters);

#endif
