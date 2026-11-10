/*
 * Unit tests for electrostatics physics calculations and number formatting.
 * Needs no window or raylib.
 */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "physics/charge_distribution.h"
#include "physics/constants.h"
#include "visualization/numbers.h"

static int failures = 0;

static void check_close(const char *name, double got, double want)
{
    double tol = fabs(want) * 1e-12 + 1e-300;
    if (fabs(got - want) > tol) {
        printf("FAIL %s: got %.17g, want %.17g\n", name, got, want);
        failures++;
    }
}

static void check_str(const char *name, const char *got, const char *want)
{
    if (strcmp(got, want) != 0) {
        printf("FAIL %s: got \"%s\", want \"%s\"\n", name, got, want);
        failures++;
    }
}

static void test_single_charge_and_singularity(void)
{
    PointCharge pos = charge_positive(vec2(0.0, 0.0));
    Vec2 e_x = point_charge_field(&pos, vec2(2.0, 0.0));
    check_close("single +e @ (2,0) x", e_x.x, COULOMB_K * ELEMENTARY_CHARGE / 4.0);
    check_close("single +e @ (2,0) y", e_x.y, 0.0);

    PointCharge neg = charge_negative(vec2(1.0, 2.0));
    Vec2 e_y = point_charge_field(&neg, vec2(1.0, -2.0));
    check_close("single -e @ (1,-2) x", e_y.x, 0.0);
    check_close("single -e @ (1,-2) y", e_y.y, COULOMB_K * ELEMENTARY_CHARGE / 16.0);

    Vec2 e_zero = point_charge_field(&neg, vec2(1.0, 2.0));
    check_close("singularity x", e_zero.x, 0.0);
    check_close("singularity y", e_zero.y, 0.0);
}

static void test_superposition_and_forces(void)
{
    ChargeSystem sys;
    charge_system_init(&sys);
    charge_system_add(&sys, charge_positive(vec2(0.0, 0.0)));
    charge_system_add(&sys, charge_negative(vec2(3.0, 0.0)));
    charge_system_add(&sys, charge_positive(vec2(0.0, 4.0)));

    /* Midpoint between +e at (0,0) and -e at (3,0): (1.5, 0) */
    Vec2 e_mid = charge_system_electric_field(&sys, vec2(1.5, 0.0));
    double d_01 = 1.5;
    double d_2 = hypot(1.5, -4.0);
    double want_ex = (2.0 * COULOMB_K * ELEMENTARY_CHARGE / (d_01 * d_01)) +
                     COULOMB_K * ELEMENTARY_CHARGE * 1.5 / (d_2 * d_2 * d_2);
    double want_ey = COULOMB_K * ELEMENTARY_CHARGE * (-4.0) / (d_2 * d_2 * d_2);
    check_close("superposition x", e_mid.x, want_ex);
    check_close("superposition y", e_mid.y, want_ey);

    /* Newton's third law: internal electrostatic forces sum to zero. */
    Vec2 f0 = charge_system_electric_force(&sys, 0);
    Vec2 f1 = charge_system_electric_force(&sys, 1);
    Vec2 f2 = charge_system_electric_force(&sys, 2);
    Vec2 f_sum = vec2_add(vec2_add(f0, f1), f2);
    double scale = COULOMB_K * ELEMENTARY_CHARGE * ELEMENTARY_CHARGE / 9.0;
    if (fabs(f_sum.x) > scale * 1e-12 || fabs(f_sum.y) > scale * 1e-12) {
        printf("FAIL net internal force: (%.17g, %.17g)\n", f_sum.x, f_sum.y);
        failures++;
    }

    /* Check force on charge 0: attracted (+x) to -e at (3,0) and repelled (-y) by +e at (0,4). */
    double f0_x_want = COULOMB_K * ELEMENTARY_CHARGE * ELEMENTARY_CHARGE / 9.0;
    double f0_y_want = -COULOMB_K * ELEMENTARY_CHARGE * ELEMENTARY_CHARGE / 16.0;
    check_close("force[0].x", f0.x, f0_x_want);
    check_close("force[0].y", f0.y, f0_y_want);

    /* Stack pop and clear behavior */
    PointCharge popped;
    if (!charge_system_pop(&sys, &popped) || sys.count != 2 ||
        popped.kind != CHARGE_POSITIVE) {
        printf("FAIL pop\n");
        failures++;
    }
    charge_system_clear(&sys);
    if (sys.count != 0 || charge_system_pop(&sys, &popped)) {
        printf("FAIL clear/empty pop\n");
        failures++;
    }
    charge_system_free(&sys);
}

static void test_number_formatting(void)
{
    char x[64], y[64];
    format_vec2_lines(vec2(-2.3e-32, 1.4427036798e-13), x, y, sizeof x);
    check_str("vec2 x", x, "(-2.30e-32,");
    check_str("vec2 y", y, " 1.44e-13)");

    char n[64];
    format_scalar(5e-14, n, sizeof n);
    check_str("format 5e-14", n, "5.00e-14");
    format_scalar(0.0, n, sizeof n);
    check_str("format 0", n, "0.00e+00");
    format_scalar(-0.0, n, sizeof n);
    check_str("format -0", n, "0.00e+00");
}

int main(void)
{
    test_single_charge_and_singularity();
    test_superposition_and_forces();
    test_number_formatting();

    if (failures == 0) {
        printf("All tests passed.\n");
        return 0;
    }
    return 1;
}
