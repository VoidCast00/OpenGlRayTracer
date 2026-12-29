#ifndef OPENGLRAYTRACER_SHADER_H
#define OPENGLRAYTRACER_SHADER_H

#include <string>
#include <glad/glad.h>
#include "util/non_copyable.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Shader : non_copyable{
public:
    GLuint ID{};
    Shader(const char* vertexSource, const char* fragmentSource);
    ~Shader();

    void use() const;

    template<typename  T>
    void setData(std::string_view varName, const T& data)const;



private:

    const char* m_vertexSource;
    const char* m_fragmentSource;
    
    static unsigned int CompileShader(unsigned int type, const char* source);
    static unsigned int CreateProgram(const char* vertexSource, const char* fragmentSource);
    static void CheckCompileErrors(unsigned int shader, const std::string& type);
};

template<typename  T>
void Shader::setData(std::string_view varName,const T &data)const
{
    if constexpr (std::is_same_v<T , bool>) {
        glUniform1i(glGetUniformLocation(ID, varName.data()), static_cast<int>(data));
    }
    else if constexpr (std::is_same_v<T, float>) {
        glUniform1f(glGetUniformLocation(ID, varName.data()), data);
    }
    else if constexpr (std::is_same_v<T, int>) {
        glUniform1i(glGetUniformLocation(ID, varName.data()), data);
    }
    else if constexpr (std::is_same_v<T ,  double>) {
        glUniform1d(glGetUniformLocation(ID, varName.data()), data);
    }
    else if constexpr(std::is_same_v<T, glm::mat4>) {
        glUniformMatrix4fv(glGetUniformLocation(ID, varName.data()), 1, GL_FALSE, glm::value_ptr(data));
    }
    else {
        static_assert(sizeof(T) == 0, "Unsupported type");
    }
}



#endif //OPENGLRAYTRACER_SHADER_H
