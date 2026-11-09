#include "visualization/screen.h"
#include <string.h>

bool sim_canvas_init(SimCanvas *canvas, const char *title, int width, int height,
                     bool resizable, Color background)
{
    (void)title;
    (void)resizable;
    memset(canvas, 0, sizeof *canvas);
    canvas->background = background;
    canvas->width = width;
    canvas->height = height;
    charge_system_init(&canvas->charges);
    return true;
}

void sim_canvas_free(SimCanvas *canvas)
{
    charge_system_free(&canvas->charges);
}

void sim_canvas_draw(SimCanvas *canvas, int cursor_x, int cursor_y)
{
    (void)canvas;
    (void)cursor_x;
    (void)cursor_y;
}
