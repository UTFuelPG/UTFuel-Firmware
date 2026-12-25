#include <stdio.h>
#include <string.h>

#include "utfuel_gear.h"
#include "utfuel_config.h"


static int assert_gear(
    const char *name,
    utfuel_gear_t expected,
    utfuel_gear_t actual
)
{
    if (expected != actual)
    {
        printf(
            "[FAIL] %s | expected gear %d | actual %d\n",
            name,
            expected,
            actual
        );

        return 1;
    }

    printf(
        "[PASS] %s | gear %d\n",
        name,
        actual
    );

    return 0;
}


static int assert_bool(
    const char *name,
    int expected,
    int actual
)
{
    if (expected != actual)
    {
        printf("[FAIL] %s | expected %d | actual %d\n", name, expected, actual);
        return 1;
    }

    printf("[PASS] %s\n", name);
    return 0;
}


static float calculate_speed_for_gear(
    unsigned int rpm,
    float gear_ratio
)
{
    const utfuel_vehicle_config_t *config =
        utfuel_get_vehicle_config();

    float wheel_rpm =
        (float)rpm /
        (
            gear_ratio *
            config->final_drive_ratio
        );

    float wheel_rps =
        wheel_rpm / 60.0f;

    float speed_ms =
        wheel_rps *
        config->tire_circumference_m;

    return speed_ms * 3.6f;
}


int main(void)
{
    int failures = 0;

    const utfuel_vehicle_config_t *config =
        utfuel_get_vehicle_config();

    failures += assert_bool(
        "Configured vehicle data is valid",
        1,
        utfuel_vehicle_config_is_valid(config)
    );

    utfuel_vehicle_config_t invalid_config;
    memcpy(&invalid_config, config, sizeof(invalid_config));
    invalid_config.gear_ratios[1] = invalid_config.gear_ratios[0];
    failures += assert_bool(
        "Duplicate gear ratios are invalid",
        0,
        utfuel_vehicle_config_is_valid(&invalid_config)
    );


    const unsigned int rpm = 6000;


    for (
        int i = 0;
        i < UTFUEL_GEAR_COUNT;
        i++
    )
    {
        float speed =
            calculate_speed_for_gear(
                rpm,
                config->gear_ratios[i]
            );

        utfuel_gear_t result =
            utfuel_detect_gear(
                rpm,
                speed
            );

        failures += assert_gear(
            "Gear detection",
            (utfuel_gear_t)(i + 1),
            result
        );
    }


    failures += assert_gear(
        "Vehicle stopped",
        UTFUEL_GEAR_NEUTRAL,
        utfuel_detect_gear(
            1000,
            0.0f
        )
    );


    failures += assert_gear(
        "Engine stopped",
        UTFUEL_GEAR_UNKNOWN,
        utfuel_detect_gear(
            0,
            50.0f
        )
    );

    float within_hysteresis_speed = calculate_speed_for_gear(6000, 2.70f);
    failures += assert_gear(
        "Previous gear is retained inside hysteresis",
        UTFUEL_GEAR_1,
        utfuel_update_gear(6000, within_hysteresis_speed, UTFUEL_GEAR_1)
    );

    float outside_hysteresis_speed = calculate_speed_for_gear(6000, 2.60f);
    failures += assert_gear(
        "Gear becomes unknown outside tolerance",
        UTFUEL_GEAR_UNKNOWN,
        utfuel_update_gear(6000, outside_hysteresis_speed, UTFUEL_GEAR_1)
    );

    failures += assert_gear(
        "Invalid speed is rejected",
        UTFUEL_GEAR_UNKNOWN,
        utfuel_update_gear(6000, -1.0f, UTFUEL_GEAR_1)
    );


    if (failures > 0)
    {
        printf(
            "\nGear tests failed: %d\n",
            failures
        );

        return 1;
    }


    printf(
        "\nAll gear tests passed.\n"
    );

    return 0;
}
