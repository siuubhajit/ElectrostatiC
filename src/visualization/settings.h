#ifndef ELECTROSTATIC_VISUALIZATION_SETTINGS_H
#define ELECTROSTATIC_VISUALIZATION_SETTINGS_H

#include "raylib.h"

/* Window configuration. */
#define SIM_WINDOW_TITLE "ElectrostatiC"
#define SIM_WINDOW_WIDTH 750
#define SIM_WINDOW_HEIGHT 750
#define SIM_WINDOW_RESIZABLE true
#define SIM_TARGET_FPS 60

/* Field and vector visualization defaults. */
#define SIM_FORCE_ARROW_SCALE 22e32
#define SIM_PROBE_ARROW_SCALE 2e14
#define SIM_FORCE_MIN_ARROW_LEN 10.0
#define SIM_PROBE_MIN_ARROW_LEN 15.0
#define SIM_FIELD_AMBIENT_BLUE 105
#define SIM_FIELD_GRID_STEP 20

/* Keyboard controls. */
#define BIND_CLEAR_CHARGES KEY_R
#define BIND_TOGGLE_LABELS KEY_SPACE
#define BIND_TOGGLE_FORCES KEY_F
#define BIND_TOGGLE_PROBE KEY_M
#define BIND_TOGGLE_FIELD KEY_E
#define BIND_BRIGHTNESS_INC KEY_EQUAL /* "+" is Shift + "=" */
#define BIND_BRIGHTNESS_INC_KP KEY_KP_ADD
#define BIND_BRIGHTNESS_DEC KEY_MINUS
#define BIND_BRIGHTNESS_DEC_KP KEY_KP_SUBTRACT
#define BIND_UNDO_CHARGE KEY_Z /* combined with Ctrl */
#define BIND_REDO_CHARGE KEY_Y /* combined with Ctrl */

/* Typography. */
#define SIM_LABEL_FONT_SIZE 13

#endif
