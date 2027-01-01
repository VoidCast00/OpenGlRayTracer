//
// Created by plutonium on 28. 12. 2026.
//

#ifndef OPENGLRAYTRACER_CAMERA3D_H
#define OPENGLRAYTRACER_CAMERA3D_H

#include <glm/gtc/matrix_transform.hpp>
#include "Node/3d/node_3d.h"

class Camera3D : public Node3D{
public:
    using Node3D::Node3D;

    [[nodiscard]] glm::vec3 getCameraTarget()const noexcept{return cameraTarget;}
    [[nodiscard]]  glm::mat4 getView()noexcept
    {
        glm::mat4 view = glm::lookAt(position, position + cameraFront, cameraUp);
        return view;
    }

    void lookAt(glm::vec3 pos)
    {
        cameraTarget = pos;
    }


private:
    glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 cameraUp    = glm::vec3(0.0f, 1.0f,  0.0f);


    glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 cameraDirectionReverse = glm::normalize(position - cameraTarget);
    /*glm::vec3 upWorld =  glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 cameraRight = glm::normalize(glm::cross(upWorld, cameraDirectionReverse));
    glm::vec3 cameraUp = (glm::cross(cameraDirectionReverse, cameraRight)); // why is this not normalized ??? only god knows*/
    glm::mat4 view =glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f), // the right vector
                                glm::vec3(0.0f, 0.0f, 0.0f), // the up vector
                                glm::vec3(0.0f, 1.0f, 0.0f)); // direction vector

};


#endif //OPENGLRAYTRACER_CAMERA3D_H
