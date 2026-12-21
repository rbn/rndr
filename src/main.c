#include <math.h>
#include <raylib.h>
#include <stddef.h>
#include <stdio.h>
// #include <stdio.h>

#define COLWIDTH 50.0
#define ROWHEIGHT 50.0
#define GRIDHEIGHT 1000.0
#define GRIDWIDTH 1000.0
#define originX (GRIDWIDTH / 2)
#define originY (GRIDHEIGHT / 2)

typedef struct {
  double x;
  double y;
} Vec2;

typedef struct {
  double x;
  double y;
  double z;
} Vec3;

typedef struct {
  double a, b;
  double c, d;
} Mat2;

typedef struct {
  double a, b, c;
  double d, e, f;
  double g, h, i;
} Mat3;

typedef struct {
  int a, b;
} Edge;

typedef struct {
  int a, b, c;
} Triangle;

typedef enum {
  FORWARD = 1,
  REVERSE = -1,
} WindingDir;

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

//  a b     a b
//       x
//  c d     c d
Mat2 mat2_multiply(Mat2 m, Mat2 n) {
  Mat2 r;
  r.a = m.a * n.a + m.b * n.c;
  r.b = m.a * n.b + m.b * n.d;
  r.c = m.c * n.a + m.d * n.c;
  r.d = m.c * n.b + m.d * n.d;
  return r;
}

//    m           n
// ------       ------
//  a b c       a b c
//
//  d e f   x   d e f
//
//  g h i       g h i
//
Mat3 mat3_multiply(Mat3 m, Mat3 n) {
  Mat3 r;
  r.a = m.a * n.a + m.b * n.d + m.c * n.g;
  r.b = m.a * n.b + m.b * n.e + m.c * n.h;
  r.c = m.a * n.c + m.b * n.f + m.c * n.i;
  r.d = m.d * n.a + m.e * n.d + m.f * n.g;
  r.e = m.d * n.b + m.e * n.e + m.f * n.h;
  r.f = m.d * n.c + m.e * n.f + m.f * n.i;
  r.g = m.g * n.a + m.h * n.d + m.i * n.g;
  r.h = m.g * n.b + m.h * n.e + m.i * n.h;
  r.i = m.g * n.c + m.h * n.f + m.i * n.i;
  return r;
}
Vec2 project_orthographic(Vec3 v) { return (Vec2){v.x, v.y}; }
Vec2 project_perspective(Vec3 v, double focal_length) {
  return (Vec2){focal_length * v.x / v.z, focal_length * v.y / v.z};
}

//  [ a  b ] [ x ]
//  [ c  d ] [ y ]
Vec2 transform(Mat2 m, Vec2 v) {
  Vec2 t;
  t.x = m.a * v.x + m.b * v.y;
  t.y = m.c * v.x + m.d * v.y;
  return t;
}

Vec3 transform_vec3(Mat3 m, Vec3 v) {
  Vec3 t;
  t.x = m.a * v.x + m.b * v.y + m.c * v.z;
  t.y = m.d * v.x + m.e * v.y + m.f * v.z;
  t.z = m.g * v.x + m.h * v.y + m.i * v.z;
  return t;
}
double get_determinant(Mat2 m) { return m.a * m.d - m.b * m.c; }

Mat2 rotation_matrix(double theta) {
  /*
   * 2D rotation (XY plane)
   *
   * | cos(t)  -sin(t) |
   * | sin(t)   cos(t) |
   *
   */
  return (Mat2){cos(theta), -sin(theta), sin(theta), cos(theta)};
}
/*
 * 3D rotation (around Y axis, right-handed)
 *
 * |  cos(t)   0   sin(t) |
 * |    0      1     0    |
 * | -sin(t)   0   cos(t) |
 *
 * t = angle in radians
 */
Mat3 rotation_matrix_y(double theta) {

  return (Mat3){
      cos(theta), 0, sin(theta), 0, 1, 0, -sin(theta), 0, cos(theta),
  };
}

/*
 * 3D rotation (around X axis, right-handed)
 *
 * |   1       0       0    |
 * |   0    cos(t)  -sin(t) |
 * |   0    sin(t)  cos(t)  |
 *
 * t = angle in radians
 */
Mat3 rotation_matrix_x(double theta) {
  return (Mat3){1, 0, 0, 0, cos(theta), -sin(theta), 0, sin(theta), cos(theta)};
}
// ---- DRAWING

double x_to_screen(double x) { return x * COLWIDTH; }
double y_to_screen(double y) { return -y * ROWHEIGHT; }
Vector2 v_to_screen(Vec2 v) {
  return (Vector2){originX + x_to_screen(v.x), originY + y_to_screen(v.y)};
}

void draw_origin() { DrawCircle(originX, originY, 4, RED); }

void draw_line(Vec2 start, Vec2 end, Color c) {
  Vector2 vstart = v_to_screen(start);
  Vector2 vend = v_to_screen(end);
  DrawLine(vstart.x, vstart.y, vend.x, vend.y, c);
  DrawCircle(vend.x, vend.y, 4, c);
}

