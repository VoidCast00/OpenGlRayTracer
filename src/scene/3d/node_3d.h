//
// Created by plutonium on 26. 12. 2026.
//

#ifndef OPENGLRAYTRACER_NODE_3D_H
#define OPENGLRAYTRACER_NODE_3D_H

#include "../../../cmake-build-release/_deps/glm-src/glm/vec3.hpp"
#include "scene/node.h"

class node_3d : public node
{
public:
    glm::vec3 scale{};

private:
    glm::vec3 position {};
};


#endif //OPENGLRAYTRACER_NODE_3D_H
