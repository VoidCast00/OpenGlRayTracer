//
// Created by plutonium on 31. 12. 2026.
//

#ifndef OPENGLRAYTRACER_MESH_H
#define OPENGLRAYTRACER_MESH_H
#include "graphics/objects/buffer/bufferObject.h"
#include "graphics/objects/vertexArray/VAO.h"
#include "util/non_copyable.h"


struct Vertex;

class Mesh : public non_copyable
{
public:
    bufferObject vbo;
    bufferObject ebo;
    VAO vao;
    GLsizei indexCount;

    Mesh(std::span<const Vertex> vertices, std::span<const GLuint> indices)
        : vbo(std::as_bytes(vertices)),
          ebo(std::as_bytes(indices)),
          indexCount(static_cast<GLsizei>(indices.size()))
    {
        vao.attachVertexBuffer(0, vbo.getID(), sizeof(Vertex));
        vao.attachElementBuffer(ebo.getID());
        vao.addAttrib(0, 0, 3, GL_FLOAT, offsetof(Vertex, x));
        vao.addAttrib(1, 0, 3, GL_FLOAT, offsetof(Vertex, r));
        vao.addAttrib(2, 0, 2, GL_FLOAT, offsetof(Vertex, u));
    }
};



#endif //OPENGLRAYTRACER_MESH_H
