#include <math.h>
#include <float.h>

#include "utfuel_gear.h"

#include "../../config/utfuel_config.h"


#define GEAR_RATIO_TOLERANCE 0.08f
#define GEAR_HYSTERESIS 0.04f


utfuel_gear_t utfuel_update_gear(
    uint32_t engine_rpm,
    float vehicle_speed_kmh,
    utfuel_gear_t previous_gear
)
{
    if (engine_rpm < 500 || !isfinite(vehicle_speed_kmh) || vehicle_speed_kmh < 0.0f)
    {
        return UTFUEL_GEAR_UNKNOWN;
    }

    if (vehicle_speed_kmh < 2.0f)
    {
        return UTFUEL_GEAR_NEUTRAL;
    }

    const utfuel_vehicle_config_t *config =
        utfuel_get_vehicle_config();

    if (!utfuel_vehicle_config_is_valid(config))
    {
        return UTFUEL_GEAR_UNKNOWN;
    }


    float vehicle_speed_ms =
        vehicle_speed_kmh / 3.6f;


    float wheel_rps =
        vehicle_speed_ms /
        config->tire_circumference_m;


    float wheel_rpm =
        wheel_rps * 60.0f;


    if (!isfinite(wheel_rpm) || wheel_rpm <= 0.0f)
    {
        return UTFUEL_GEAR_UNKNOWN;
    }


    float measured_ratio =
        (float)engine_rpm /
        (
            wheel_rpm *
            config->final_drive_ratio
        );


    float smallest_error = FLT_MAX;

    int best_gear = -1;


    for (
        int i = 0;
        i < UTFUEL_GEAR_COUNT;
        i++
    )
    {
        float error = fabsf(measured_ratio - config->gear_ratios[i]) /
            config->gear_ratios[i];


        if (error < smallest_error)
        {
            smallest_error = error;
            best_gear = i;
        }
    }


    if (previous_gear >= UTFUEL_GEAR_1 && previous_gear <= UTFUEL_GEAR_6)
    {
        unsigned int previous_index = (unsigned int)previous_gear - 1;
        float previous_error = fabsf(measured_ratio - config->gear_ratios[previous_index]) /
            config->gear_ratios[previous_index];

        if (previous_error <= GEAR_RATIO_TOLERANCE + GEAR_HYSTERESIS)
        {
            return previous_gear;
        }
    }

    if (best_gear >= 0 && smallest_error <= GEAR_RATIO_TOLERANCE)
    {
        return (utfuel_gear_t)(best_gear + 1);
    }

    return UTFUEL_GEAR_UNKNOWN;
}


utfuel_gear_t utfuel_detect_gear(
    uint32_t engine_rpm,
    float vehicle_speed_kmh
)
{
    return utfuel_update_gear(
        engine_rpm,
        vehicle_speed_kmh,
        UTFUEL_GEAR_UNKNOWN
    );
}
