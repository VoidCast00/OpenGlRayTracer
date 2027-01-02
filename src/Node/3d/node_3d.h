//
// Created by plutonium on 26. 12. 2026.
//

#ifndef OPENGLRAYTRACER_NODE_3D_H
#define OPENGLRAYTRACER_NODE_3D_H

#include "glm/vec3.hpp"
#include "Node/node.h"

class Node3D : public Node
{
public:
    using Node::Node; // constructors arent usable through a derived class by default
    
    glm::vec3 scale{1.0f};
    glm::vec3 position {};

private:
};


#endif //OPENGLRAYTRACER_NODE_3D_H
