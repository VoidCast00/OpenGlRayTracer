#ifndef OPENGLRAYTRACER_BUFFEROBJECT_H
#define OPENGLRAYTRACER_BUFFEROBJECT_H


#include <cstddef>
#include <span>
#include <glad/glad.h>

#include "graphics/objects/GLObject.h"

class bufferObject : public GLObject
{
private:
    GLenum bufferType;
protected:

public:
    void setBufferData(std::span<const std::byte> data) const;
    void init();
    explicit bufferObject(GLenum type); // avoid bufferObject = ..data.. so no automatic conversion
    ~bufferObject();

};



#endif //OPENGLRAYTRACER_BUFFEROBJECT_H
