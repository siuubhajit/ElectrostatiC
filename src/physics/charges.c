#include "physics/charges.h"
#include "physics/constants.h"

PointCharge charge_positive(Vec2 position)
{
    PointCharge c = {CHARGE_POSITIVE, ELEMENTARY_CHARGE, position};
    return c;
}

PointCharge charge_negative(Vec2 position)
{
    PointCharge c = {CHARGE_NEGATIVE, -ELEMENTARY_CHARGE, position};
    return c;
}

Vec2 point_charge_field(const PointCharge *src, Vec2 point)
{
    Vec2 r = vec2_sub(point, src->position);
    double dist = vec2_norm(r);
    if (dist == 0.0) {
        return vec2(0.0, 0.0);
    }
    double scale = COULOMB_K * src->charge / (dist * dist * dist);
    return vec2_scale(r, scale);
}
