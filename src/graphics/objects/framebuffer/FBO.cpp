#include "graphics/objects/framebuffer/FBO.h"
//Frame Buffer Object =============================

FBO::FBO():
    texture_object(800,800)
{
    glCreateFramebuffers(1, &ID);

};



void FBO::generateTexture(int width, int height) const {
    Bind();

    glNamedFramebufferTexture(ID,GL_COLOR_ATTACHMENT0, texture_object.getID(), 0);
    Unbind();
}

void FBO::Bind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, ID);
}

void FBO::Unbind() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLuint FBO::getTextureID()
{
    return texture_object.getID();
}


FBO::~FBO()
{
    glDeleteFramebuffers(1, &ID);
}

void FBO::resize(int width, int height)
{
    texture_object.resize(width,height);
}
