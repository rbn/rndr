#include "mat.h"
#include "mesh.h"
#include "renderer.h"
#include "vec.h"
#include <math.h>
#include <raylib.h>
#include <stddef.h>
#include <stdio.h>
#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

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

Viewport vp = {.width = 1000, .height = 1000, .scale = 50.0};

void draw_origin() {
  Vector2 origin = viewport_origin(vp);
  DrawCircle(origin.x, origin.y, 4, RED);
}

void draw_canvas() {
  Vector2 origin = viewport_origin(vp);
  // assume even number of rows and cols - basic grid for now

  int numcols = vp.height / vp.scale;
  for (int i = 0; i <= numcols; i++) {
    int x = i * vp.scale; // 0, 50, 100, 150
    int y = i * vp.scale; // 0, 50, 100, 150
    Color col_color = x == origin.x ? WHITE : BLUE;
    Color row_color = y == origin.y ? WHITE : BLUE;
    DrawLine(x, 0, x, vp.height, col_color); // cols
    DrawLine(0, y, vp.width, y, row_color);  // rows
  }

  draw_origin();
}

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
  RndrMesh mesh;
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
  mesh.vertices = cube;
  mesh.vertex_count = sizeof(cube) / sizeof(cube[0]);
  Vec3 cube_transformed[mesh.vertex_count];

  // triangle verticies
  static const Triangle triangles[] = {
      {3, 1, 0}, {3, 2, 1}, {4, 5, 7}, {7, 5, 6}, {3, 7, 6}, {6, 2, 3},
      {0, 1, 5}, {0, 5, 4}, {0, 7, 3}, {0, 4, 7}, {6, 1, 2}, {6, 5, 1},

  };
  mesh.triangles = triangles;
  mesh.triangle_count = sizeof(triangles) / sizeof(triangles[0]);
#ifdef __EMSCRIPTEN__
  EM_ASM(
      { window.rndrStats($0, $1, $2, $3, $4); }, dt, distance, focal_length,
      mesh.vertex_count, mesh.triangle_count);
#endif

  // transform cube
  for (size_t i = 0; i < mesh.vertex_count; i++) {
    cube_transformed[i] = transform_vec3(rr, cube[i]);
    cube_transformed[i].z += distance;
  }

  // edges / triangles
  for (size_t i = 0; i < mesh.triangle_count; i++) {
    size_t j = mesh.triangles[i].a;
    size_t k = mesh.triangles[i].b;
    size_t l = mesh.triangles[i].c;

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
      draw_line(ap, cp, GREEN, vp);
      draw_line(bp, cp, GREEN, vp);
      draw_line(ap, bp, GREEN, vp);
      draw_line(pp, qp, normal_color, vp);

      // draw triangle number
      const char *tri_label = TextFormat("%zu", i);
      Vector2 centroid_coords = v_to_screen(pp, vp);
      DrawText(tri_label, centroid_coords.x, centroid_coords.y, 14, YELLOW);
    }

    // backculling (don't draw triangles camera can't see)
    Vec3 centroid_to_cam_disp = vec3_subtract(camera_location, p);
    double dot_prod_backcull = vec3_dot(centroid_to_cam_disp, n);
    double illumination_direct = fmax(0.0, vec3_dot(n, light_normal));
    double illumination_total = illumination_direct * 0.85 + 0.15;
    // printf("Triangle %zu: %f\n", i, illumination);

    if (dot_prod_backcull > 0) {
      // face_index = i / 2;
      // Color face_color = face_colors[face_index];
      Color base = (Color){255, 69, 0, 255};
      Color shaded = {base.r * illumination_total, base.g * illumination_total,
                      base.b * illumination_total, base.a};
      DrawTriangle(v_to_screen(ap, vp), v_to_screen(cp, vp),
                   v_to_screen(bp, vp), shaded);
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
void render_frame(void) {

  BeginDrawing();

  ClearBackground(BLACK);

  draw_canvas();

  do_work();

  EndDrawing();
}

int main(void) {
  InitWindow(vp.width, vp.height, "Linear Transformations");

#ifdef __EMSCRIPTEN__
  emscripten_set_main_loop(render_frame, 0, 1);
#else
  SetTargetFPS(60);
  while (!WindowShouldClose()) {
    render_frame();
  }

  CloseWindow();
#endif

  return 0;
}
