#ifndef ELECTROSTATIC_PHYSICS_CHARGES_H
#define ELECTROSTATIC_PHYSICS_CHARGES_H

#include "physics/vec2.h"

typedef enum {
    CHARGE_POSITIVE,
    CHARGE_NEGATIVE
} ChargeKind;

/* Stationary point charge with charge in coulombs and position in meters. */
typedef struct {
    ChargeKind kind;
    double charge;
    Vec2 position;
} PointCharge;

/* Creates a positive elementary charge (+e). */
PointCharge charge_positive(Vec2 position);

/* Creates a negative elementary charge (-e). */
PointCharge charge_negative(Vec2 position);

/* Computes the electric field vector produced by `src` at `point` (N/C). */
Vec2 point_charge_field(const PointCharge *src, Vec2 point);

#endif
