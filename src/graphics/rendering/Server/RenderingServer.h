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
    RenderingServer(){
        //contract_assert(false);
        if (singleton == nullptr) // @todo use contract asert

        singleton = this;

    }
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

        for (const auto& [rid, inst] : instances)
        {
            shader->setData<glm::mat4>();
        }
    }

private:
    unsigned int WIDTH, HEIGHT;
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), static_cast<float>(WIDTH) / static_cast<float>(HEIGHT), 0.1f, 100.0f);


    std::unordered_map<RID, Instance> instances; // hash map for fast access;
    static inline RenderingServer* singleton{nullptr};
    static inline Shader* shader{nullptr};
protected:
    inline static RID lastRID;
};


#endif //OPENGLRAYTRACER_RENDERINGSERVER_H
