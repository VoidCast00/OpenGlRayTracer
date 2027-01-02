#include "graphics/rendering/shader/shader.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "graphics/window/Window.h"
#include "graphics/rendering/shader/generated_shaders.h"
#include "graphics/ImageLoader/ImageObject.h"
#include <optional>
#include "Node/node.h"
#include "Node/3d/MeshInstance/MeshInstance.h"
#include "Node/Viewport/Viewport.h"
#include "graphics/rendering/server/RenderingServer.h"
#include "data/cube.h"
#include "Node/3d/VisualInstance3D/VisualInstance3D.h"


int main(){
    float deltaTime = 0;
    float lastTime = 0;
    float time = 0;
    std::optional<Window> window;
    std::optional<Shader> shader;
    std::optional <Shader> screenShader;
    std::optional<ImageObject> texture;
    std::optional<RenderingServer> rendering_server;

    //Nodes ===========================//
    const auto rootNode = std::make_unique<Node>("main");
    Viewport* viewport = nullptr;
    Camera3D& camera = rootNode->addChild(std::make_unique<Camera3D>("camera"));
    //=========================== Nodes//

    try{
        window.emplace(800,800, [&viewport](int w, int h) {
            if (viewport) { viewport->resize(w,h); }
        });
        shader.emplace(generated_shaders::default_vert, generated_shaders::default_frag);
        screenShader.emplace(generated_shaders::screen_vert, generated_shaders::screen_frag);
        texture.emplace(ASSETS_DIR "/textures/container.jpg"); //@todo compile into bites so it cna be standalone exec
        rendering_server.emplace(&shader.value(), &screenShader.value());
        viewport = &rootNode->addChild(std::make_unique<Viewport>("viewport", &rendering_server.value()));
        window->notifyResize();
        VisualInstance3D::setRenderingServer(&rendering_server.value());
    }catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
        return -1;
    }




    viewport->setCamera(&camera);
\
    MeshInstance& mesh = rootNode->addChild(std::make_unique<MeshInstance>("mesh"));
    MeshInstance& mesh1 = rootNode->addChild(std::make_unique<MeshInstance>("mesh1"));
    MeshInstance& mesh2 = rootNode->addChild(std::make_unique<MeshInstance>("mesh2"));

    mesh1.position.x = 1;
    mesh2.position.x = -1;

    mesh.setMesh(cubeVertices, cubeIndices);
    mesh1.setMesh(cubeVertices, cubeIndices);
    mesh2.setMesh(cubeVertices, cubeIndices);


    glEnable(GL_CULL_FACE);





    screenShader->use();
    GLint loc = glGetUniformLocation(screenShader->ID, "screenTexture");
    if (loc != -1) {
        glUniform1i(loc, 0);
    }


    //LOOP=====================================LOOP//
    while(!glfwWindowShouldClose(window->window))
    {
        //time logic
        //==============//
        const auto currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastTime;
        lastTime = currentFrame;
        time += deltaTime;
        //proces input
        //============//


        window->processInput(&shader.value());
        camera.position.z = 10; //+ 4.0f * std::sin(time);

        mesh.model = (glm::rotate(mesh.model, 0.01f , mesh.position + glm::vec3(0,1,0)));
        //mesh1.model = (glm::rotate(mesh1.model, 0.02f , glm::vec3(1.0f, 1.0f, 1.0f)));
        //mesh2.model = (glm::rotate(mesh2.model, 0.03f ,   mesh2.position - glm::vec3(0.5f,0.5f,0.5f)));

        mesh.uploadModel();
        mesh2.uploadModel();
        mesh1.uploadModel();

        texture->bind();
        viewport->render();
        viewport->present();

        //glfw - swap buffers and poll inpout + output events (keypress, mouse move ...);
        //================================================================================//
        glfwSwapBuffers(window->window);
        glfwPollEvents();
    }


    //END
    return 0;
}


