# rndr

A 3D software renderer written from scratch in C, developed as a practical exploration of mathematics, geometry, and computer graphics.

## Purpose

The goal is to understand the mathematics behind computer graphics by implementing it directly. Each new mathematical concept should unlock a working feature in the renderer.

The project is an exercise in mathematical reasoning, algorithm design, memory representation, and efficient computation.

## Learning approach

For each iteration:

1. **Learn** — study the relevant mathematical concept.
2. **Experiment** — work through examples on paper or in an isolated C program.
3. **Apply** — implement a feature in the renderer using that concept.
4. **Review** — examine correctness, design decisions, boundary conditions, and efficiency.

Prefer small, working increments. Derive the mathematics and attempt the implementation before consulting solutions.

## Technical direction

- Language: C
- Development environment: Linux / WSL
- Build system: Make
- Graphics library: raylib
- Implement custom vector and matrix types and mathematical operations.
- Use raylib for window management, input, and basic drawing or framebuffer presentation.
- Implement geometry, projection, rasterization, and lighting ourselves rather than using raylib's built-in 3D rendering facilities.

## Roadmap

This is a living roadmap. The order may evolve as new concepts and implementation challenges arise.

| Status | Mathematical concept                           | Renderer feature                                  |
| ------ | ---------------------------------------------- | ------------------------------------------------- |
| [ ]    | 2D vectors and linear transformations          | Draw and transform polygons                       |
| [ ]    | 3D vectors                                     | Represent a cube using vertices and edges         |
| [ ]    | Orthographic projection                        | Display a stationary wireframe cube               |
| [ ]    | Matrix multiplication                          | Compose multiple transformations                  |
| [ ]    | Trigonometry                                   | Rotate objects around different axes              |
| [ ]    | Perspective projection                         | Make distant objects appear smaller               |
| [ ]    | Dot products                                   | Determine surface orientation                     |
| [ ]    | Cross products                                 | Calculate surface normals                         |
| [ ]    | Barycentric coordinates                        | Rasterize filled triangles                        |
| [ ]    | Interpolation                                  | Implement depth buffering and shading             |
| [ ]    | Coordinate systems and inverse transformations | Build a movable camera and convert between spaces |
| [ ]    | Linear interpolation                           | Animate objects                                   |
| [ ]    | Perspective-correct interpolation              | Map textures onto surfaces                        |

## Milestone 1 — Wireframe cube

**Mathematics:** three-dimensional vectors and orthographic projection.

- [ ] Establish a minimal raylib window and Makefile.
- [ ] Define custom 2D and 3D vector types.
- [ ] Represent a cube with eight vertices and twelve edges.
- [ ] Project its vertices onto a two-dimensional plane.
- [ ] Convert mathematical coordinates into screen coordinates.
- [ ] Draw the projected edges.

The initial cube should be stationary. Choose a viewing orientation that makes its three-dimensional structure visible; an axis-aligned cube projected straight onto the XY plane will appear as a square. Rotation, perspective, and lighting will follow in later iterations.

## Long-term goal

Build a software renderer capable of displaying three-dimensional models with a movable camera, solid surfaces, depth testing, lighting, and textures. Understand and be able to explain the mathematics behind each stage of the rendering pipeline.

## Learning resources

- 3Blue1Brown — [Essence of Linear Algebra](https://www.3blue1brown.com/topics/linear-algebra)
- Robert Sedgewick — _Algorithms in C, Parts 1–4_
- Donald Knuth — _The Art of Computer Programming, Volume 1: Fundamental Algorithms_

## Build and run

Once the Makefile and initial program are in place:

```sh
make
make run
```
