//
// Created by plutonium on 31. 12. 2026.
//

#ifndef OPENGLRAYTRACER_MESH_H
#define OPENGLRAYTRACER_MESH_H
#include "graphics/objects/buffer/bufferObject.h"
#include "graphics/objects/vertexArray/VAO.h"
#include "util/non_copyable.h"
#include "util/vertex.h"


class Mesh : public non_copyable
{
public:
    bufferObject vbo;
    bufferObject ebo;
    VAO vao;
    GLsizei indexCount;


    static Mesh makeScreenQuad() {
        static constexpr ScreenVertex verts[4] = {
            {-1.0f,  1.0f,  0.0f, 1.0f},
            {-1.0f, -1.0f,  0.0f, 0.0f},
            { 1.0f, -1.0f,  1.0f, 0.0f},
            { 1.0f,  1.0f,  1.0f, 1.0f},
        };
        static constexpr GLuint indices[6] = { 0,1,2, 0,2,3 };
        return Mesh{std::span<const ScreenVertex>(verts),std::span<const GLuint>(indices)};
    }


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

    Mesh(std::span<const ScreenVertex> screen_vertices, std::span<const GLuint> screen_indices)
    : vbo(std::as_bytes(screen_vertices)),
      ebo(std::as_bytes(screen_indices)),
      indexCount(static_cast<GLsizei>(screen_indices.size()))
    {
        vao.attachVertexBuffer(0, vbo.getID(), sizeof(ScreenVertex));
        vao.attachElementBuffer(ebo.getID());
        vao.addAttrib(0, 0, 2, GL_FLOAT, offsetof(ScreenVertex, x));
        vao.addAttrib(1, 0, 2, GL_FLOAT, offsetof(ScreenVertex, u));
    }
};



#endif //OPENGLRAYTRACER_MESH_H