void draw_vector(Vec2 origin, Vec2 displacement, Color c) {
  Vec2 end = vec2_add(origin, displacement);
  draw_line(origin, end, c);
}

void fill(const Vec2 points[], int pointCount, Color color, WindingDir dir) {
  if (pointCount < 3) // polygons must have at least 3 vertexes
    return;

  Vector2 tpoints[pointCount]; // translated points
  int j;
  for (int i = 0; i < pointCount; i++) {
    j = dir == FORWARD ? i : pointCount - 1 - i;
    tpoints[j] = (Vector2){originX + x_to_screen(points[i].x),
                           originY + y_to_screen(points[i].y)};
  }
  DrawTriangleFan(tpoints, pointCount, color);
}

void draw_canvas() {
  // assume even number of rows and cols - basic grid for now

  int numcols = GRIDWIDTH / COLWIDTH;
  for (int i = 0; i <= numcols; i++) {
    int x = i * COLWIDTH;  // 0, 50, 100, 150
    int y = i * ROWHEIGHT; // 0, 50, 100, 150
    Color col_color = x == originX ? WHITE : BLUE;
    Color row_color = y == originY ? WHITE : BLUE;
    DrawLine(x, 0, x, GRIDHEIGHT, col_color); // cols
    DrawLine(0, y, GRIDWIDTH, y, row_color);  // rows
  }

  draw_origin();
}

// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣤⣴⣾⣿⣿⣷⣦⣤⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⢀⣠⣴⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⣦⣄⡀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠰⢾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡷⠆⠀⠀⠀
// ⠀⠀⢸⣷⣦⣈⠙⠛⠿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠿⠛⠋⣁⣴⣾⡇⠀⠀
// ⠀⠀⢸⣿⣿⣿⣿⣷⣦⣄⣉⠛⠻⢿⣿⣿⡿⠟⠛⣉⣠⣴⣾⣿⣿⣿⣿⡇⠀⠀
// ⠀⠀⢸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣶⣤⡌⢡⣤⣶⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⠀⠀
// ⠀⠀⢸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⢸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⠀⠀
// ⠀⠀⢸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⢸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇
// ⠀⠀⢸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⢸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⠀⠀
// ⠀⠀⠘⠿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⢸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠿⠃⠀⠀
// ⠀⠀⠀⠀⠀⠉⠛⠿⣿⣿⣿⣿⣿⣿⡇⢸⣿⣿⣿⣿⣿⣿⠿⠛⠉⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⠛⠿⣿⡇⢸⣿⠿⠛⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠁⠈⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀

// instrumentation

void mat3_print(Mat3 m) {
  printf("%8.3f %8.3f %8.3f\n", m.a, m.b, m.c);
  printf("%8.3f %8.3f %8.3f\n", m.d, m.e, m.f);
  printf("%8.3f %8.3f %8.3f\n", m.g, m.h, m.i);
}

