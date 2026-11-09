#include "visualization/colors.h"

static unsigned char clamp_u8(double value)
{
    if (value <= 0.0) {
        return 0;
    }
    if (value >= 255.0) {
        return 255;
    }
    return (unsigned char)value;
}

Color field_magnitude_color(double magnitude, double peak_magnitude, int ambient_blue)
{
    if (peak_magnitude <= 0.0) {
        return PALETTE_BACKGROUND;
    }
    double ratio = magnitude / peak_magnitude;
    if (ratio < 0.0) {
        ratio = 0.0;
    } else if (ratio > 1.0) {
        ratio = 1.0;
    }
    return (Color){
        clamp_u8(255.0 * ratio),
        0,
        clamp_u8((double)ambient_blue * (1.0 - ratio)),
        255,
    };
}
