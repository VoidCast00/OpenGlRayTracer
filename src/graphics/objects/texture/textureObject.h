
#ifndef OPENGLRAYTRACER_TEXTUREOBJECT_H
#define OPENGLRAYTRACER_TEXTUREOBJECT_H

#include "graphics/objects/GLObject.h"
#include <glad/glad.h>
class textureObject : public GLObject
{
private:
    constexpr static GLenum TYPE = GL_TEXTURE_2D;
public:
    textureObject(unsigned short w, unsigned short h);
    ~textureObject();
    void resize(unsigned short w, unsigned short h);
};


#endif //OPENGLRAYTRACER_TEXTUREOBJECT_H
