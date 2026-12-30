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
#include "graphics/rendering/Server/RenderingServer.h"
class Viewport : public Node{
public:
    Viewport(const std::string_view _name ,RenderingServer* _server,  unsigned int w,  unsigned int h ) :
        Node(_name.data()),
        WIDTH(w),
        HEIGHT(h),
        server(_server)    {};

    void setCamera(Camera3D* _camera)noexcept {
        camera = _camera;
    }

    void draw()
    {
        // fix no need to calculate it each frame
        projection = glm::perspective(glm::radians(45.0f), static_cast<float>(WIDTH) / static_cast<float>(HEIGHT), 0.1f, 100.0f);
        server->draw(camera->getView(), projection);
    }

private:
    unsigned int WIDTH, HEIGHT;
    Camera3D* camera {nullptr};
    RenderingServer* server {nullptr};
    glm::mat4 projection;
};


#endif //OPENGLRAYTRACER_VIEWPORT_H
