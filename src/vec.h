#ifndef VEC_H
#define VEC_H

typedef struct {
  double x;
  double y;
} Vec2;

typedef struct {
  double x;
  double y;
  double z;
} Vec3;

Vec2 vec2_add(Vec2 a, Vec2 b);
Vec3 vec3_add(Vec3 a, Vec3 b);
Vec3 vec3_subtract(Vec3 a, Vec3 b);
Vec3 vec3_cross(Vec3 a, Vec3 b);
double vec3_dot(Vec3 a, Vec3 b);
Vec3 vec3_scale(Vec3 v, double scalar);
double vec3_magnitude(Vec3 v);
Vec3 vec3_normalize(Vec3 v);

#endif // VEC_H
