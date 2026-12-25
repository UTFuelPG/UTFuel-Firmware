#ifndef UTFUEL_CORE_H
#define UTFUEL_CORE_H

#include <stdbool.h>

#include "utfuel_types.h"

bool utfuel_core_init(void);

void utfuel_core_update(void);

utfuel_state_t utfuel_core_get_state(void);

#endif