// ----- Core Routine
//
// pipeline: orig verticies -> rotate -> translate (away from vwr) ->
//           perspective projection -> draw
//
void do_work() {
  // 1. Retrieve transformed vertices.
  // 2. Calculate centroid and surface normal.
  // 3. Perform backface culling.
  // 4. Calculate illumination.
  // 5. Project vertices.
  // 6. Draw the triangle.
  float dt = GetFrameTime();
  static double theta_x = 0.0;
  static double theta_y = 0.0;
  static double focal_length = 5.0;
  static double distance = 5.0;
  double zoom_speed = 2.0;
  double angular_velocity_x = PI / 6;
  double angular_velocity_y = PI / 4;
  theta_x += angular_velocity_x * dt;
  theta_y += angular_velocity_y * dt;
  Mat3 rx = rotation_matrix_x(theta_x);
  Mat3 ry = rotation_matrix_y(theta_y);
  Mat3 rr = mat3_multiply(ry, rx);
  Vec3 camera_location = (Vec3){0, 0, 0};
  Vec3 light = (Vec3){1, 1, -1};
  Vec3 light_normal = vec3_normalize(light);
  bool show_diagnostics = false;
  // double det = get_determinant(r);

  if (IsKeyDown('Q') && focal_length < 20.0) {
    focal_length += zoom_speed * dt;
  }
  if (IsKeyDown('E') && focal_length > 0) {
    focal_length -= zoom_speed * dt;
  }
  if (IsKeyDown('W') && distance > 0) {
    distance -= zoom_speed * dt;
  }
  if (IsKeyDown('S') && distance < 20) {
    distance += zoom_speed * dt;
  }

  // cubes
  static const Vec3 cube[] = {
      {1, 1, 1},  {1, -1, 1},  {-1, -1, 1},  {-1, 1, 1},
      {1, 1, -1}, {1, -1, -1}, {-1, -1, -1}, {-1, 1, -1},
  };
  size_t vertex_count = sizeof(cube) / sizeof(cube[0]);
  Vec3 cube_transformed[vertex_count];

  // triangle verticies
  static const Triangle triangles[] = {
      {3, 1, 0}, {3, 2, 1}, {4, 5, 7}, {7, 5, 6}, {3, 7, 6}, {6, 2, 3},
      {0, 1, 5}, {0, 5, 4}, {0, 7, 3}, {0, 4, 7}, {6, 1, 2}, {6, 5, 1},

  };
  size_t triangle_count = sizeof(triangles) / sizeof(triangles[0]);

  // transform cube
  for (size_t i = 0; i < vertex_count; i++) {
    cube_transformed[i] = transform_vec3(rr, cube[i]);
    cube_transformed[i].z += distance;
  }

  // edges / triangles
  for (size_t i = 0; i < triangle_count; i++) {
    size_t j = triangles[i].a;
    size_t k = triangles[i].b;
    size_t l = triangles[i].c;

    Vec3 a = cube_transformed[j];
    Vec3 b = cube_transformed[k];
    Vec3 c = cube_transformed[l];

    Vec3 u = vec3_subtract(b, a);
    Vec3 v = vec3_subtract(c, a);
    Vec3 p = vec3_scale(vec3_add(vec3_add(a, b), c), 1.0 / 3.0); // centroid
    Vec3 n = vec3_normalize(vec3_cross(u, v));
    Vec3 q = vec3_add(p, vec3_scale(n, 0.5));

    Vec2 ap = project_perspective(cube_transformed[j], focal_length);
    Vec2 bp = project_perspective(cube_transformed[k], focal_length);
    Vec2 cp = project_perspective(cube_transformed[l], focal_length);
    Vec2 pp = project_perspective(p, focal_length);
    Vec2 qp = project_perspective(q, focal_length);

    // checking centroid direction
    Vec3 cube_center = (Vec3){0, 0, distance};
    Vec3 centroid_to_cube_ctr_disp = vec3_subtract(p, cube_center);
    double dot_prod = vec3_dot(n, centroid_to_cube_ctr_disp);
    Color normal_color;

    if (show_diagnostics) {
      if (dot_prod > 0)
        normal_color = GREEN;
      if (dot_prod == 0)
        normal_color = YELLOW;
      if (dot_prod < 0)
        normal_color = RED;

      // -- wireframe lines
      draw_line(ap, cp, GREEN);
      draw_line(bp, cp, GREEN);
      draw_line(ap, bp, GREEN);
      draw_line(pp, qp, normal_color);

      // draw triangle number
      const char *tri_label = TextFormat("%zu", i);
      Vector2 centroid_coords = v_to_screen(pp);
      DrawText(tri_label, centroid_coords.x, centroid_coords.y, 14, YELLOW);
    }

    // backculling (don't draw triangles camera can't see)
    Vec3 centroid_to_cam_disp = vec3_subtract(camera_location, p);
    double dot_prod_backcull = vec3_dot(centroid_to_cam_disp, n);
    double illumination = fmax(0.0, vec3_dot(n, light_normal));
    // printf("Triangle %zu: %f\n", i, illumination);

    if (dot_prod_backcull > 0) {
      // face_index = i / 2;
      // Color face_color = face_colors[face_index];
      Color base = (Color){255, 69, 0, 255};
      Color shaded = {base.r * illumination, base.g * illumination,
                      base.b * illumination, base.a};
      DrawTriangle(v_to_screen(ap), v_to_screen(cp), v_to_screen(bp), shaded);
    }
  }
}
void matrix_mult_tests() {
  // Mat3 m = {1, 2, 3, 4, 5, 6, 7, 8, 9};

  // Mat3 identity = {1, 0, 0, 0, 1, 0, 0, 0, 1};

  // Mat3 r1 = mat3_multiply(m, identity);
  // Mat3 r2 = mat3_multiply(identity, m);

  // mat3_print(r1);
  // mat3_print(r2);

  Mat3 m = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  Mat3 n = {9, 8, 7, 6, 5, 4, 3, 2, 1};
  Mat3 r = mat3_multiply(m, n);
  mat3_print(r);
}

void test_cross_product() {
  Vec3 a = {1, 0, 0};
  Vec3 b = {0, 1, 0};
  Vec3 n = vec3_cross(a, b);
  printf("exp 0 0 1 : %f %f %f\n", n.x, n.y, n.z);

  a = (Vec3){0, 1, 0};
  b = (Vec3){1, 0, 0};
  n = vec3_cross(a, b);
  printf("exp 0 0 -1 : %f %f %f\n", n.x, n.y, n.z);

  a = (Vec3){1, 0, 0};
  b = (Vec3){1, 0, 0};
  n = vec3_cross(a, b);
  printf("exp 0 0 0 : %f %f %f\n", n.x, n.y, n.z);
}

int main(void) {
  InitWindow(GRIDWIDTH, GRIDHEIGHT, "Linear Transformations");
  SetTargetFPS(60);

  while (!WindowShouldClose()) {

    BeginDrawing();

    ClearBackground(BLACK);

    draw_canvas();

    do_work();

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
