#ifndef OPENGLRAYTRACER_BUFFEROBJECT_H
#define OPENGLRAYTRACER_BUFFEROBJECT_H


#include <cstddef>
#include <span>
#include <glad/glad.h>

#include "graphics/objects/GLObject.h"

class bufferObject : public GLObject
{
public:
    explicit bufferObject(std::span<const std::byte> data, GLenum type = GL_STATIC_DRAW); // avoids > bufferObject = ..data.. so no automatic conversion
    ~bufferObject();
};



#endif //OPENGLRAYTRACER_BUFFEROBJECT_H
