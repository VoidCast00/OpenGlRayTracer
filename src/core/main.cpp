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



int main(){
    float deltaTime = 0;
    float lastTime = 0;
    std::optional<Window> window;
    std::optional<Shader> shader;
    std::optional <Shader> screenShader;
    std::optional <Renderer> renderer;
    std::optional<ImageObject> texture;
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

    }catch (const std::runtime_error& error) {
        std::cerr << error.what() << std::endl;
        return -1;
    }


    //  TESTING ====================================================
    const auto rootNode = std::make_unique<Node>("main");

    for (int i = 0; i < 10; ++i) {
        rootNode->addChild(std::make_unique<Node>("child_" + std::to_string(i)));
    }
    auto node = rootNode->findChildAsType<Node>("child_5");
    if(node != nullptr) {
        node->kill();

    }


    //keep the viewport so i can work with it

    shader->use();
    Viewport& viewport = rootNode->addChild(std::make_unique<Viewport>("viewport", &shader.value(), window->HEIGHT, window->WIDTH));
    Camera3D& camera = rootNode->addChild(std::make_unique<Camera3D>("camera"));
    // Camera3D& camera2 = rootNode->addChild(std::make_unique<Node3D>("camera as a node")); compile  error
    viewport.setCamera(&camera);
    viewport.uploadProjectionToShader();
    viewport.uploadview();




    for (const auto &_child : rootNode->getChildren() ) {
        std::cout << _child->getName() << '\n';
        //std::print("{}",_child->getName()); // FOR SOME FUCKING UNKNOWN REASON CLION SHOW THERE IS AN ERROR BUT EVERYTHING COMPILES CLEANLY
    }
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
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3( 0.0f,  0.0f,  0.0f));
            viewport.uploadModel(model);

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