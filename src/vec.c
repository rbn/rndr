#include "vec.h"

#include <math.h>

/*
 * Geometric operations
 *
 * Point  + Vector = Point
 * Point  - Point  = Vector (displacement)
 * Vector + Vector = Vector
 * Vector - Vector = Vector
 */

Vec2 vec2_add(Vec2 a, Vec2 b) { return (Vec2){a.x + b.x, a.y + b.y}; }
Vec3 vec3_add(Vec3 a, Vec3 b) {
  return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}

Vec3 vec3_subtract(Vec3 a, Vec3 b) {
  return (Vec3){a.x - b.x, a.y - b.y, a.z - b.z};
}

Vec3 vec3_cross(Vec3 a, Vec3 b) {
  return (Vec3){a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
                a.x * b.y - a.y * b.x};
}

double vec3_dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

Vec3 vec3_scale(Vec3 v, double scalar) {
  return (Vec3){v.x * scalar, v.y * scalar, v.z * scalar};
}

double vec3_magnitude(Vec3 v) {
  return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vec3 vec3_normalize(Vec3 v) {
  double magnitude = vec3_magnitude(v);
  if (magnitude == 0)
    return v;

  return vec3_scale(v, 1.0 / magnitude);
}
