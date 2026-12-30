//
// Created by plutonium on 30. 12. 2026.
//

#ifndef OPENGLRAYTRACER_RENDERINGSERVER_H
#define OPENGLRAYTRACER_RENDERINGSERVER_H
#include "util/non_copyable.h"
#include <iostream>
#include  <vector>
#include <cstdint>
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

class RenderingServer : public non_copyable
{
public:
    RenderingServer(Shader *_shader, unsigned int w, unsigned int h)

    {
        //contract_assert(false);   // @todo use contract asert
        if (singleton == nullptr)
        {
            singleton = this;
        }
        if (shader == nullptr)
        {
            shader = _shader;
        }

        WIDTH = w;
        HEIGHT = h;
        projection = glm::perspective(glm::radians(45.0f), static_cast<float>(WIDTH) / static_cast<float>(HEIGHT), 0.1f, 100.0f);
    }
    void setWindowSize(unsigned int w, unsigned h)
    {
        WIDTH = w;
        HEIGHT = h;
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
        lastRID -= 1;
        instances.erase(rid);
    }

    void draw(){
        shader->setData<glm::mat4>("projection", projection);
        shader->setData<glm::mat4>("view", view);

        for (const auto& [rid, _instance] : instances)
        {
            shader->setData<glm::mat4>( "model", _instance.model);
        }
    }

private:
    static inline unsigned int WIDTH, HEIGHT = 800;
    glm::mat4 projection;
    glm::mat4 view =glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f), // the right vector
                                glm::vec3(0.0f, 0.0f, 0.0f), // the up vector
                                glm::vec3(0.0f, 1.0f, 0.0f)); // direction vector


    std::unordered_map<RID, Instance> instances; // hash map for fast access;
    static inline RenderingServer* singleton{nullptr};
    static inline Shader* shader{nullptr};
protected:
    inline static RID lastRID;
};


#endif //OPENGLRAYTRACER_RENDERINGSERVER_H
