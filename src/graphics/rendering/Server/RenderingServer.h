//
// Created by plutonium on 30. 12. 2026.
//

#ifndef OPENGLRAYTRACER_RENDERINGSERVER_H
#define OPENGLRAYTRACER_RENDERINGSERVER_H
#include "util/non_copyable.h"
#include <iostream>
#include  <vector>
#include "graphics/rendering/renderer/Renderer.h"
#include <unordered_map>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "graphics/rendering/shader/shader.h"
using RID =  uint32_t;

struct Instance
{
    RID mesh{};
    glm::mat4 model {1.0f};
};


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

class RenderingServer : public non_copyable
{
public:
    RenderingServer(Shader *_shader, Renderer* _renderer, unsigned int w, unsigned int h)

    {
        //contract_assert(false);   // @todo use contract asert
        if (singleton == nullptr)
        {
            singleton = this;
        }
        shader = _shader;
        renderer = _renderer;



}


    //@todo setter for everything;
    static void setShader(Shader* _shader) noexcept
    {
        shader = _shader;
    }

    RID instanceGenerateRID()
    {
        const RID newRID  = lastRID + 1;
        lastRID = newRID;

        instances[newRID] = Instance{};

        return newRID;
    }

    void instanceDeleteRID(RID rid)
    {
        instances.erase(rid);
    }

    void draw(glm::mat4 view, glm::mat4 projection){
        shader->setData<glm::mat4>("projection", projection);
        shader->setData<glm::mat4>("view", view);

        for (const auto& [rid, _instance] : instances) // switch to std::views::values
        {
            shader->setData<glm::mat4>( "model", _instance.model);
            const Mesh& mesh = meshes.at(_instance.mesh);

            mesh.vao.Bind();
            glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, nullptr);
        }
    }

    RID meshCreate(std::span<const Vertex> vertices, std::span<const GLuint> indicies) {
        RID id = lastRID + 1;
        Mesh m(vertices, indicies);

        m.indexCount = indicies.size();
        meshes.emplace(id, std::move(m));
        return id;
    }

private:

    std::unordered_map<RID, Instance> instances; // hash map for fast access;
    std::unordered_map<RID, Mesh> meshes; //give me id of mesh i give you mesh

    static inline RenderingServer* singleton{nullptr};
    static inline Shader* shader{nullptr};
    static inline Renderer* renderer {nullptr};
protected:
    inline static RID lastRID;
};


#endif //OPENGLRAYTRACER_RENDERINGSERVER_H
