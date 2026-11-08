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

bool charge_system_add(ChargeSystem *sys, PointCharge charge)
{
    if (sys->count == sys->capacity) {
        size_t next_cap = sys->capacity ? sys->capacity * 2 : 16;
        PointCharge *buf = realloc(sys->items, next_cap * sizeof *buf);
        if (!buf) {
            return false;
        }
        sys->items = buf;
        sys->capacity = next_cap;
    }
    sys->items[sys->count++] = charge;
    return true;
}

bool charge_system_pop(ChargeSystem *sys, PointCharge *out)
{
    if (sys->count == 0) {
        return false;
    }
    sys->count--;
    if (out) {
        *out = sys->items[sys->count];
    }
    return true;
}

Vec2 charge_system_electric_field(const ChargeSystem *sys, Vec2 point)
{
    Vec2 total = vec2(0.0, 0.0);
    for (size_t i = 0; i < sys->count; i++) {
        total = vec2_add(total, point_charge_field(&sys->items[i], point));
    }
    return total;
}

Vec2 charge_system_electric_force(const ChargeSystem *sys, size_t index)
{
    const PointCharge *target = &sys->items[index];
    Vec2 field = vec2(0.0, 0.0);
    for (size_t i = 0; i < sys->count; i++) {
        if (i == index) {
            continue;
        }
        field = vec2_add(field, point_charge_field(&sys->items[i], target->position));
    }
    return vec2_scale(field, target->charge);
}
