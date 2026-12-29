//
// Created by plutonium on 29. 12. 2026.
//

#ifndef OPENGLRAYTRACER_MESHINSTANCE_H
#define OPENGLRAYTRACER_MESHINSTANCE_H

#include "Data/MeshResource.h"
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include "../../../../cmake-build-release/_deps/glm-src/glm/gtc/quaternion.hpp"
#include "../../../../cmake-build-release/_deps/glm-src/glm/gtx/quaternion.hpp"
#include "Node/3d/node_3d.h"


class MeshInstance : public Node3D
{
public:
    // IMPORTANT: decision -> store it as pointer so evry same mesh resource shares the mesh or copy it so it really owns it ?
    explicit MeshInstance(std::string _name):
        Node3D(_name),{};

    glm::mat4 getModel()
    {
        glm::mat4 model{1.0f};
        model = glm::translate(model, position);
        //model = model * glm::mat4_cast();
        model = glm::scale(model, scale);
        return model;
    }



private:
    MeshResource* mesh{nullptr};
};


#endif //OPENGLRAYTRACER_MESHINSTANCE_H
