#ifndef OPENGLRAYTRACER_SHADER_H
#define OPENGLRAYTRACER_SHADER_H

#include <string>
#include <glad/glad.h>
#include "util/non_copyable.h"


class Shader : non_copyable{
public:
    GLuint ID{};
    Shader(const char* vertexSource, const char* fragmentSource);
    ~Shader();

    void use() const;

    template<typename  T>
    void setData(const std::string& varName, T& data)const;



private:

    const char* m_vertexSource;
    const char* m_fragmentSource;
    
    static unsigned int CompileShader(unsigned int type, const char* source);
    static unsigned int CreateProgram(const char* vertexSource, const char* fragmentSource);
    static void CheckCompileErrors(unsigned int shader, const std::string& type);
};




#endif //OPENGLRAYTRACER_SHADER_H
