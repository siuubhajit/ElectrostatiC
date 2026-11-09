#ifndef ELECTROSTATIC_VISUALIZATION_COLORS_H
#define ELECTROSTATIC_VISUALIZATION_COLORS_H

#include "raylib.h"

/* Core simulation palette: positive charges stay red, negative charges are green. */
#define PALETTE_BACKGROUND ((Color){0, 0, 0, 255})
#define PALETTE_POSITIVE   ((Color){235, 64, 52, 255})
#define PALETTE_NEGATIVE   ((Color){46, 204, 113, 255})
#define PALETTE_FORCE      ((Color){241, 196, 15, 255})
#define PALETTE_PROBE      ((Color){56, 189, 248, 255})
#define PALETTE_TEXT       ((Color){245, 247, 250, 255})

/*
 * Maps a field magnitude in [0, peak_magnitude] to a blue-to-red gradient
 * (weakest vectors appear blue at `ambient_blue`, strongest appear red).
 */
Color field_magnitude_color(double magnitude, double peak_magnitude, int ambient_blue);

#endif
