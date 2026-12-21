#ifndef RENDERER_H
#define RENDERER_H

#include "vec.h"
#include <raylib.h>

typedef struct {
  int width;
  int height;
  double scale;
} Viewport;

typedef enum {
  FORWARD = 1,
  REVERSE = -1,
} WindingDir;

Vector2 viewport_origin(Viewport vp);
Vec2 project_orthographic(Vec3 v);
Vec2 project_perspective(Vec3 v, double focal_length);
double x_to_screen(double x, double scale);
double y_to_screen(double y, double scale);
Vector2 v_to_screen(Vec2 v, Viewport vp);
void draw_line(Vec2 start, Vec2 end, Color c, Viewport vp);
void draw_vector(Vec2 origin, Vec2 displacement, Color c, Viewport vp);
void fill(const Vec2 points[], int pointCount, Color color, WindingDir dir,
          Viewport vp);

#endif // RENDERER_H
