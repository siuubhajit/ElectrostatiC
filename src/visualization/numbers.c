#include "visualization/numbers.h"

#include <math.h>
#include <stdio.h>

void format_scalar(double value, char *out, size_t cap)
{
    if (!isfinite(value)) {
        snprintf(out, cap, "%g", value);
        return;
    }
    if (value == 0.0) {
        snprintf(out, cap, "0.00e+00");
        return;
    }
    snprintf(out, cap, "%.2e", value);
}

void format_vec2_lines(Vec2 v, char *x_line, char *y_line, size_t cap)
{
    char sx[48], sy[48];
    format_scalar(v.x, sx, sizeof sx);
    format_scalar(v.y, sy, sizeof sy);
    snprintf(x_line, cap, "(%s,", sx);
    snprintf(y_line, cap, " %s)", sy);
}
