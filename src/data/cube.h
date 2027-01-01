//
// Created by plutonium on 31. 12. 2026.
//

#ifndef OPENGLRAYTRACER_CUBE_H
#define OPENGLRAYTRACER_CUBE_H

#include <array>
#include <glad/glad.h>
#include "util/vertex.h"

inline constexpr std::array<Vertex, 24> cubeVertices{{
    // x             y           z         r       g        b        u        v
    // front +z
    {-0.5f, -0.5f,  0.5f,  1.0f, 0.4f, 0.4f, 0.0f, 0.0f},
    { 0.5f, -0.5f,  0.5f,  1.0f, 0.4f, 0.4f, 1.0f, 0.0f},
    { 0.5f,  0.5f,  0.5f,  1.0f, 0.4f, 0.4f, 1.0f, 1.0f},
    {-0.5f,  0.5f,  0.5f,  1.0f, 0.4f, 0.4f, 0.0f, 1.0f},
    // back -z
    { 0.5f, -0.5f, -0.5f,  0.4f, 1.0f, 0.4f, 0.0f, 0.0f},
    {-0.5f, -0.5f, -0.5f,  0.4f, 1.0f, 0.4f, 1.0f, 0.0f},
    {-0.5f,  0.5f, -0.5f,  0.4f, 1.0f, 0.4f, 1.0f, 1.0f},
    { 0.5f,  0.5f, -0.5f,  0.4f, 1.0f, 0.4f, 0.0f, 1.0f},
    // right +x
    { 0.5f, -0.5f,  0.5f,  0.4f, 0.4f, 1.0f, 0.0f, 0.0f},
    { 0.5f, -0.5f, -0.5f,  0.4f, 0.4f, 1.0f, 1.0f, 0.0f},
    { 0.5f,  0.5f, -0.5f,  0.4f, 0.4f, 1.0f, 1.0f, 1.0f},
    { 0.5f,  0.5f,  0.5f,  0.4f, 0.4f, 1.0f, 0.0f, 1.0f},
    // left -x
    {-0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.4f, 0.0f, 0.0f},
    {-0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 0.4f, 1.0f, 0.0f},
    {-0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.4f, 1.0f, 1.0f},
    {-0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.4f, 0.0f, 1.0f},
    // top +y
    {-0.5f,  0.5f,  0.5f,  0.4f, 1.0f, 1.0f, 0.0f, 0.0f},
    { 0.5f,  0.5f,  0.5f,  0.4f, 1.0f, 1.0f, 1.0f, 0.0f},
    { 0.5f,  0.5f, -0.5f,  0.4f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-0.5f,  0.5f, -0.5f,  0.4f, 1.0f, 1.0f, 0.0f, 1.0f},
    // bottom -y
    {-0.5f, -0.5f, -0.5f,  1.0f, 0.4f, 1.0f, 0.0f, 0.0f},
    { 0.5f, -0.5f, -0.5f,  1.0f, 0.4f, 1.0f, 1.0f, 0.0f},
    { 0.5f, -0.5f,  0.5f,  1.0f, 0.4f, 1.0f, 1.0f, 1.0f},
    {-0.5f, -0.5f,  0.5f,  1.0f, 0.4f, 1.0f, 0.0f, 1.0f},
}};

inline constexpr std::array<GLuint, 36> cubeIndices{
    0,  1,  2,   2,  3,  0,
    4,  5,  6,   6,  7,  4,
    8,  9, 10,  10, 11,  8,
   12, 13, 14,  14, 15, 12,
   16, 17, 18,  18, 19, 16,
   20, 21, 22,  22, 23, 20,
};


#endif //OPENGLRAYTRACER_CUBE_H
