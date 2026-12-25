#include "utfuel_config.h"

#include <float.h>
#include <stddef.h>


static const utfuel_vehicle_config_t vehicle_config =
{
    /*
     * Valores TEMPORÁRIOS.
     *
     * Devem ser substituídos pelos dados reais
     * do veículo utilizado.
     */

    .tire_circumference_m = 1.60f,

    .final_drive_ratio = 4.0f,

    .gear_ratios =
    {
        3.00f,
        2.10f,
        1.60f,
        1.30f,
        1.05f,
        0.85f
    },

    .shift_rpm =
    {
        9000,
        9000,
        9000,
        9000,
        9000,
        9000
    }
};


const utfuel_vehicle_config_t *
utfuel_get_vehicle_config(void)
{
    return &vehicle_config;
}


bool utfuel_vehicle_config_is_valid(
    const utfuel_vehicle_config_t *config
)
{
    if (config == NULL ||
        !(config->tire_circumference_m > 0.0f && config->tire_circumference_m < FLT_MAX) ||
        !(config->final_drive_ratio > 0.0f && config->final_drive_ratio < FLT_MAX))
    {
        return false;
    }

    for (unsigned int i = 0; i < UTFUEL_GEAR_COUNT; i++)
    {
        float ratio = config->gear_ratios[i];
        if (!(ratio > 0.0f && ratio < FLT_MAX) || config->shift_rpm[i] == 0)
        {
            return false;
        }

        if (i > 0 && config->gear_ratios[i - 1] <= ratio)
        {
            return false;
        }
    }

    return true;
}
