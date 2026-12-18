#ifndef OPENGLRAYTRACER_FBO_H
#define OPENGLRAYTRACER_FBO_H

#include<glad/glad.h>
#include "graphics/objects/GLObject.h"
#include "graphics/objects/texture/textureObject.h"

//@todo update to Direct State Access

//Frame Buffer Object =============================


class FBO : GLObject
{
private:
    textureObject texture_object;

public:
    FBO();
    ~FBO();

    void resize(unsigned short w, unsigned short h);
    void generateTexture(int width, int height) ;
    void Bind() const;
    GLuint getTextureID();
    void Unbind() const;
};


#endif //OPENGLRAYTRACER_FBO_H
