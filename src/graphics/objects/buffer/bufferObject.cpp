#include "bufferObject.h"

#include <iostream>
#include <GLFW/glfw3.h>

bufferObject::bufferObject(std::span<const std::byte> data, GLenum type)
{
    glCreateBuffers(1, &ID);
    glNamedBufferData(ID, data.size_bytes(), data.data(), type);
}

bufferObject::~bufferObject()
{
    glDeleteBuffers(1, &ID);
}

