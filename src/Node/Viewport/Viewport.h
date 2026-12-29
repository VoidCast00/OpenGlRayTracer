//
// Created by plutonium on 28. 12. 2026.
//

#ifndef OPENGLRAYTRACER_VIEWPORT_H
#define OPENGLRAYTRACER_VIEWPORT_H
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Node/3d/Camera/Camera3D.h" // this is dangerous
#include  "graphics/rendering/shader/shader.h"
#include "Node/node.h"

class Viewport : public Node{
public:
    Viewport(const std::string_view _name ,const  Shader* _shader,  unsigned int w,  unsigned int h ) : Node(_name.data()), WIDTH(w), HEIGHT(h), shaderRef(_shader)  {

    };

    void setCamera(Camera3D* _camera)noexcept {
        camera3Dref = _camera;
    }

    void uploadProjectionToShader()const noexcept{
        shaderRef->setData<glm::mat4>("projection", projection);
    }

    void uploadview() const noexcept {
        shaderRef->setData<glm::mat4>("view", camera3Dref->getView());
    }
    void uploadModel(const glm::mat4 & model) const noexcept {
        shaderRef->setData<glm::mat4>("model", model );
    }

private:
    unsigned int WIDTH, HEIGHT;
    const Shader *shaderRef = {nullptr};
    Camera3D* camera3Dref = {nullptr};
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), static_cast<float>(WIDTH) / static_cast<float>(HEIGHT), 0.1f, 100.0f);
};


#endif //OPENGLRAYTRACER_VIEWPORT_H
