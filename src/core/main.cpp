#include "graphics/rendering/shader/shader.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "graphics/window/Window.h"
#include "graphics/rendering/shader/generated_shaders.h"
#include "graphics/rendering/renderer/Renderer.h"
#include "graphics/ImageLoader/ImageObject.h"
#include <optional>
#include "Node/node.h"
#include "Node/3d/MeshInstance/MeshInstance.h"
#include "Node/Viewport/Viewport.h"
#include "graphics/rendering/Server/RenderingServer.h"


int main(){
    float deltaTime = 0;
    float lastTime = 0;
    float time = 0;
    std::optional<Window> window;
    std::optional<Shader> shader;
    std::optional <Shader> screenShader;
    std::optional <Renderer> renderer;
    std::optional<ImageObject> texture;
    std::optional<RenderingServer> rendering_server;
    try{
        window.emplace(800,800, [&renderer](int w, int h) {
            if( renderer) { renderer->fbo.resize(w,h); }
        });
        shader.emplace(generated_shaders::default_vert, generated_shaders::default_frag);
        screenShader.emplace(generated_shaders::screen_vert, generated_shaders::screen_frag);
        renderer.emplace();
        window->notifyResize(); // resize the window so it calls the  frame buffer resize callback and  resizes the FBO texture into correct size
        texture.emplace(ASSETS_DIR "/textures/container.jpg");
        //@todo compile the image into bytes and store it in code
        rendering_server.emplace(&shader.value(), window->WIDTH, window->HEIGHT );
    }catch (const std::runtime_error& error) {
        std::cerr << error.what() << std::endl;
        return -1;
    }


    //  TESTING ====================================================
    const auto rootNode = std::make_unique<Node>("main");

    for (int i = 0; i < 10; ++i) {
        Node& middleChild = rootNode->addChild(std::make_unique<Node>("MiddleChild_"+ std::to_string(i)));
        for (int x = 0; x < 3; ++x)
        {
            middleChild.addChild(std::make_unique<Node3D>("3D_" + std::to_string(x)));

        }
    }

    if(Node* Middle = rootNode->findChildAsType<Node>("MiddleChild_8");  Middle != nullptr) {
        std::cout << "found " << Middle->getName() << std::endl;
        Node* child = Middle->findChild("3D_0");
        if (child != nullptr)
        {
            std::cout << "YAYYY" << std::endl;
            child->queueKill();
        }

    }
    rootNode->update(0.1);


    //keep the viewport so i can work with it

    shader->use();
    Viewport& viewport = rootNode->addChild(std::make_unique<Viewport>("viewport", &shader.value(), window->HEIGHT, window->WIDTH));
    Camera3D& camera = rootNode->addChild(std::make_unique<Camera3D>("camera"));
    MeshInstance& mesh = rootNode->addChild(std::make_unique<MeshInstance>("mesh"));
    viewport.setCamera(&camera);
    viewport.uploadProjectionToShader();
    viewport.uploadview();




    //  ====================================================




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



        //@todo make this whole function commented and split it into smaller more understandable functions
        renderer->fbo.Bind();
            //glEnable(GL_DEPTH_TEST); // future proofing for 3D

            glClearColor(0.2f, 0.2333f, 0.3f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            shader->use();

            // calculate the model matrix for each object and pass it to shader before drawing
            const float s = 1.0f + 0.1f * std::sin(time * 0.5f * glm::two_pi<float>());
            mesh.scale = glm::vec3{s};
            viewport.uploadModel(mesh.getModel());

            texture->bind();
            renderer->DrawElements();
        renderer->fbo.Unbind();
        //glDisable(GL_DEPTH_TEST); // future proofing for 3D


        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        screenShader->use();
        renderer->screenVAO.Bind();
        glBindTexture(GL_TEXTURE_2D, renderer->fbo.getTextureID());
        glDrawArrays(GL_TRIANGLES, 0,6);



        //glfw - swap buffers and poll inpout + output events (keypress, mouse move ...);
        //================================================================================//
        glfwSwapBuffers(window->window);
        glfwPollEvents();
    }


    //END
    return 0;
}