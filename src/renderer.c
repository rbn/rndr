#include "renderer.h"

Vector2 viewport_origin(Viewport vp) {
  return (Vector2){vp.width / 2.0f, vp.height / 2.0f};
}

Vec2 project_orthographic(Vec3 v) { return (Vec2){v.x, v.y}; }
Vec2 project_perspective(Vec3 v, double focal_length) {
  return (Vec2){focal_length * v.x / v.z, focal_length * v.y / v.z};
}

// ---- DRAWING

double x_to_screen(double x, double scale) { return x * scale; }
double y_to_screen(double y, double scale) { return -y * scale; }

// raylib vec translation (Vector2)
Vector2 v_to_screen(Vec2 v, Viewport vp) {
  Vector2 origin = viewport_origin(vp);
  return (Vector2){origin.x + x_to_screen(v.x, vp.scale),
                   origin.y + y_to_screen(v.y, vp.scale)};
}

void draw_line(Vec2 start, Vec2 end, Color c, Viewport vp) {
  Vector2 vstart = v_to_screen(start, vp);
  Vector2 vend = v_to_screen(end, vp);
  DrawLine(vstart.x, vstart.y, vend.x, vend.y, c);
  DrawCircle(vend.x, vend.y, 4, c);
}

void draw_vector(Vec2 origin, Vec2 displacement, Color c, Viewport vp) {
  Vec2 end = vec2_add(origin, displacement);
  draw_line(origin, end, c, vp);
}

void fill(const Vec2 points[], int pointCount, Color color, WindingDir dir,
          Viewport vp) {
  Vector2 origin = viewport_origin(vp);
  if (pointCount < 3) // polygons must have at least 3 vertexes
    return;

  Vector2 tpoints[pointCount]; // translated points
  int j;
  for (int i = 0; i < pointCount; i++) {
    j = dir == FORWARD ? i : pointCount - 1 - i;
    tpoints[j] = (Vector2){origin.x + x_to_screen(points[i].x, vp.scale),
                           origin.y + y_to_screen(points[i].y, vp.scale)};
  }
  DrawTriangleFan(tpoints, pointCount, color);
}
