#ifndef OPENGLRAYTRACER_WINDOW_H
#define OPENGLRAYTRACER_WINDOW_H

#include  "graphics/rendering/shader/shader.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include "graphics/rendering/renderer/Renderer.h"
#include <stdexcept>
#include <iostream>
#include <functional>


class Window:non_copyable
{
public:
     std::function<void(int,int)> resizeFBO_texture;
     GLsizei HEIGHT;
     GLsizei WIDTH;
     double cameraPosX = 0;
     double cameraPosY = 0;
     GLFWwindow* window{};
     Window(int h, int w, std::function<void(int,int)> resizeFunction);
     ~Window();
     void processInput(const Shader* shader);
     void notifyResize() const;

     
private:
     void static framebuffer_size_callback (GLFWwindow *window, int   width, int  height); // needs to  be static bc glfw will complain
     void static glfwErrorCallback(int error, const char* description);

};





#endif