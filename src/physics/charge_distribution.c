#include "physics/charge_distribution.h"

#include <stdlib.h>

void charge_system_init(ChargeSystem *sys)
{
    sys->items = NULL;
    sys->count = 0;
    sys->capacity = 0;
}

void charge_system_free(ChargeSystem *sys)
{
    free(sys->items);
    charge_system_init(sys);
}

void charge_system_clear(ChargeSystem *sys)
{
    sys->count = 0;
}
