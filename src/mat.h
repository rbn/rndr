#ifndef MAT_H
#define MAT_H

#include "vec.h"

typedef struct {
  double a, b;
  double c, d;
} Mat2;

typedef struct {
  double a, b, c;
  double d, e, f;
  double g, h, i;
} Mat3;

Mat2 mat2_multiply(Mat2 m, Mat2 n);
Mat3 mat3_multiply(Mat3 m, Mat3 n);
Vec2 transform(Mat2 m, Vec2 v);
Vec3 transform_vec3(Mat3 m, Vec3 v);
double get_determinant(Mat2 m);
Mat2 rotation_matrix(double theta);
Mat3 rotation_matrix_y(double theta);
Mat3 rotation_matrix_x(double theta);
void mat3_print(Mat3 m);

#endif // MAT_H
