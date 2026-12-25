#include <stdio.h>

#include "utfuel_core.h"
#include "utfuel_config.h"
#include "utfuel_hal.h"

static bool fake_hal_init_ok = false;
static bool fake_input_available = false;
static utfuel_raw_input_t fake_input;
static unsigned int send_count = 0;
static utfuel_vehicle_data_t last_output;


bool utfuel_hal_init(void)
{
    return fake_hal_init_ok;
}


bool utfuel_hal_read_inputs(utfuel_raw_input_t *input)
{
    if (!fake_input_available)
    {
        return false;
    }

    *input = fake_input;
    fake_input_available = false;
    return true;
}


void utfuel_hal_send_vehicle_data(const utfuel_vehicle_data_t *data)
{
    last_output = *data;
    send_count++;
}


static int assert_int(const char *name, int expected, int actual)
{
    if (expected != actual)
    {
        printf("[FAIL] %s | expected %d | actual %d\n", name, expected, actual);
        return 1;
    }

    printf("[PASS] %s\n", name);
    return 0;
}


int main(void)
{
    int failures = 0;

    failures += assert_int("HAL init failure is reported", 0, utfuel_core_init());
    failures += assert_int("Failed initialization sets FAULT", UTFUEL_STATE_FAULT, utfuel_core_get_state());

    fake_input_available = true;
    utfuel_core_update();
    failures += assert_int("FAULT prevents processing", 0, (int)send_count);

    fake_hal_init_ok = true;
    failures += assert_int("HAL can initialize", 1, utfuel_core_init());
    failures += assert_int("Successful initialization sets READY", UTFUEL_STATE_READY, utfuel_core_get_state());

    fake_input = (utfuel_raw_input_t){
        .sequence_id = 1,
        .engine_rpm = 1000,
        .vehicle_speed_kmh = 0.0f,
        .tps_voltage = 0.5f,
        .map_voltage = 0.5f
    };
    fake_input_available = true;
    utfuel_core_update();
    failures += assert_int("Normal sample sets RUNNING", UTFUEL_STATE_RUNNING, utfuel_core_get_state());
    failures += assert_int("Unavailable CLT is marked invalid", 0, last_output.coolant_temp_valid);
    failures += assert_int("Unavailable IAT is marked invalid", 0, last_output.intake_temp_valid);

    const utfuel_vehicle_config_t *config = utfuel_get_vehicle_config();
    float speed_kmh =
        (9000.0f / (config->gear_ratios[0] * config->final_drive_ratio)) /
        60.0f * config->tire_circumference_m * 3.6f;
    fake_input.engine_rpm = 9000;
    fake_input.vehicle_speed_kmh = speed_kmh;
    fake_input_available = true;
    utfuel_core_update();
    failures += assert_int("Shift threshold sets WARNING", UTFUEL_STATE_WARNING, utfuel_core_get_state());
    failures += assert_int("Shift warning is included in output", 1, last_output.shift_warning);

    if (failures > 0)
    {
        printf("\nCore tests failed: %d\n", failures);
        return 1;
    }

    printf("\nAll core tests passed.\n");
    return 0;
}
