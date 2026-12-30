#include "graphics/rendering/renderer/Renderer.h"
#include <cstddef>


Renderer::Renderer():
    screenVBO(drawType),
    vbo(drawType),
    ebo(drawType)
{

    static_assert(std::is_standard_layout_v<Vertex>); // a static compile-time chek that Vertex has simple predictable memory layout so offset can be used safely
    static_assert(std::is_trivially_copyable_v<Vertex>); //no idea

    screenVBO.setBufferData(std::as_bytes(std::span(screenVertices)));
    screenVAO.attachVertexBuffer(0, screenVBO.getID(), sizeof(ScreenVertex));
    screenVAO.addAttrib(0, 0, 2, GL_FLOAT, offsetof(ScreenVertex, x));
    screenVAO.addAttrib(1, 0, 2, GL_FLOAT, offsetof(ScreenVertex, u));




    vao.attachVertexBuffer(0, vbo.getID(), sizeof(Vertex));
    vao.attachElementBuffer(ebo.getID());
    vao.addAttrib(0, 0, 3, GL_FLOAT, offsetof(Vertex, x));
    vao.addAttrib(1,0,3, GL_FLOAT, offsetof(Vertex, r));
    vao.addAttrib(2,0,2, GL_FLOAT, offsetof(Vertex, u));


    fbo.generateTexture();
};


Renderer::~Renderer() = default;

void Renderer::DrawModel(const VAO& vao, GLsizei indexCount) {

}


