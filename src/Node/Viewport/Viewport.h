//
// Created by plutonium on 28. 12. 2026.
//

#ifndef OPENGLRAYTRACER_VIEWPORT_H
#define OPENGLRAYTRACER_VIEWPORT_H
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "graphics/objects/framebuffer/FBO.h"
#include "Node/3d/Camera/Camera3D.h" // this is dangerous
#include  "graphics/rendering/shader/shader.h"
#include "Node/node.h"
#include "graphics/rendering/Server/RenderingServer.h"

class Viewport : public Node{
public:
    Viewport(const std::string_view _name ,RenderingServer* _server) :
        Node(_name.data()),
        server(_server)
    {
    };

    void setCamera(Camera3D* _camera)noexcept {
        camera = _camera;
    }

    void render()
    {
        glViewport(0, 0, WIDTH, HEIGHT);
        // fix no need to calculate it each frame
        projection = glm::perspective(glm::radians(45.0f), static_cast<float>(WIDTH) / static_cast<float>(HEIGHT), 0.1f, 100.0f);
        server->draw(camera->getView(), projection);

    }

    GLuint getFBO_ID() const noexcept
    {

        return fbo.getTextureID();
    }

    void resize(int width, int height)
    {
        if (width == 0 || height == 0) {return;}
        HEIGHT = height;
        WIDTH = width;
        fbo.resize(width, height);
    }

    void present() const
    {
        fbo.Unbind();

        //glDisable(GL_DEPTH_TEST); // future proofing for 3D

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        server->drawScreenQuad(fbo);
    }


private:
    FBO fbo;
    unsigned int WIDTH{}, HEIGHT{};
    Camera3D* camera {nullptr};
    RenderingServer* server {nullptr};
    glm::mat4 projection;
};


#endif //OPENGLRAYTRACER_VIEWPORT_H
