//
// Created by plutonium on 29. 12. 2026.
//

#ifndef OPENGLRAYTRACER_MESHINSTANCE_H
#define OPENGLRAYTRACER_MESHINSTANCE_H

#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include "Node/3d/node_3d.h"
#include "Node/3d/VisualInstance3D/VisualInstance3D.h"

class MeshInstance : public VisualInstance3D
{
public:
    explicit MeshInstance(const std::string& _name):
        VisualInstance3D(_name){};

    void setMesh(std::span<const Vertex> vertices, std::span<const GLuint> indicies)
    {
        handleMeshCreation(vertices, indicies);
    }


};


#endif //OPENGLRAYTRACER_MESHINSTANCE_H
