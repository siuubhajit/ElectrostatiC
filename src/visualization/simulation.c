#include "visualization/simulation.h"

#include "raylib.h"
#include "physics/charges.h"
#include "visualization/colors.h"
#include "visualization/screen.h"
#include "visualization/settings.h"

static void process_mouse_input(SimCanvas *canvas)
{
    Vector2 mouse = GetMousePosition();
    Vec2 pos = vec2((double)(int)mouse.x, (double)(int)mouse.y);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        sim_canvas_add_charge(canvas, charge_positive(pos), true);
    } else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        sim_canvas_add_charge(canvas, charge_negative(pos), true);
    }
}

static void process_keyboard_input(SimCanvas *canvas)
{
    bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);

    if (ctrl && IsKeyPressed(BIND_UNDO_CHARGE)) {
        sim_canvas_undo(canvas);
    }
    if (ctrl && IsKeyPressed(BIND_REDO_CHARGE)) {
        sim_canvas_redo(canvas);
    }

    if (IsKeyPressed(BIND_BRIGHTNESS_INC) || IsKeyPressed(BIND_BRIGHTNESS_INC_KP)) {
        sim_canvas_increase_brightness(canvas);
    }
    if (IsKeyPressed(BIND_BRIGHTNESS_DEC) || IsKeyPressed(BIND_BRIGHTNESS_DEC_KP)) {
        sim_canvas_decrease_brightness(canvas);
    }
    if (IsKeyPressed(BIND_CLEAR_CHARGES)) {
        sim_canvas_clear(canvas);
    }

    if (IsKeyPressed(BIND_TOGGLE_LABELS)) {
        canvas->show_component_labels = !canvas->show_component_labels;
    }
    if (IsKeyPressed(BIND_TOGGLE_FORCES)) {
        canvas->show_force_vectors = !canvas->show_force_vectors;
    }
    if (IsKeyPressed(BIND_TOGGLE_PROBE)) {
        canvas->show_probe_field = !canvas->show_probe_field;
    }
    if (IsKeyPressed(BIND_TOGGLE_FIELD)) {
        canvas->show_field_grid = !canvas->show_field_grid;
    }
}

void simulation_main(void)
{
    SimCanvas canvas;
    if (!sim_canvas_init(&canvas, SIM_WINDOW_TITLE, SIM_WINDOW_WIDTH, SIM_WINDOW_HEIGHT,
                         SIM_WINDOW_RESIZABLE, PALETTE_BACKGROUND)) {
        return;
    }

    while (!WindowShouldClose()) {
        sim_canvas_poll_resize(&canvas);
        process_mouse_input(&canvas);
        process_keyboard_input(&canvas);

        Vector2 mouse = GetMousePosition();
        BeginDrawing();
        sim_canvas_draw(&canvas, (int)mouse.x, (int)mouse.y);
        EndDrawing();
    }

    sim_canvas_free(&canvas);
    CloseWindow();
}
