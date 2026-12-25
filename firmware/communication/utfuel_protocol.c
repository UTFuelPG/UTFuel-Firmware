#include "utfuel_protocol.h"

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define UTFUEL_MAX_INPUT_LINE 255
#define UTFUEL_MAX_FIELD_SIZE 63


static bool parse_field(
    const char **cursor,
    char delimiter,
    char *field,
    size_t field_size
)
{
    if (cursor == NULL || *cursor == NULL || field == NULL || field_size == 0)
    {
        return false;
    }

    const char *start = *cursor;
    const char *end = start;

    while (*end != '\0' && *end != delimiter && *end != '\r' && *end != '\n')
    {
        end++;
    }

    const char *trimmed_start = start;
    const char *trimmed_end = end;

    while (trimmed_start < trimmed_end && isspace((unsigned char)*trimmed_start))
    {
        trimmed_start++;
    }

    while (trimmed_end > trimmed_start && isspace((unsigned char)trimmed_end[-1]))
    {
        trimmed_end--;
    }

    size_t length = (size_t)(trimmed_end - trimmed_start);
    if (length == 0 || length >= field_size)
    {
        return false;
    }

    memcpy(field, trimmed_start, length);
    field[length] = '\0';

    if (delimiter == ',')
    {
        if (*end != ',')
        {
            return false;
        }
        *cursor = end + 1;
    }
    else
    {
        while (*end == '\r' || *end == '\n' || isspace((unsigned char)*end))
        {
            end++;
        }
        if (*end != '\0')
        {
            return false;
        }
        *cursor = end;
    }

    return true;
}


static bool parse_uint32_field(
    const char **cursor,
    char delimiter,
    uint32_t *value
)
{
    char field[UTFUEL_MAX_FIELD_SIZE];
    if (!parse_field(cursor, delimiter, field, sizeof(field)))
    {
        return false;
    }

    for (const char *p = field; *p != '\0'; p++)
    {
        if (!isdigit((unsigned char)*p))
        {
            return false;
        }
    }

    errno = 0;
    char *end = NULL;
    unsigned long parsed = strtoul(field, &end, 10);
    if (errno == ERANGE || end == field || *end != '\0' || parsed > UINT32_MAX)
    {
        return false;
    }

    *value = (uint32_t)parsed;
    return true;
}


static bool parse_float_field(
    const char **cursor,
    char delimiter,
    float *value
)
{
    char field[UTFUEL_MAX_FIELD_SIZE];
    if (!parse_field(cursor, delimiter, field, sizeof(field)))
    {
        return false;
    }

    errno = 0;
    char *end = NULL;
    float parsed = strtof(field, &end);
    if (errno == ERANGE || end == field || *end != '\0' || !isfinite(parsed))
    {
        return false;
    }

    *value = parsed;
    return true;
}


bool utfuel_protocol_parse_input(
    const char *line,
    utfuel_raw_input_t *input
)
{
    if (line == NULL || input == NULL)
    {
        return false;
    }

    size_t line_length = strlen(line);
    if (line_length == 0 || line_length > UTFUEL_MAX_INPUT_LINE)
    {
        return false;
    }

    const char *cursor = line;
    char prefix[UTFUEL_MAX_FIELD_SIZE];
    uint32_t sequence;
    uint32_t rpm;
    utfuel_raw_input_t parsed = {0};

    if (!parse_field(&cursor, ',', prefix, sizeof(prefix)) || strcmp(prefix, "IN") != 0 ||
        !parse_uint32_field(&cursor, ',', &sequence) ||
        !parse_float_field(&cursor, ',', &parsed.tps_voltage) ||
        !parse_float_field(&cursor, ',', &parsed.map_voltage) ||
        !parse_float_field(&cursor, ',', &parsed.coolant_resistance) ||
        !parse_float_field(&cursor, ',', &parsed.intake_resistance) ||
        !parse_float_field(&cursor, ',', &parsed.battery_voltage) ||
        !parse_uint32_field(&cursor, ',', &rpm) ||
        !parse_float_field(&cursor, '\0', &parsed.vehicle_speed_kmh))
    {
        return false;
    }

    if (parsed.tps_voltage < 0.0f || parsed.map_voltage < 0.0f ||
        parsed.coolant_resistance < 0.0f || parsed.intake_resistance < 0.0f ||
        parsed.battery_voltage < 0.0f || parsed.vehicle_speed_kmh < 0.0f)
    {
        return false;
    }

    parsed.sequence_id = sequence;
    parsed.engine_rpm = rpm;
    *input = parsed;

    return true;
}


bool utfuel_protocol_extract_input_sequence(
    const char *line,
    uint32_t *sequence_id
)
{
    if (line == NULL || sequence_id == NULL)
    {
        return false;
    }

    size_t line_length = strlen(line);
    if (line_length == 0 || line_length > UTFUEL_MAX_INPUT_LINE)
    {
        return false;
    }

    const char *cursor = line;
    char prefix[UTFUEL_MAX_FIELD_SIZE];
    uint32_t parsed_sequence;

    if (!parse_field(&cursor, ',', prefix, sizeof(prefix)) || strcmp(prefix, "IN") != 0 ||
        !parse_uint32_field(&cursor, ',', &parsed_sequence))
    {
        return false;
    }

    *sequence_id = parsed_sequence;
    return true;
}


bool utfuel_protocol_is_ping(
    const char *line,
    uint32_t *sequence_id
)
{
    if (line == NULL || sequence_id == NULL)
    {
        return false;
    }

    size_t line_length = strlen(line);
    if (line_length == 0 || line_length > UTFUEL_MAX_INPUT_LINE)
    {
        return false;
    }

    const char *cursor = line;
    char prefix[UTFUEL_MAX_FIELD_SIZE];
    uint32_t parsed_sequence;

    if (!parse_field(&cursor, ',', prefix, sizeof(prefix)) || strcmp(prefix, "PING") != 0 ||
        !parse_uint32_field(&cursor, '\0', &parsed_sequence))
    {
        return false;
    }

    *sequence_id = parsed_sequence;

    return true;
}


int utfuel_protocol_format_output(
    char *buffer,
    size_t buffer_size,
    const utfuel_vehicle_data_t *data
)
{
    if (
        buffer == NULL ||
        data == NULL ||
        buffer_size == 0
    )
    {
        return -1;
    }

    return snprintf(
        buffer,
        buffer_size,

        "OUT,%lu,%lu,%.2f,%.2f,%.2f,%.2f,%d,%d\n",

        (unsigned long)data->sequence_id,
        (unsigned long)data->engine_rpm,

        data->tps_percent,
        data->map_kpa,
        data->battery_voltage,
        data->vehicle_speed_kmh,

        (int)data->gear,

        data->shift_warning ? 1 : 0
    );
}


int utfuel_protocol_format_pong(
    char *buffer,
    size_t buffer_size,
    uint32_t sequence_id
)
{
    return snprintf(
        buffer,
        buffer_size,
        "PONG,%lu\n",
        (unsigned long)sequence_id
    );
}
