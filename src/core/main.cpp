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

float sinRange(float t, float min, float max);


int main(){
    float deltaTime = 0;
    float lastTime = 0;
    float time = 0;
    std::optional<Window> window;
    std::optional<Shader> shader;
    std::optional <Shader> screenShader;
    std::optional<ImageObject> texture;
    std::optional<RenderingServer> rendering_server;

    const auto rootNode = std::make_unique<Node>("main");
    Viewport* viewport = nullptr;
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

    }catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
        return -1;
    }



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



    Camera3D& camera = rootNode->addChild(std::make_unique<Camera3D>("camera"));
    MeshInstance& mesh = rootNode->addChild(std::make_unique<MeshInstance>("mesh"));
    viewport->setCamera(&camera);



    const RID cubeMesh = rendering_server->meshCreate(cubeVertices, cubeIndices);
    const RID cube = rendering_server->instanceGenerateRID();
    rendering_server->instanceSetMesh(cube, cubeMesh);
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
        camera.position.z = 1;

        window->processInput(&shader.value());

        glm::mat4 model {1.0f};
        glm::vec3 scale ;
        //model = glm::scale(model, scale );
        rendering_server->instanceSetTransform(cube,glm::rotate(model, time , glm::vec3(0.5f, 0.5f, 0.5f)));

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


float sinRange(float t, float min, float max)
{
    float s = std::sin(t) * 0.5f + 0.5f ;
    return min + s * (max -min);
}