#ifndef ELECTROSTATIC_PHYSICS_CHARGE_DISTRIBUTION_H
#define ELECTROSTATIC_PHYSICS_CHARGE_DISTRIBUTION_H

#include <stdbool.h>
#include <stddef.h>
#include "physics/charges.h"

/* Dynamic collection of stationary point charges governed by superposition. */
typedef struct {
    PointCharge *items;
    size_t count;
    size_t capacity;
} ChargeSystem;

void charge_system_init(ChargeSystem *sys);
void charge_system_free(ChargeSystem *sys);

/* Clears all charges while retaining allocated storage. */
void charge_system_clear(ChargeSystem *sys);

/* Appends a charge. Returns false on allocation failure. */
bool charge_system_add(ChargeSystem *sys, PointCharge charge);

/* Pops the most recently added charge into `out` (optional). Returns false if empty. */
bool charge_system_pop(ChargeSystem *sys, PointCharge *out);

/* Net electric field at `point` from all charges in `sys`. */
Vec2 charge_system_electric_field(const ChargeSystem *sys, Vec2 point);

/* Net electrostatic force exerted on charge `index` by all other charges in `sys`. */
Vec2 charge_system_electric_force(const ChargeSystem *sys, size_t index);

#endif
