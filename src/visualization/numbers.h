#ifndef ELECTROSTATIC_VISUALIZATION_NUMBERS_H
#define ELECTROSTATIC_VISUALIZATION_NUMBERS_H

#include <stddef.h>
#include "physics/vec2.h"

/* Formats a floating-point scalar in compact scientific notation. */
void format_scalar(double value, char *out, size_t cap);

/* Formats a 2D vector into two separate display lines for x and y. */
void format_vec2_lines(Vec2 v, char *x_line, char *y_line, size_t cap);

#endif
