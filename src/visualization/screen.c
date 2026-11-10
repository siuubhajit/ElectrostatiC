#include "visualization/screen.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "visualization/colors.h"
#include "visualization/numbers.h"
#include "visualization/settings.h"

#ifndef ELECTROSTATIC_ASSET_DIR
#define ELECTROSTATIC_ASSET_DIR "assets"
#endif

#define MATH_PI 3.14159265358979323846

/* Charge disc rendering. */
#define CHARGE_RADIUS 20
#define PROBE_OFFSET_RADIUS 10

/* Arrow rendering geometry. */
#define ARROW_SHAFT_WIDTH 2.0
#define ARROW_HEAD_LEN 8.0
#define GRID_ARROW_LEN 10.0
#define GRID_ARROW_WIDTH 2.0
#define GRID_ARROW_HEAD_LEN 4.0

/* Field grid ambient-blue brightness range. */
#define FIELD_BRIGHTNESS_STEP 25
#define FIELD_BRIGHTNESS_MAX 205
#define FIELD_BRIGHTNESS_MIN 50

/* ------------------------------------------------------------------ */
/* Assets                                                              */
/* ------------------------------------------------------------------ */

static bool locate_asset(const char *name, char *out, size_t cap)
{
    const char *app_dir = GetApplicationDirectory();
    char candidate[1024];
    const char *prefixes[] = {
        "assets",
        app_dir,
        app_dir,
        ELECTROSTATIC_ASSET_DIR,
    };
    const char *formats[] = {
        "%s/%s",
        "%sassets/%s",
        "%s../assets/%s",
        "%s/%s",
    };

    for (size_t i = 0; i < sizeof formats / sizeof formats[0]; i++) {
        snprintf(candidate, sizeof candidate, formats[i], prefixes[i], name);
        if (FileExists(candidate)) {
            snprintf(out, cap, "%s", candidate);
            return true;
        }
    }
    return false;
}

static void init_audio(SimCanvas *canvas)
{
    canvas->sound_ready = false;
    InitAudioDevice();
    if (!IsAudioDeviceReady()) {
        return;
    }

    char path[1024];
    if (!locate_asset("add_charge.wav", path, sizeof path)) {
        TraceLog(LOG_WARNING, "ELECTROSTATIC: add_charge.wav not found, sound disabled");
        return;
    }

    canvas->charge_sound = LoadSound(path);
    /* Check buffer directly for compatibility across raylib 5.x releases. */
    if (canvas->charge_sound.stream.buffer == NULL) {
        return;
    }
    for (int i = 0; i < SIM_SOUND_POOL_SIZE; i++) {
        canvas->sound_aliases[i] = LoadSoundAlias(canvas->charge_sound);
    }
    canvas->sound_cursor = 0;
    canvas->sound_ready = true;
}

