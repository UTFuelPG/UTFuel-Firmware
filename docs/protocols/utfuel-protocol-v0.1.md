# UTFuel Communication Protocol

Version: 0.1

## Purpose

Initial communication protocol used between the UTFuel TestBench
and the UTFuel firmware during HOST and bench development.

Each message is ASCII encoded and terminated by a newline (`\n`).

---

## Input packet

Format:

IN,<sequence>,<tps_voltage>,<map_voltage>,<clt_resistance>,<iat_resistance>,<battery_voltage>,<rpm>,<speed>

Example:

IN,1001,3.50,2.10,1200,2500,13.80,8500,90.0

Fields:

| Field | Unit |
| --- | --- |
| sequence | unsigned 32-bit integer |
| tps_voltage | V, finite non-negative decimal |
| map_voltage | V, finite non-negative decimal |
| clt_resistance | ohm, finite non-negative decimal |
| iat_resistance | ohm, finite non-negative decimal |
| battery_voltage | V, finite non-negative decimal |
| rpm | unsigned 32-bit integer |
| speed | km/h, finite non-negative decimal |

### Input validation

The HOST firmware accepts input lines up to 255 ASCII characters. Numeric fields use a period as the decimal separator. It rejects packets with missing or extra fields, invalid numeric values, non-finite floating-point values, negative voltage/resistance/speed values, or sequence/RPM values outside the `uint32_t` range. A rejected packet does not update the parsed input.

No upper engineering limits are defined here for sensor voltages, resistances, battery voltage, or speed. TPS and MAP conversion apply their own calibration behavior after parsing.

---

## Output packet

Format:

OUT,<sequence>,<rpm>,<tps>,<map>,<battery>,<speed>,<gear>,<shift>

Example:

OUT,1001,8500,75.00,90.20,13.80,90.00,3,0

The `OUT` fields are sequence (uint32), RPM (uint32), TPS (percent), MAP
(kPa), battery (V), speed (km/h), gear (`-1` unknown, `0` neutral, `1`–`6`),
and shift warning (`0` or `1`). CLT and IAT are not included in this protocol
version.

---

## Ping

Request:

PING,<sequence>

Response:

PONG,<sequence>

The HOST firmware accepts only a decimal `uint32_t` sequence followed by the end of the line. Extra fields and values outside the `uint32_t` range are rejected.

---

## Error

Format:

ERR,<sequence>,<error_code>

Example:

ERR,1001,INVALID_PACKET

For a malformed `IN` packet, the HOST firmware returns the sequence when the
`IN` prefix and unsigned 32-bit sequence can still be parsed. It uses sequence
`0` when that cannot be done. This lets the TestBench correlate most rejected
requests without accepting the rest of the malformed packet.
