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