static void init_font(SimCanvas *canvas)
{
    static const char *system_fonts[] = {
        "C:/Windows/Fonts/arial.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/Library/Fonts/Arial.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/TTF/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
    };
    char path[1024];
    const char *chosen = NULL;

    if (locate_asset("LiberationSans-Regular.ttf", path, sizeof path)) {
        chosen = path;
    } else {
        for (size_t i = 0; i < sizeof system_fonts / sizeof system_fonts[0]; i++) {
            if (FileExists(system_fonts[i])) {
                chosen = system_fonts[i];
                break;
            }
        }
    }

    canvas->font_loaded = false;
    canvas->font = GetFontDefault();
    if (chosen) {
        Font font = LoadFontEx(chosen, SIM_LABEL_FONT_SIZE, NULL, 0);
        if (font.texture.id != 0 && font.glyphCount > 0) {
            SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
            canvas->font = font;
            canvas->font_loaded = true;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Arrows and labels                                                   */
/* ------------------------------------------------------------------ */

static void draw_segment(Vec2 a, Vec2 b, double width, Color color)
{
    DrawLineEx((Vector2){(float)a.x, (float)a.y}, (Vector2){(float)b.x, (float)b.y},
               (float)width, color);
}

static void draw_arrowhead(Vec2 dir, Vec2 tip, Color color, double head_len, double width)
{
    double angle = atan2(dir.y, dir.x);
    double wing_offset = MATH_PI * 5.0 / 4.0;

    Vec2 left = vec2(tip.x + head_len * cos(angle + wing_offset),
                     tip.y + head_len * sin(angle + wing_offset));
    Vec2 right = vec2(tip.x + head_len * cos(angle - wing_offset),
                      tip.y + head_len * sin(angle - wing_offset));

    draw_segment(tip, left, width, color);
    draw_segment(tip, right, width, color);
}

static bool draw_scaled_arrow(ArrowStyle *style, Vec2 origin, Vec2 v,
                              double start_offset, Color color)
{
    double mag = vec2_norm(v);
    if (mag == 0.0 || !isfinite(mag)) {
        return false;
    }

    Vec2 unit = vec2_scale(v, 1.0 / mag);
    double length = mag * style->scale;
    if (style->min_length > 0.0 && length < style->min_length) {
        length = style->min_length;
    }

    Vec2 start = vec2_add(origin, vec2_scale(unit, start_offset));
    Vec2 tip = vec2_add(start, vec2_scale(unit, length));

    draw_segment(start, tip, ARROW_SHAFT_WIDTH, color);
    draw_arrowhead(v, tip, color, ARROW_HEAD_LEN, ARROW_SHAFT_WIDTH);
    style->last_tip = tip;
    return true;
}

static void draw_grid_arrow(Vec2 origin, Vec2 field, double mag, Color color)
{
    if (mag == 0.0 || !isfinite(mag)) {
        return;
    }
    Vec2 tip = vec2_add(origin, vec2_scale(field, GRID_ARROW_LEN / mag));
    draw_segment(origin, tip, GRID_ARROW_WIDTH, color);
    draw_arrowhead(field, tip, color, GRID_ARROW_HEAD_LEN, GRID_ARROW_WIDTH);
}

static void draw_vec2_label(const SimCanvas *canvas, Vec2 pos, Vec2 value)
{
    char line_x[64], line_y[64];
    format_vec2_lines(value, line_x, line_y, sizeof line_x);

    float font_size = (float)SIM_LABEL_FONT_SIZE;
    DrawTextEx(canvas->font, line_x, (Vector2){(float)pos.x, (float)pos.y},
               font_size, 0.0f, PALETTE_TEXT);
    DrawTextEx(canvas->font, line_y, (Vector2){(float)pos.x, (float)pos.y + 15.0f},
               font_size, 0.0f, PALETTE_TEXT);
}

static void draw_annotated_arrow(SimCanvas *canvas, ArrowStyle *style, Vec2 origin,
                                 Vec2 value, double start_offset, Color color,
                                 bool show_label)
{
    if (draw_scaled_arrow(style, origin, value, start_offset, color) && show_label) {
        draw_vec2_label(canvas, style->last_tip, value);
    }
}

/* ------------------------------------------------------------------ */
/* Electric field grid                                                 */
/* ------------------------------------------------------------------ */

static bool point_near_any_charge(const ChargeSystem *charges, Vec2 pos)
{
    for (size_t i = 0; i < charges->count; i++) {
        if (vec2_norm(vec2_sub(pos, charges->items[i].position)) <= CHARGE_RADIUS * 2.0) {
            return true;
        }
    }
    return false;
}

static bool grid_push_sample(FieldGrid *grid, FieldSample sample)
{
    if (grid->count == grid->capacity) {
        size_t next_cap = grid->capacity ? grid->capacity * 2 : 2048;
        FieldSample *buf = realloc(grid->samples, next_cap * sizeof *buf);
        if (!buf) {
            return false;
        }
        grid->samples = buf;
        grid->capacity = next_cap;
    }
    grid->samples[grid->count++] = sample;
    return true;
}

static void grid_rebuild(FieldGrid *grid, const ChargeSystem *charges, int width, int height)
{
    grid->count = 0;
    grid->max_magnitude = 0.0;

    for (int x = 0; x < width; x += grid->grid_step) {
        for (int y = 0; y < height; y += grid->grid_step) {
            Vec2 pos = vec2((double)x, (double)y);
            if (point_near_any_charge(charges, pos)) {
                continue;
            }
            Vec2 field = charge_system_electric_field(charges, pos);
            FieldSample sample = {pos, field, vec2_norm(field)};
            if (!grid_push_sample(grid, sample)) {
                return;
            }
            if (sample.magnitude > grid->max_magnitude) {
                grid->max_magnitude = sample.magnitude;
            }
        }
    }
    grid->dirty = false;
}

static void grid_render(const FieldGrid *grid)
{
    for (size_t i = 0; i < grid->count; i++) {
        const FieldSample *s = &grid->samples[i];
        Color color = field_magnitude_color(s->magnitude, grid->max_magnitude,
                                            grid->ambient_blue);
        draw_grid_arrow(s->position, s->field, s->magnitude, color);
    }
}

/* ------------------------------------------------------------------ */
/* Canvas lifecycle and drawing                                        */
/* ------------------------------------------------------------------ */

bool sim_canvas_init(SimCanvas *canvas, const char *title, int width, int height,
                     bool resizable, Color background)
{
    memset(canvas, 0, sizeof *canvas);

    SetTraceLogLevel(LOG_WARNING);
    unsigned int flags = FLAG_MSAA_4X_HINT;
    if (resizable) {
        flags |= FLAG_WINDOW_RESIZABLE;
    }
    SetConfigFlags(flags);
    InitWindow(width, height, title);
    if (!IsWindowReady()) {
        return false;
    }
    SetTargetFPS(SIM_TARGET_FPS);
    SetExitKey(KEY_NULL); /* Keep ESC from closing the simulation unexpectedly. */

    canvas->background = background;
    canvas->width = GetScreenWidth();
    canvas->height = GetScreenHeight();

    charge_system_init(&canvas->charges);
    charge_system_init(&canvas->redo_stack);

    canvas->force_arrow = (ArrowStyle){
        SIM_FORCE_ARROW_SCALE,
        SIM_FORCE_MIN_ARROW_LEN,
        vec2(0.0, 0.0),
    };
    canvas->probe_arrow = (ArrowStyle){
        SIM_PROBE_ARROW_SCALE,
        SIM_PROBE_MIN_ARROW_LEN,
        vec2(0.0, 0.0),
    };
    canvas->field_grid.ambient_blue = SIM_FIELD_AMBIENT_BLUE;
    canvas->field_grid.grid_step = SIM_FIELD_GRID_STEP;
    canvas->field_grid.dirty = true;

    canvas->show_component_labels = false;
    canvas->show_force_vectors = false;
    canvas->show_probe_field = false;
    canvas->show_field_grid = true;

    init_audio(canvas);
    init_font(canvas);
    return true;
}

void sim_canvas_free(SimCanvas *canvas)
{
    if (canvas->sound_ready) {
        for (int i = 0; i < SIM_SOUND_POOL_SIZE; i++) {
            UnloadSoundAlias(canvas->sound_aliases[i]);
        }
        UnloadSound(canvas->charge_sound);
        canvas->sound_ready = false;
    }
    if (IsAudioDeviceReady()) {
        CloseAudioDevice();
    }
    if (canvas->font_loaded) {
        UnloadFont(canvas->font);
        canvas->font_loaded = false;
    }
    charge_system_free(&canvas->charges);
    charge_system_free(&canvas->redo_stack);
    free(canvas->field_grid.samples);
    canvas->field_grid.samples = NULL;
    canvas->field_grid.count = 0;
    canvas->field_grid.capacity = 0;
}

void sim_canvas_clear(SimCanvas *canvas)
{
    charge_system_clear(&canvas->charges);
    canvas->field_grid.dirty = true;
}

void sim_canvas_add_charge(SimCanvas *canvas, PointCharge charge, bool reset_redo)
{
    if (canvas->sound_ready) {
        PlaySound(canvas->sound_aliases[canvas->sound_cursor]);
        canvas->sound_cursor = (canvas->sound_cursor + 1) % SIM_SOUND_POOL_SIZE;
    }
    charge_system_add(&canvas->charges, charge);
    canvas->field_grid.dirty = true;
    if (reset_redo) {
        charge_system_clear(&canvas->redo_stack);
    }
}

void sim_canvas_redo(SimCanvas *canvas)
{
    PointCharge charge;
    if (!charge_system_pop(&canvas->redo_stack, &charge)) {
        return;
    }
    sim_canvas_add_charge(canvas, charge, false);
}

void sim_canvas_undo(SimCanvas *canvas)
{
    PointCharge charge;
    if (!charge_system_pop(&canvas->charges, &charge)) {
        return;
    }
    charge_system_add(&canvas->redo_stack, charge);
    canvas->field_grid.dirty = true;
}

void sim_canvas_increase_brightness(SimCanvas *canvas)
{
    if (canvas->field_grid.ambient_blue < FIELD_BRIGHTNESS_MAX) {
        canvas->field_grid.ambient_blue += FIELD_BRIGHTNESS_STEP;
    }
}

void sim_canvas_decrease_brightness(SimCanvas *canvas)
{
    if (canvas->field_grid.ambient_blue > FIELD_BRIGHTNESS_MIN) {
        canvas->field_grid.ambient_blue -= FIELD_BRIGHTNESS_STEP;
    }
}

bool sim_canvas_poll_resize(SimCanvas *canvas)
{
    int w = GetScreenWidth();
    int h = GetScreenHeight();
    if (w != canvas->width || h != canvas->height) {
        canvas->width = w;
        canvas->height = h;
        canvas->field_grid.dirty = true;
        return true;
    }
    return false;
}

static void draw_charge_glyph(const PointCharge *charge)
{
    float cx = (float)charge->position.x;
    float cy = (float)charge->position.y;

    if (charge->kind == CHARGE_POSITIVE) {
        DrawRectangleRec((Rectangle){cx - 6.5f, cy - 2.0f, 13.0f, 4.0f}, PALETTE_BACKGROUND);
        DrawRectangleRec((Rectangle){cx - 2.0f, cy - 6.5f, 4.0f, 13.0f}, PALETTE_BACKGROUND);
    } else {
        DrawRectangleRec((Rectangle){cx - 6.0f, cy - 1.75f, 12.0f, 3.5f}, PALETTE_BACKGROUND);
    }
}

static void draw_charge_item(SimCanvas *canvas, size_t index)
{
    const PointCharge *charge = &canvas->charges.items[index];
    Color fill = charge->kind == CHARGE_POSITIVE ? PALETTE_POSITIVE : PALETTE_NEGATIVE;

    DrawCircleV((Vector2){(float)charge->position.x, (float)charge->position.y},
                (float)CHARGE_RADIUS, fill);
    draw_charge_glyph(charge);

    if (canvas->charges.count > 1 && canvas->show_force_vectors) {
        Vec2 force = charge_system_electric_force(&canvas->charges, index);
        draw_annotated_arrow(canvas, &canvas->force_arrow, charge->position, force,
                             CHARGE_RADIUS, PALETTE_FORCE, canvas->show_component_labels);
    }
}

void sim_canvas_draw(SimCanvas *canvas, int cursor_x, int cursor_y)
{
    ClearBackground(canvas->background);

    if (canvas->show_field_grid && canvas->charges.count > 0) {
        if (canvas->field_grid.dirty) {
            grid_rebuild(&canvas->field_grid, &canvas->charges,
                         GetScreenWidth(), GetScreenHeight());
        }
        grid_render(&canvas->field_grid);
    }

    for (size_t i = 0; i < canvas->charges.count; i++) {
        draw_charge_item(canvas, i);
    }

    if (canvas->show_probe_field) {
        Vec2 pos = vec2((double)cursor_x, (double)cursor_y);
        Vec2 field = charge_system_electric_field(&canvas->charges, pos);
        draw_annotated_arrow(canvas, &canvas->probe_arrow, pos, field,
                             PROBE_OFFSET_RADIUS, PALETTE_PROBE,
                             canvas->show_component_labels);
    }
}
