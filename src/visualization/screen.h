#ifndef ELECTROSTATIC_VISUALIZATION_SCREEN_H
#define ELECTROSTATIC_VISUALIZATION_SCREEN_H

#include <stdbool.h>
#include <stddef.h>
#include "raylib.h"
#include "physics/charge_distribution.h"
#include "physics/vec2.h"

#define SIM_SOUND_POOL_SIZE 8

/* Parameters governing how a physical vector is drawn as a screen arrow. */
typedef struct {
    double scale;
    double min_length; /* 0 = unclipped */
    Vec2 last_tip;
} ArrowStyle;

/* Cached electric field evaluation at one grid point. */
typedef struct {
    Vec2 position;
    Vec2 field;
    double magnitude;
} FieldSample;

/* Cached uniform grid of electric field samples, rebuilt on resize or charge edits. */
typedef struct {
    int ambient_blue;
    int grid_step;
    FieldSample *samples;
    size_t count;
    size_t capacity;
    double max_magnitude;
    bool dirty;
} FieldGrid;

typedef struct {
    Color background;
    int width;
    int height;

    ChargeSystem charges;
    ChargeSystem redo_stack;
    ArrowStyle force_arrow;
    ArrowStyle probe_arrow;
    FieldGrid field_grid;

    bool show_component_labels;
    bool show_force_vectors;
    bool show_probe_field;
    bool show_field_grid;

    Sound charge_sound;
    Sound sound_aliases[SIM_SOUND_POOL_SIZE];
    int sound_cursor;
    bool sound_ready;

    Font font;
    bool font_loaded;
} SimCanvas;

/* Initializes window, audio, and font resources. Returns false if window creation fails. */
bool sim_canvas_init(SimCanvas *canvas, const char *title, int width, int height,
                     bool resizable, Color background);

/* Frees all buffers and audio/font handles owned by `canvas` (does not close window). */
void sim_canvas_free(SimCanvas *canvas);

/* Removes all active charges (leaving redo history untouched unless cleared elsewhere). */
void sim_canvas_clear(SimCanvas *canvas);

void sim_canvas_add_charge(SimCanvas *canvas, PointCharge charge, bool reset_redo);
void sim_canvas_undo(SimCanvas *canvas);
void sim_canvas_redo(SimCanvas *canvas);

void sim_canvas_increase_brightness(SimCanvas *canvas);
void sim_canvas_decrease_brightness(SimCanvas *canvas);

/* Returns true once whenever the window dimensions have changed. */
bool sim_canvas_poll_resize(SimCanvas *canvas);

/* Renders a full frame. Must be called inside BeginDrawing() / EndDrawing(). */
void sim_canvas_draw(SimCanvas *canvas, int cursor_x, int cursor_y);

#endif
