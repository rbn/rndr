#ifndef MESH_H
#define MESH_H

#include "vec.h"
#include <stddef.h>
typedef struct {
  int a, b;
} Edge;

typedef struct {
  int a, b, c;
} Triangle;

typedef struct {
  const Vec3 *vertices;
  size_t vertex_count;
  const Triangle *triangles;
  size_t triangle_count;
} RndrMesh;

#endif // MESH_H
