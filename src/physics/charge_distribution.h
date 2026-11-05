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

#endif
