#ifndef ELECTROSTATIC_VISUALIZATION_SCREEN_H
#define ELECTROSTATIC_VISUALIZATION_SCREEN_H

#include <stdbool.h>
#include <stddef.h>
#include "raylib.h"
#include "physics/charge_distribution.h"
#include "physics/vec2.h"

typedef struct {
    Color background;
    int width;
    int height;

    ChargeSystem charges;
} SimCanvas;

bool sim_canvas_init(SimCanvas *canvas, const char *title, int width, int height,
                     bool resizable, Color background);
void sim_canvas_free(SimCanvas *canvas);
void sim_canvas_draw(SimCanvas *canvas, int cursor_x, int cursor_y);

#endif
