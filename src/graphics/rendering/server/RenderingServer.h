//
// Created by plutonium on 30. 12. 2026.
//

#ifndef OPENGLRAYTRACER_RENDERINGSERVER_H
#define OPENGLRAYTRACER_RENDERINGSERVER_H
#include "util/non_copyable.h"
#include <iostream>
#include  <vector>
#include <unordered_map>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "graphics/objects/framebuffer/FBO.h"
#include "graphics/rendering/mesh/Mesh.h"
#include "graphics/rendering/shader/shader.h"
using RID =  uint32_t;

struct Instance
{
    RID mesh{};
    glm::mat4 model {1.0f};
};



class RenderingServer : public non_copyable
{
public:
    RenderingServer(Shader *_shader, Shader* _screenShader)
    {
        shader = _shader;
        screenShader = _screenShader;
    }


    RID instanceGenerateRID()
    {
        lastRID ++;
        RID id = lastRID;

        instances[id] = Instance{};

        return id;
    }

    void instanceDeleteRID(RID rid)
    {
        instances.erase(rid);
    }

    void draw(const glm::mat4& view, const glm::mat4& projection){
        shader->use();
        shader->setData<glm::mat4>("projection", projection);
        shader->setData<glm::mat4>("view", view);

        for (const auto& [rid, _instance] : instances) // switch to std::views::values
        {
            shader->setData<glm::mat4>( "model", _instance.model);
            try
            {
                const Mesh& mesh = meshes.at(_instance.mesh);
                mesh.vao.Bind();
                glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, nullptr);
            }catch (const std::exception& error)
            {
                //just skip the rendering of the current mesh
                continue;
            }

        }
    }

    RID meshCreate(std::span<const Vertex> vertices, std::span<const GLuint> indicies) {
        lastRID ++;
        RID id = lastRID;
        meshes.try_emplace(id, vertices, indicies);
        return id;
    }

    void instanceSetMesh(RID instanceId, RID meshId )
    {
        instances[instanceId].mesh = meshId;
    }

    void instanceSetTransform(RID instanceId, const glm::mat4& model)
    {
        instances[instanceId].model = model;
    }

    void drawScreenQuad(GLuint TextureId) const
    {
        glBindTexture(GL_TEXTURE_2D, TextureId);
        screenShader->use();
        screenQuad.vao.Bind();
        glDrawElements(GL_TRIANGLES, screenQuad.indexCount, GL_UNSIGNED_INT, nullptr);
    }

private:
    Mesh screenQuad = Mesh::makeScreenQuad();


    std::unordered_map<RID, Instance> instances; // hash map for fast access;
    std::unordered_map<RID, Mesh> meshes; //give me id of mesh i give you mesh

    Shader* shader{nullptr};
    Shader* screenShader{nullptr};
protected:
    inline static RID lastRID;
};


#endif //OPENGLRAYTRACER_RENDERINGSERVER_H
