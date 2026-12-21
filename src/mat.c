#include "mat.h"

#include <math.h>
#include <stdio.h>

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

void mat3_print(Mat3 m) {
  printf("%8.3f %8.3f %8.3f\n", m.a, m.b, m.c);
  printf("%8.3f %8.3f %8.3f\n", m.d, m.e, m.f);
  printf("%8.3f %8.3f %8.3f\n", m.g, m.h, m.i);
}
