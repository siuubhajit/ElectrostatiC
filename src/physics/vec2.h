#ifndef ELECTROSTATIC_PHYSICS_VEC2_H
#define ELECTROSTATIC_PHYSICS_VEC2_H

#include <math.h>

typedef struct {
    double x;
    double y;
} Vec2;

static inline Vec2 vec2(double x, double y) { Vec2 v = {x, y}; return v; }
static inline Vec2 vec2_add(Vec2 a, Vec2 b) { return vec2(a.x + b.x, a.y + b.y); }
static inline Vec2 vec2_sub(Vec2 a, Vec2 b) { return vec2(a.x - b.x, a.y - b.y); }
static inline Vec2 vec2_scale(Vec2 a, double s) { return vec2(a.x * s, a.y * s); }
static inline double vec2_norm(Vec2 a) { return sqrt(a.x * a.x + a.y * a.y); }

#endif
